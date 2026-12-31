
#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspgu.h>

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

int main(void)
{
    sceGuInit();

    sceGuStart(GU_DIRECT, displayList);

    sceGuDrawBuffer(GU_PSM_8888, (void*)0, STRIDE);
    sceGuDispBuffer(WIDTH, HEIGHT, (void*)0x88000, STRIDE);
    sceGuOffset(2048 - WIDTH / 2, 2048 - HEIGHT / 2);
    sceGuViewport(2048, 2048, WIDTH, HEIGHT);
    sceGuScissor(0, 0, WIDTH, HEIGHT);

    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDisable(GU_TEXTURE_2D);

    sceGuFinish();
    sceGuSync(0, 0);
    sceGuDisplay(GU_TRUE);

    while (1)
    {
        sceGuStart(GU_DIRECT, displayList);

        sceGuClearColor(0xFFCCAA66);
        sceGuClear(GU_COLOR_BUFFER_BIT);

        Vertex *v = (Vertex*)sceGuGetMemory(
            2 * sizeof(Vertex)
        );

        v[0].color = 0xFF00FF00;
        v[0].x = 140;
        v[0].y = 80;
        v[0].z = 0;

        v[1].color = 0xFF00FF00;
        v[1].x = 340;
        v[1].y = 200;
        v[1].z = 0;

        sceGuDrawArray(
            GU_SPRITES,
            GU_COLOR_8888 |
            GU_VERTEX_32BITF |
            GU_TRANSFORM_2D,
            2,
            NULL,
            v
        );

        sceGuFinish();
        sceGuSync(0, 0);

        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }

    return 0;
}
