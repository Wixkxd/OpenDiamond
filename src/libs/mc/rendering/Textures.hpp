#pragma once

#include "TextureName.hpp"
#include "C4JRender.hpp"
#include <libs/mc/util/ArrayWithLength.hpp>
#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class BufferedImage;
class Entity;
class MemTextureProcessor;
class Options;
class ResourceLocation;
class TextureAtlas;
class TexturePackRepository;

class Textures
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
    unsigned int field_0xA0;
    unsigned int field_0xA4;
    unsigned int field_0xA8;
    unsigned int field_0xAC;
    TextureAtlas *terrainAtlas;
    TextureAtlas *itemsAtlas;
    unsigned int field_0xB8;
    unsigned int field_0xBC;

    static bool IsTUImage(_TEXTURE_NAME arg1, const mstd::wstring &arg2)
    {
        return ((bool(*)(_TEXTURE_NAME,const mstd::wstring&))0x0338B7E4)(arg1, arg2);
    }
    static bool IsOriginalImage(_TEXTURE_NAME arg1, const mstd::wstring &arg2)
    {
        return ((bool(*)(_TEXTURE_NAME,const mstd::wstring&))0x0338BACC)(arg1, arg2);
    }
    void readImage(_TEXTURE_NAME arg1, const mstd::wstring &arg2)
    {
        ((void(*)(Textures*,_TEXTURE_NAME,const mstd::wstring&))0x0338BBB8)(this, arg1, arg2);
    }
    void setTextureFormat(const mstd::wstring &arg1)
    {
        ((void(*)(Textures*,const mstd::wstring&))0x0338C0FC)(this, arg1);
    }
    void anaglyph(arrayWithLength<int> arg1)
    {
        ((void(*)(Textures*,arrayWithLength<int>))0x0338C10C)(this, arg1);
    }
    void loadTexture(BufferedImage *arg1, int arg2, bool arg3, bool arg4)
    {
        ((void(*)(Textures*,BufferedImage*,int,bool,bool))0x0338C3CC)(this, arg1, arg2, arg3, arg4);
    }
    void loadTexture(_TEXTURE_NAME arg1, const mstd::wstring &arg2)
    {
        ((void(*)(Textures*,_TEXTURE_NAME,const mstd::wstring&))0x0338D08C)(this, arg1, arg2);
    }
    void loadIndexedTextures()
    {
        ((void(*)(Textures*))0x0338D8C4)(this);
    }
    static Textures *__ct(Textures *ptr, TexturePackRepository *arg2, Options *arg3)
    {
        return ((Textures*(*)(Textures*,TexturePackRepository*,Options*))0x0338DA24)(ptr, arg2, arg3);
    }
    void loadTexturePixels(BufferedImage *arg1, arrayWithLength<int> arg2)
    {
        ((void(*)(Textures*,BufferedImage*,arrayWithLength<int>))0x0338EB4C)(this, arg1, arg2);
    }
    void loadTexturePixels(BufferedImage *arg1)
    {
        ((void(*)(Textures*,BufferedImage*))0x0338EC14)(this, arg1);
    }
    void loadTexturePixels(_TEXTURE_NAME arg1, const mstd::wstring &arg2)
    {
        ((void(*)(Textures*,_TEXTURE_NAME,const mstd::wstring&))0x0338ED3C)(this, arg1, arg2);
    }
    void bind(int textureId)
    {
        ((void(*)(Textures*,int))0x0338EE78)(this, textureId);
    }
    void bindTexture(const mstd::wstring &arg1)
    {
        ((void(*)(Textures*,const mstd::wstring&))0x0338EE94)(this, arg1);
    }
    void loadTexture(int arg1)
    {
        ((void(*)(Textures*,int))0x0338EEEC)(this, arg1);
    }
    void bindTexture(ResourceLocation const *resource)
    {
        ((void(*)(Textures*,ResourceLocation const*))0x0338F014)(this, resource);
    }
    void bindTextureLayers(ResourceLocation const *arg1)
    {
        ((void(*)(Textures*,ResourceLocation const*))0x0338F0F0)(this, arg1);
    }
    ResourceLocation *getTextureLocation(int iconType)
    {
        return ((ResourceLocation*(*)(Textures*,int))0x0338F438)(this, iconType);
    }
    void getTextureLocation(mc_boost::shared_ptr<Entity> &arg1)
    {
        ((void(*)(Textures*,mc_boost::shared_ptr<Entity>&))0x0338F464)(this, arg1);
    }
    void clearLastBoundId()
    {
        ((void(*)(Textures*))0x0338F688)(this);
    }
    void loadTexture(BufferedImage *bufferedImage, int textureId)
    {
        ((void(*)(Textures*,BufferedImage*,int))0x0338F694)(this, bufferedImage, textureId);
    }
    void getTexture(BufferedImage *arg1, C4JRender::eTextureFormat arg2, bool arg3)
    {
        ((void(*)(Textures*,BufferedImage*,C4JRender::eTextureFormat,bool))0x03390318)(this, arg1, arg2, arg3);
    }
    void replaceTexture(arrayWithLength<int> arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(Textures*,arrayWithLength<int>,int,int,int))0x033903BC)(this, arg1, arg2, arg3, arg4);
    }
    void replaceTextureDirect(arrayWithLength<int> arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(Textures*,arrayWithLength<int>,int,int,int))0x03390860)(this, arg1, arg2, arg3, arg4);
    }
    void replaceTextureDirect(arrayWithLength<short> arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(Textures*,arrayWithLength<short>,int,int,int))0x03390944)(this, arg1, arg2, arg3, arg4);
    }
    void releaseTexture(int textureId)
    {
        ((void(*)(Textures*,int))0x03390CD4)(this, textureId);
    }
    void addMemTexture(const mstd::wstring &arg1, MemTextureProcessor *arg2)
    {
        ((void(*)(Textures*,const mstd::wstring&,MemTextureProcessor*))0x03391A94)(this, arg1, arg2);
    }
    void loadMemTexture(const mstd::wstring &arg1, const mstd::wstring &arg2)
    {
        ((void(*)(Textures*,const mstd::wstring&,const mstd::wstring&))0x03391C20)(this, arg1, arg2);
    }
    void loadMemTexture(const mstd::wstring &arg1, int arg2)
    {
        ((void(*)(Textures*,const mstd::wstring&,int))0x03391F7C)(this, arg1, arg2);
    }
    void removeMemTexture(const mstd::wstring &arg1)
    {
        ((void(*)(Textures*,const mstd::wstring&))0x03392680)(this, arg1);
    }
    void tick(bool arg1, bool arg2, bool arg3)
    {
        ((void(*)(Textures*,bool,bool,bool))0x03392904)(this, arg1, arg2, arg3);
    }
    void freeStitch()
    {
        ((void(*)(Textures*))0x03392C3C)(this);
    }
    void stitch()
    {
        ((void(*)(Textures*))0x03392D20)(this);
    }
    void reloadAll()
    {
        ((void(*)(Textures*))0x03392DE0)(this);
    }
    void getMissingIcon(int arg1)
    {
        ((void(*)(Textures*,int))0x033930B8)(this, arg1);
    }
};
MC_CHECK_SIZE(Textures, 0xC0);

} // namespace mc
