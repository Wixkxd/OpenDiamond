#pragma once

namespace mc
{

class MemoryTracker
{
public:
    static int genLists(int arg1)
    {
        return ((int(*)(int))0x0316A544)(arg1);
    }
    static void releaseTextures()
    {
        ((void(*)())0x03193BC8)();
    }
    static void release()
    {
        ((void(*)())0x03193C5C)();
    }
    static void releaseLists(int arg1)
    {
        ((void(*)(int))0x031AE4EC)(arg1);
    }
    static void genTextures()
    {
        ((void(*)())0x031D24E0)();
    }
    static void createByteBuffer(int arg1)
    {
        ((void(*)(int))0x031D2530)(arg1);
    }
    static void createIntBuffer(int arg1)
    {
        ((void(*)(int))0x031D2540)(arg1);
    }
    static void createFloatBuffer(int arg1)
    {
        ((void(*)(int))0x031D2580)(arg1);
    }
};

} // namespace mc
