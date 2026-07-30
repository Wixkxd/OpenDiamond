#pragma once

#include <libs/hook/ReplaceFunc.hpp>

class MinecraftInitProcess
{
    static hook::ReplaceFunc<void> minecraftMainHook;
    static void (*initFuncPtr)();
    static void minecraftMain();

public:
    static void setup(void (*initFuncPtr)());
};