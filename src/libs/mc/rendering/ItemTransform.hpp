#pragma once

#include <libs/mc/util/Vector3f.hpp>
#include <libs/mc/internal/common.h>

namespace mc
{

class ItemTransform
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;

    static ItemTransform *__ct(ItemTransform *ptr, Vector3f arg2, Vector3f arg3, Vector3f arg4, bool arg5)
    {
        return ((ItemTransform*(*)(ItemTransform*,Vector3f,Vector3f,Vector3f,bool))0x03161D48)(ptr, arg2, arg3, arg4, arg5);
    }
    static void deserialize(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(float,float,float,float,float,float,float,float,float))0x0316203C)(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
};
MC_CHECK_SIZE(ItemTransform, 0x24);

} // namespace mc
