#pragma once

#include <libs/mc/internal/std/string.hpp>
#include "IconRegister.hpp"

namespace mc
{

class TexturePack;
class TextureAtlasSprite;
class BufferedImage;

class TextureAtlas : public IconRegister
{
public:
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
    unsigned int field_0x40;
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
    unsigned int field_0x90;
    unsigned int field_0x94;
    unsigned int field_0x98;
    unsigned int field_0x9C;

    void addIcon(bool terrain, int y, int x, const mstd::wstring &id)
    {
        ((void(*)(TextureAtlas*,bool,int,int,const mstd::wstring&))0x03366AD4)(this, terrain, y, x, id);
    }
    void addIconWithName(bool terrain, int y, int x, const mstd::wstring &id, const mstd::wstring &name)
    {
        ((void(*)(TextureAtlas*,bool,int,int,const mstd::wstring&,const mstd::wstring&))0x03366D10)(this, terrain, y, x, id, name);
    }
    void addIconSize(bool terrain, int y, int x, const mstd::wstring &id, int arg5, int arg6)
    {
        ((void(*)(TextureAtlas*,bool,int,int,const mstd::wstring&,int,int))0x03366F58)(this, terrain, y, x, id, arg5, arg6);
    }
    void loadUVs()
    {
        ((void(*)(TextureAtlas*))0x03367220)(this);
    }
    static TextureAtlas *__ct(TextureAtlas *ptr, int arg2, const mstd::wstring &arg3, const mstd::wstring &arg4, BufferedImage *arg5, bool arg6)
    {
        return ((TextureAtlas*(*)(TextureAtlas*,int,const mstd::wstring&,const mstd::wstring&,BufferedImage*,bool))0x0337DCA4)(ptr, arg2, arg3, arg4, arg5, arg6);
    }
    void makeTextureAnimated(TexturePack *arg1, TextureAtlasSprite *arg2)
    {
        ((void(*)(TextureAtlas*,TexturePack*,TextureAtlasSprite*))0x0337E630)(this, arg1, arg2);
    }
    void stitch()
    {
        ((void(*)(TextureAtlas*))0x0337ED58)(this);
    }
    void freeStitch()
    {
        ((void(*)(TextureAtlas*))0x0337FEBC)(this);
    }
    void cycleAnimationFrames()
    {
        ((void(*)(TextureAtlas*))0x0337FF38)(this);
    }
    void getStitchedTexture()
    {
        ((void(*)(TextureAtlas*))0x0337FF9C)(this);
    }
    TextureAtlasSprite *registerIcon(const mstd::wstring &arg1)
    {
        return ((TextureAtlasSprite*(*)(TextureAtlas*,const mstd::wstring&))0x0337FFA4)(this, arg1);
    }
    int getIconType()
    {
        return ((int(*)(TextureAtlas*))0x03380018)(this);
    }
    void getMissingIcon()
    {
        ((void(*)(TextureAtlas*))0x03380020)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(TextureAtlas*,bool))0x03382258)(this, disposing);
    }
};
MC_CHECK_SIZE(TextureAtlas, 0xA0);

} // namespace mc
