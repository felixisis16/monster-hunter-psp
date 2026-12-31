
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>

PSP_MODULE_INFO("Monster Hunter PSP", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int exit_callback(int arg1, int arg2, void *common)
{
    sceKernelExitGame();
    return 0;
}

int CallbackThread(SceSize args, void *argp)
{
    int cbid = sceKernelCreateCallback(
        "Exit Callback",
        exit_callback,
        NULL
    );

    sceKernelRegisterExitCallback(cbid);
    sceKernelSleepThreadCB();

    return 0;
}

int SetupCallbacks(void)
{
    int thid = sceKernelCreateThread(
        "update_thread",
        CallbackThread,
        0x11,
        0xFA0,
        0,
        NULL
    );

    if (thid >= 0)
        sceKernelStartThread(thid, 0, NULL);

    return thid;
}

int main(int argc, char *argv[])
{
    SetupCallbacks();

    pspDebugScreenInit();

    pspDebugScreenSetTextColor(0xFFFFFFFF);

    pspDebugScreenPrintf(
        "MONSTER HUNTER PSP\n\n"
        "Projeto iniciado!\n\n"
        "Bem-vindo, cacador!\n\n"
        "Preparando a floresta ancestral...\n\n"
        "Versao: 0.2\n"
    );

    while (1)
    {
        sceDisplayWaitVblankStart();
    }

    return 0;
}
