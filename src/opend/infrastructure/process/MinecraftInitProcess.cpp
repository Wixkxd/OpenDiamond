#include "MinecraftInitProcess.h"

hook::ReplaceFunc<void> MinecraftInitProcess::minecraftMainHook;
void (*MinecraftInitProcess::initFuncPtr)();

void MinecraftInitProcess::minecraftMain()
{
    minecraftMainHook.real();
    initFuncPtr();
}

void MinecraftInitProcess::setup(void (*initFuncPtr)())
{
    MinecraftInitProcess::initFuncPtr = initFuncPtr;
    minecraftMainHook.replace(0x031B26C0, minecraftMain);
}