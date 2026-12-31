
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspgum.h>

PSP_MODULE_INFO("Monster Hunter PSP", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define WIDTH 480
#define HEIGHT 272
#define STRIDE 512

static unsigned int __attribute__((aligned(16)))
displayList[262144];

typedef struct {
    unsigned int color;
    float x, y, z;
} Vertex;

static Vertex ground[] __attribute__((aligned(16))) = {
    {0xFF286020, -15.0f, 0.0f, -15.0f},
    {0xFF559B35,  15.0f, 0.0f, -15.0f},
    {0xFF347A28, -15.0f, 0.0f,  15.0f},

    {0xFF559B35,  15.0f, 0.0f, -15.0f},
    {0xFF65A83D,  15.0f, 0.0f,  15.0f},
    {0xFF347A28, -15.0f, 0.0f,  15.0f}
};

int main(void)
{
    sceGuInit();

    sceGuStart(GU_DIRECT, displayList);

    sceGuDrawBuffer(GU_PSM_8888, (void*)0, STRIDE);
    sceGuDispBuffer(WIDTH, HEIGHT, (void*)0x88000, STRIDE);
    sceGuDepthBuffer((void*)0x110000, STRIDE);

    sceGuOffset(2048 - WIDTH / 2, 2048 - HEIGHT / 2);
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

        sceGuClearColor(0xFFCCAA66);
        sceGuClear(GU_COLOR_BUFFER_BIT);

        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();

        sceGumPerspective(
            55.0f,
            16.0f / 9.0f,
            0.5f,
            100.0f
        );

        sceGumMatrixMode(GU_VIEW);
        sceGumLoadIdentity();

        ScePspFVector3 camera = {0.0f, 9.0f, 18.0f};
        ScePspFVector3 target = {0.0f, 0.0f, 0.0f};
        ScePspFVector3 up = {0.0f, 1.0f, 0.0f};

        sceGumLookAt(&camera, &target, &up);

        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();

        sceKernelDcacheWritebackAll();

        sceGumDrawArray(
            GU_TRIANGLES,
            GU_COLOR_8888 |
            GU_VERTEX_32BITF |
            GU_TRANSFORM_3D,
            6,
            NULL,
            ground
        );

        sceGuFinish();
        sceGuSync(GU_SYNC_FINISH, GU_SYNC_WHAT_DONE);

        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }

    return 0;
}
