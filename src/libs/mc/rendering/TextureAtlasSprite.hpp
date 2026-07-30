#pragma once

#include <vector>

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class Texture;

class TextureAtlasSprite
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
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    Texture *texture;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    unsigned int field_0x54;
    unsigned int field_0x58;
    unsigned int field_0x5C;
    unsigned int field_0x60;
    unsigned int field_0x64;
    unsigned int field_0x68;
    unsigned int field_0x6C;
    unsigned int field_0x70;
    unsigned int field_0x74;
    unsigned int field_0x78;
    unsigned int field_0x7C;
    unsigned int field_0x80;
    unsigned int field_0x84;
    unsigned int field_0x88;
    unsigned int field_0x8C;
    mc_ghs::VTable *vtable;

    static TextureAtlasSprite *__ct(TextureAtlasSprite *ptr, const mstd::wstring &id, const mstd::wstring &name, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
    {
        return ((TextureAtlasSprite*(*)(TextureAtlasSprite*,const mstd::wstring&,const mstd::wstring&,float,float,float,float,float,float))0x03387370)(ptr, id, name, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    static void create(const mstd::wstring &arg1)
    {
        ((void(*)(const mstd::wstring&))0x0338754C)(arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(TextureAtlasSprite*,bool))0x0338771C)(this, disposing);
    }
    void initUVs(float arg1, float arg2, float arg3, float arg4)
    {
        ((void(*)(TextureAtlasSprite*,float,float,float,float))0x03387870)(this, arg1, arg2, arg3, arg4);
    }
    void init(Texture *arg1, std::vector<Texture*> *arg2, int arg3, int arg4, int arg5, int arg6, bool arg7)
    {
        ((void(*)(TextureAtlasSprite*,Texture*,std::vector<Texture*>*,int,int,int,int,bool))0x03387884)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    int getX()
    {
        return ((int(*)(TextureAtlasSprite*))0x03387B38)(this);
    }
    int getY()
    {
        return ((int(*)(TextureAtlasSprite*))0x03387B40)(this);
    }
    int getWidth()
    {
        return ((int(*)(TextureAtlasSprite*))0x03387B48)(this);
    }
    int getHeight()
    {
        return ((int(*)(TextureAtlasSprite*))0x03387B50)(this);
    }
    float getU0(bool arg1)
    {
        return ((float(*)(TextureAtlasSprite*,bool))0x03387B58)(this, arg1);
    }
    float getU1(bool arg1)
    {
        return ((float(*)(TextureAtlasSprite*,bool))0x03387B70)(this, arg1);
    }
    float getU(double arg1)
    {
        return ((float(*)(TextureAtlasSprite*,double))0x03387B88)(this, arg1);
    }
    float getV0(bool arg1)
    {
        return ((float(*)(TextureAtlasSprite*,bool))0x03387C44)(this, arg1);
    }
    float getV1(bool arg1)
    {
        return ((float(*)(TextureAtlasSprite*,bool))0x03387C5C)(this, arg1);
    }
    float getV(double arg1)
    {
        return ((float(*)(TextureAtlasSprite*,double))0x03387C74)(this, arg1);
    }
    void adjustUVs(float &arg1, float &arg2, float &arg3, float &arg4)
    {
        ((void(*)(TextureAtlasSprite*,float&,float&,float&,float&))0x03387D30)(this, arg1, arg2, arg3, arg4);
    }
    void adjustU(float &arg1, float &arg2)
    {
        ((void(*)(TextureAtlasSprite*,float&,float&))0x03387DEC)(this, arg1, arg2);
    }
    void getName(const mstd::wstring &name)
    {
        ((void(*)(TextureAtlasSprite*,const mstd::wstring&))0x03387E44)(this, name);
    }
    int getSourceWidth()
    {
        return ((int(*)(TextureAtlasSprite*))0x03387EBC)(this);
    }
    int getSourceHeight()
    {
        return ((int(*)(TextureAtlasSprite*))0x03387EE0)(this);
    }
    void uploadInterpolatedFrame()
    {
        ((void(*)(TextureAtlasSprite*))0x0338890C)(this);
    }
    void cycleFrames()
    {
        ((void(*)(TextureAtlasSprite*))0x03388F10)(this);
    }
    int getFrames()
    {
        return ((int(*)(TextureAtlasSprite*))0x03389110)(this);
    }
    void loadAnimationFrames(const mstd::wstring &arg1)
    {
        ((void(*)(TextureAtlasSprite*,const mstd::wstring&))0x03389B2C)(this, arg1);
    }
    int getFlags()
    {
        return ((int(*)(TextureAtlasSprite*))0x03389FB8)(this);
    }
    void setFlags(int arg1)
    {
        ((void(*)(TextureAtlasSprite*,int))0x03389FC0)(this, arg1);
    }
    void freeFrameTextures()
    {
        ((void(*)(TextureAtlasSprite*))0x0338A7C4)(this);
    }
    bool hasOwnData()
    {
        return ((bool(*)(TextureAtlasSprite*))0x0338A904)(this);
    }
};
MC_CHECK_SIZE(TextureAtlasSprite, 0x94);

} // namespace mc
