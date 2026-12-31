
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
#define MAX_VERTICES 1024

static unsigned int __attribute__((aligned(16)))
displayList[262144];

typedef struct {
    unsigned int color;
    float x, y, z;
} Vertex;

static Vertex scene[MAX_VERTICES]
    __attribute__((aligned(16)));

static int vertexCount = 0;

static const float heights[GRID][GRID] = {
    {1,2,2,1,1,2,2,1,0},
    {1,2,3,2,1,2,3,2,1},
    {0,1,2,2,1,2,2,1,0},
    {0,1,1,0,0,1,1,1,0},
    {0,0,1,0,0,1,1,0,0},
    {0,1,2,1,0,1,2,1,0},
    {1,2,3,2,1,2,3,2,1},
    {1,2,2,1,1,2,2,2,1},
    {0,1,1,0,0,1,1,0,0}
};

static Vertex vertex(
    unsigned int color,
    float x, float y, float z
)
{
    Vertex v;
    v.color = color;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

static void triangle(Vertex a, Vertex b, Vertex c)
{
    if (vertexCount + 3 > MAX_VERTICES)
        return;

    scene[vertexCount++] = a;
    scene[vertexCount++] = b;
    scene[vertexCount++] = c;
}

static void addBox(
    float x, float y, float z,
    float w, float h, float d,
    unsigned int color
)
{
    Vertex a = vertex(color,x,y,z);
    Vertex b = vertex(color,x+w,y,z);
    Vertex c = vertex(color,x,y+h,z);
    Vertex e = vertex(color,x+w,y+h,z);

    Vertex f = vertex(color,x,y,z+d);
    Vertex g = vertex(color,x+w,y,z+d);
    Vertex h1 = vertex(color,x,y+h,z+d);
    Vertex i = vertex(color,x+w,y+h,z+d);

    triangle(a,b,c); triangle(b,e,c);
    triangle(f,h1,g); triangle(g,h1,i);
    triangle(a,c,f); triangle(c,h1,f);
    triangle(b,g,e); triangle(g,i,e);
    triangle(c,e,h1); triangle(e,i,h1);
    triangle(a,f,b); triangle(b,f,g);
}

static void addPyramid(
    float x, float y, float z,
    float size, float height,
    unsigned int color
)
{
    Vertex a = vertex(color,x-size,y,z-size);
    Vertex b = vertex(color,x+size,y,z-size);
    Vertex c = vertex(color,x+size,y,z+size);
    Vertex d = vertex(color,x-size,y,z+size);
    Vertex top = vertex(color,x,y+height,z);

    triangle(a,b,top);
    triangle(b,c,top);
    triangle(c,d,top);
    triangle(d,a,top);
}

static float terrainHeight(int x, int z)
{
    return heights[z][x];
}

static void addTree(int gx, int gz, float scale)
{
    float x = -16.0f + gx * 4.0f;
    float z = -16.0f + gz * 4.0f;
    float y = terrainHeight(gx,gz);

    unsigned int trunk = GU_RGBA(105,65,35,255);
    unsigned int leaves1 = GU_RGBA(35,105,35,255);
    unsigned int leaves2 = GU_RGBA(55,135,45,255);

    addBox(
        x-0.25f*scale, y, z-0.25f*scale,
        0.5f*scale, 2.4f*scale, 0.5f*scale,
        trunk
    );

    addPyramid(
        x, y+1.5f*scale, z,
        1.5f*scale, 2.5f*scale,
        leaves1
    );

    addPyramid(
        x, y+2.5f*scale, z,
        1.1f*scale, 2.2f*scale,
        leaves2
    );
}

static void buildScene(void)
{
    vertexCount = 0;

    for (int z=0; z<CELLS; z++)
    {
        for (int x=0; x<CELLS; x++)
        {
            float x0=-16.0f+x*4.0f;
            float z0=-16.0f+z*4.0f;

            Vertex a=vertex(
                GU_RGBA(45,115,35,255),
                x0,heights[z][x],z0
            );

            Vertex b=vertex(
                GU_RGBA(65,135,40,255),
                x0+4,heights[z][x+1],z0
            );

            Vertex c=vertex(
                GU_RGBA(55,125,35,255),
                x0,heights[z+1][x],z0+4
            );

            Vertex d=vertex(
                GU_RGBA(70,140,45,255),
                x0+4,heights[z+1][x+1],z0+4
            );

            triangle(a,b,c);
            triangle(b,d,c);
        }
    }

    addTree(1,1,1.0f);
    addTree(7,1,1.2f);
    addTree(1,7,1.1f);
    addTree(7,7,0.9f);
    addTree(3,2,0.8f);
    addTree(5,6,1.0f);
}

int main(void)
{
    buildScene();
    sceKernelDcacheWritebackAll();

    sceGuInit();
    sceGuStart(GU_DIRECT,displayList);

    sceGuDrawBuffer(
        GU_PSM_8888,(void*)0,STRIDE
    );

    sceGuDispBuffer(
        WIDTH,HEIGHT,(void*)0x88000,STRIDE
    );

    sceGuOffset(
        2048-WIDTH/2,2048-HEIGHT/2
    );

    sceGuViewport(2048,2048,WIDTH,HEIGHT);
    sceGuScissor(0,0,WIDTH,HEIGHT);

    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDisable(GU_CULL_FACE);
    sceGuDisable(GU_DEPTH_TEST);

    sceGuFinish();
    sceGuSync(0,0);
    sceGuDisplay(GU_TRUE);

    while (1)
    {
        sceGuStart(GU_DIRECT,displayList);

        sceGuClearColor(
            GU_RGBA(105,175,210,255)
        );

        sceGuClear(GU_COLOR_BUFFER_BIT);

        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();

        sceGumPerspective(
            55.0f,16.0f/9.0f,0.5f,100.0f
        );

        sceGumMatrixMode(GU_VIEW);
        sceGumLoadIdentity();

        ScePspFVector3 camera={0.0f,11.0f,23.0f};
        ScePspFVector3 target={0.0f,0.5f,0.0f};
        ScePspFVector3 up={0.0f,1.0f,0.0f};

        sceGumLookAt(&camera,&target,&up);

        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();

        sceGumDrawArray(
            GU_TRIANGLES,
            GU_COLOR_8888 |
            GU_VERTEX_32BITF |
            GU_TRANSFORM_3D,
            vertexCount,
            NULL,
            scene
        );

        sceGuFinish();
        sceGuSync(0,0);

        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }

    return 0;
}
