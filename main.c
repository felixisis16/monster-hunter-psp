#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>

PSP_MODULE_INFO("Monster Hunter PSP", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int main(int argc, char *argv[])
{
    pspDebugScreenInit();

    pspDebugScreenSetTextColor(0xFFFFFFFF);

    pspDebugScreenPrintf(
        "MONSTER HUNTER PSP\n\n"
        "Projeto iniciado!\n\n"
        "Bem-vindo, cacador!\n\n"
        "Preparando a floresta ancestral...\n\n"
        "Versao: 0.1\n"
    );

    sceKernelSleepThread();

    return 0;
}
