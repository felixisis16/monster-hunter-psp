
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>
#include <pspgum.h>

PSP_MODULE_INFO("Monster Hunter PSP", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define BUFFER_WIDTH 512

static unsigned int __attribute__((aligned(16)))
displayList[262144];

typedef struct {
    unsigned int color;
    float x, y, z;
} Vertex;

static Vertex ground[] = {
    {GU_RGBA(45, 110, 35, 255), -12.0f, 0.0f, -12.0f},
    {GU_RGBA(75, 145, 45, 255),  12.0f, 0.0f, -12.0f},
    {GU_RGBA(55, 125, 35, 255), -12.0f, 0.0f,  12.0f},

    {GU_RGBA(75, 145, 45, 255),  12.0f, 0.0f, -12.0f},
    {GU_RGBA(65, 135, 40, 255),  12.0f, 0.0f,  12.0f},
    {GU_RGBA(55, 125, 35, 255), -12.0f, 0.0f,  12.0f}
};

int main(int argc, char *argv[])
{
    sceKernelDcacheWritebackAll();

    sceGuInit();

    sceGuStart(GU_DIRECT, displayList);

    sceGuDrawBuffer(GU_PSM_8888, (void*)0, BUFFER_WIDTH);
    sceGuDispBuffer(SCREEN_WIDTH, SCREEN_HEIGHT,
                    (void*)0x88000, BUFFER_WIDTH);
    sceGuDepthBuffer((void*)0x110000, BUFFER_WIDTH);

    sceGuOffset(2048 - SCREEN_WIDTH / 2,
                2048 - SCREEN_HEIGHT / 2);

    sceGuViewport(2048, 2048,
                  SCREEN_WIDTH, SCREEN_HEIGHT);

    sceGuDepthRange(65535, 0);
    sceGuScissor(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);

    sceGuEnable(GU_SCISSOR_TEST);
    sceGuEnable(GU_DEPTH_TEST);
    sceGuDepthFunc(GU_GEQUAL);

    sceGuDisable(GU_CULL_FACE);

    sceGuFinish();
    sceGuSync(0, 0);

    sceGuDisplay(GU_TRUE);

    while (1)
    {
        sceGuStart(GU_DIRECT, displayList);

        sceGuClearColor(GU_RGBA(120, 165, 210, 255));
        sceGuClearDepth(0);

        sceGuClear(
            GU_COLOR_BUFFER_BIT |
            GU_DEPTH_BUFFER_BIT
        );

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

        ScePspFVector3 camera = {0.0f, 7.0f, 13.0f};
        ScePspFVector3 target = {0.0f, 0.0f, 0.0f};
        ScePspFVector3 up = {0.0f, 1.0f, 0.0f};

        sceGumLookAt(&camera, &target, &up);

        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();

        sceGuDrawArray(
            GU_TRIANGLES,
            GU_COLOR_8888 |
            GU_VERTEX_32BITF |
            GU_TRANSFORM_3D,
            6,
            NULL,
            ground
        );

        sceGuFinish();
        sceGuSync(0, 0);

        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }

    sceGuTerm();

    return 0;
}
