#pragma once

#include <libs/mc/util/MinecraftColour.hpp>
#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class DyeColor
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
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int color; // RGB
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;

    void getBlockData()
    {
        ((void(*)(DyeColor*))0x022AB3C8)(this);
    }
    static const DyeColor *byItemData(int arg1)
    {
        return ((const DyeColor*(*)(int))0x022AB3D0)(arg1);
    }
    static DyeColor *__ct(DyeColor *ptr, int arg1, int arg2, const mstd::wstring &arg3, int arg4, int arg5, int arg6, eMinecraftColour arg7, eMinecraftColour arg8, eMinecraftColour arg9)
    {
        return ((DyeColor*(*)(DyeColor*,int,int,const mstd::wstring&,int,int,int,eMinecraftColour,eMinecraftColour,eMinecraftColour))0x022C3BD0)(ptr, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void getItemData()
    {
        ((void(*)(DyeColor*))0x022C3D64)(this);
    }
    static void staticCtor()
    {
        ((void(*)())0x022C3D6C)();
    }
    void getName()
    {
        ((void(*)(DyeColor*))0x022C49D8)(this);
    } // NOTE: Arguments may be incorrect
    void getUseName()
    {
        ((void(*)(DyeColor*))0x022C49E0)(this);
    }
    void getTextureDiffuseColor()
    {
        ((void(*)(DyeColor*))0x022C49E8)(this);
    }
    void getTextureDiffuseColors()
    {
        ((void(*)(DyeColor*))0x022C49F0)(this);
    }
    void getShulkerColor()
    {
        ((void(*)(DyeColor*))0x022C4A14)(this);
    }
    void getBedColor()
    {
        ((void(*)(DyeColor*))0x022C4A1C)(this);
    }
    static const DyeColor * byBlockData(int arg1)
    {
        return ((const DyeColor*(*)(int))0x022C4A24)(arg1);
    }
    void toString()
    {
        ((void(*)(DyeColor*))0x022C4A44)(this);
    }
    void getSerializedName()
    {
        ((void(*)(DyeColor*))0x022C4ADC)(this);
    }
};

} // namespace mc
