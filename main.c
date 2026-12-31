
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspgum.h>

PSP_MODULE_INFO("Monster Hunter PSP", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define WIDTH 480
#define HEIGHT 272
#define STRIDE 512
#define GRID 9
#define CELLS 8

static unsigned int __attribute__((aligned(16)))
displayList[262144];

typedef struct {
    unsigned int color;
    float x, y, z;
} Vertex;

static Vertex terrain[CELLS * CELLS * 6]
    __attribute__((aligned(16)));

static const float heights[GRID][GRID] = {
    {1, 2, 2, 1, 1, 2, 2, 1, 0},
    {1, 2, 3, 2, 1, 2, 3, 2, 1},
    {0, 1, 2, 2, 1, 2, 2, 1, 0},
    {0, 1, 1, 0, 0, 1, 1, 1, 0},
    {0, 0, 1, 0, 0, 1, 1, 0, 0},
    {0, 1, 2, 1, 0, 1, 2, 1, 0},
    {1, 2, 3, 2, 1, 2, 3, 2, 1},
    {1, 2, 2, 1, 1, 2, 2, 2, 1},
    {0, 1, 1, 0, 0, 1, 1, 0, 0}
};

static Vertex makeVertex(float x, float y, float z)
{
    Vertex v;

    if (y >= 2.5f)
        v.color = GU_RGBA(75, 115, 45, 255);
    else if (y >= 1.5f)
        v.color = GU_RGBA(65, 135, 40, 255);
    else
        v.color = GU_RGBA(45, 115, 35, 255);

    v.x = x;
    v.y = y;
    v.z = z;

    return v;
}

static void addTriangle(
    int *index,
    Vertex a,
    Vertex b,
    Vertex c
)
{
    terrain[(*index)++] = a;
    terrain[(*index)++] = b;
    terrain[(*index)++] = c;
}

static void buildTerrain(void)
{
    int index = 0;

    for (int z = 0; z < CELLS; z++)
    {
        for (int x = 0; x < CELLS; x++)
        {
            float x0 = -16.0f + x * 4.0f;
            float x1 = x0 + 4.0f;

            float z0 = -16.0f + z * 4.0f;
            float z1 = z0 + 4.0f;

            Vertex v00 = makeVertex(
                x0, heights[z][x], z0
            );

            Vertex v10 = makeVertex(
                x1, heights[z][x + 1], z0
            );

            Vertex v01 = makeVertex(
                x0, heights[z + 1][x], z1
            );

            Vertex v11 = makeVertex(
                x1, heights[z + 1][x + 1], z1
            );

            addTriangle(&index, v00, v10, v01);
            addTriangle(&index, v10, v11, v01);
        }
    }
}

int main(void)
{
    buildTerrain();

    sceKernelDcacheWritebackAll();

    sceGuInit();

    sceGuStart(GU_DIRECT, displayList);

    sceGuDrawBuffer(
        GU_PSM_8888, (void*)0, STRIDE
    );

    sceGuDispBuffer(
        WIDTH, HEIGHT, (void*)0x88000, STRIDE
    );

    sceGuOffset(
        2048 - WIDTH / 2,
        2048 - HEIGHT / 2
    );

    sceGuViewport(2048, 2048, WIDTH, HEIGHT);
    sceGuScissor(0, 0, WIDTH, HEIGHT);

    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDisable(GU_CULL_FACE);
    sceGuDisable(GU_DEPTH_TEST);

    sceGuFinish();
    sceGuSync(0, 0);
    sceGuDisplay(GU_TRUE);

    while (1)
    {
        sceGuStart(GU_DIRECT, displayList);

        sceGuClearColor(
            GU_RGBA(105, 175, 210, 255)
        );

        sceGuClear(GU_COLOR_BUFFER_BIT);

        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();

        sceGumPerspective(
            55.0f, 16.0f / 9.0f, 0.5f, 100.0f
        );

        sceGumMatrixMode(GU_VIEW);
        sceGumLoadIdentity();

        ScePspFVector3 camera = {0.0f, 11.0f, 23.0f};
        ScePspFVector3 target = {0.0f, 0.5f, 0.0f};
        ScePspFVector3 up = {0.0f, 1.0f, 0.0f};

        sceGumLookAt(&camera, &target, &up);

        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();

        sceGumDrawArray(
            GU_TRIANGLES,
            GU_COLOR_8888 |
            GU_VERTEX_32BITF |
            GU_TRANSFORM_3D,
            CELLS * CELLS * 6,
            NULL,
            terrain
        );

        sceGuFinish();
        sceGuSync(0, 0);

        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }

    return 0;
}
