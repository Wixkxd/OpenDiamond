#pragma once

#include <libs/mc/util/ArrayWithLength.hpp>

namespace mc
{

class Biome;
class Node;

class System
{
public:
    enum ETimeGranularity
    {
        MILLISECONDS,
        MICROSECONDS,
        NANOSECONDS
    };

    static void arraycopy(arrayWithLength<unsigned char> arg1, unsigned int arg2, arrayWithLength<unsigned char> *arg3, unsigned int arg4, unsigned int arg5)
    {
        ((void(*)(arrayWithLength<unsigned char>,unsigned int,arrayWithLength<unsigned char>*,unsigned int,unsigned int))0x02994114)(arg1, arg2, arg3, arg4, arg5);
    }
    static void arraycopy(arrayWithLength<Node*> arg1, unsigned int arg2, arrayWithLength<Node*> *arg3, unsigned int arg4, unsigned int arg5)
    {
        ((void(*)(arrayWithLength<Node*>,unsigned int,arrayWithLength<Node*>*,unsigned int,unsigned int))0x02994138)(arg1, arg2, arg3, arg4, arg5);
    }
    static void arraycopy(arrayWithLength<Biome*> arg1, unsigned int arg2, arrayWithLength<Biome*> *arg3, unsigned int arg4, unsigned int arg5)
    {
        ((void(*)(arrayWithLength<Biome*>,unsigned int,arrayWithLength<Biome*>*,unsigned int,unsigned int))0x0299417C)(arg1, arg2, arg3, arg4, arg5);
    }
    static void arraycopy(arrayWithLength<int> arg1, unsigned int arg2, arrayWithLength<int> *arg3, unsigned int arg4, unsigned int arg5)
    {
        ((void(*)(arrayWithLength<int>,unsigned int,arrayWithLength<int>*,unsigned int,unsigned int))0x029941C0)(arg1, arg2, arg3, arg4, arg5);
    }
    static void arraycopy(arrayWithLength<unsigned short> arg1, unsigned int arg2, arrayWithLength<unsigned short> *arg3, unsigned int arg4, unsigned int arg5)
    {
        ((void(*)(arrayWithLength<unsigned short>,unsigned int,arrayWithLength<unsigned short>*,unsigned int,unsigned int))0x029941EC)(arg1, arg2, arg3, arg4, arg5);
    }
    static unsigned long long processTime(ETimeGranularity arg1)
    {
        return ((unsigned long long(*)(ETimeGranularity))0x02994218)(arg1);
    }
    static unsigned long long processTimeInSeconds()
    {
        return ((unsigned long long(*)())0x029943C0)();
    }
    static unsigned long long processTimeInMilliSecs()
    {
        return ((unsigned long long(*)())0x02994408)();
    }
    static unsigned long long processTimeInNanoSecs()
    {
        return ((unsigned long long(*)())0x0299441C)();
    }
    static unsigned long long currentRealTimeMillis()
    {
        return ((unsigned long long(*)())0x02994430)();
    }
    static unsigned long long currentUnixEpochTimeSeconds()
    {
        return ((unsigned long long(*)())0x029944B4)();
    }
    static void ReverseUSHORT(unsigned short *arg1)
    {
        ((void(*)(unsigned short*))0x029944F8)(arg1);
    }
    static void ReverseSHORT(short *arg1)
    {
        ((void(*)(short*))0x0299451C)(arg1);
    }
    static void ReverseULONG(unsigned int *arg1)
    {
        ((void(*)(unsigned int*))0x02994540)(arg1);
    }
    static void ReverseINT(int *arg1)
    {
        ((void(*)(int*))0x02994574)(arg1);
    }
    static void ReverseULONGLONG(long long *arg1)
    {
        ((void(*)(long long*))0x029945A8)(arg1);
    }
    static void ReverseCHAR16A(wchar_t *arg1, int arg2)
    {
        ((void(*)(wchar_t*,int))0x02994604)(arg1, arg2);
    }
};

} // namespace mc
