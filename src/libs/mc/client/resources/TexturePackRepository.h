#pragma once

#include <unordered_map>

#include <libs/mc/internal/common.h>

namespace mc
{

class File;
class Minecraft;
class TexturePack;
class DLCPack;
class DefaultTexturePack;

class TexturePackRepository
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
    std::unordered_map<unsigned int, TexturePack*> *field_0x60;
    unsigned int field_0x64;
    unsigned int field_0x68;
    unsigned int field_0x6C;
    unsigned int field_0x70;
    unsigned int field_0x74;
    unsigned int field_0x78;
    unsigned int field_0x7C;
    unsigned int field_0x80;

    TexturePack *getSelected()
    {
        return ((TexturePack*(*)(TexturePackRepository*))0x0338B8D0)(this);
    }
    void clearInvalidTexturePacks()
    {
        ((void(*)(TexturePackRepository*))0x03392D70)(this);
    }
    static TexturePackRepository *__ct(TexturePackRepository *ptr, File arg2, Minecraft *arg3)
    {
        return ((TexturePackRepository*(*)(TexturePackRepository*,File,Minecraft*))0x033973F0)(ptr, arg2, arg3);
    }
    void addDebugPacks()
    {
        ((void(*)(TexturePackRepository*))0x033975B4)(this);
    }
    void selectSkin(TexturePack *arg1)
    {
        ((void(*)(TexturePackRepository*,TexturePack*))0x033975B8)(this, arg1);
    }
    void getSelectedId()
    {
        ((void(*)(TexturePackRepository*))0x033975E4)(this);
    }
    void getTexturePackIdNames()
    {
        ((void(*)(TexturePackRepository*))0x033980F0)(this);
    }
    void selectTexturePackById(unsigned int arg1, bool arg2)
    {
        ((void(*)(TexturePackRepository*,unsigned int,bool))0x0339825C)(this, arg1, arg2);
    }
    TexturePack *getTexturePackById(unsigned int arg1)
    {
        return ((TexturePack*(*)(TexturePackRepository*,unsigned int))0x0339838C)(this, arg1);
    }
    void addTexturePackFromDLC(DLCPack *arg1, unsigned int arg2)
    {
        ((void(*)(TexturePackRepository*,DLCPack*,unsigned int))0x033983E4)(this, arg1, arg2);
    }
    void updateUI()
    {
        ((void(*)(TexturePackRepository*))0x03398488)(this);
    }
    bool needsUIUpdate()
    {
        ((bool(*)(TexturePackRepository*))0x0339851C)(this);
    }
    int getTexturePackCount()
    {
        return ((int(*)(TexturePackRepository*))0x03398544)(this);
    }
    void getTexturePackByIndex(unsigned int arg1)
    {
        ((void(*)(TexturePackRepository*,unsigned int))0x033986E0)(this, arg1);
    }
    void getTexturePackIndexByPackId(unsigned int arg1)
    {
        ((void(*)(TexturePackRepository*,unsigned int))0x0339873C)(this, arg1);
    }
};
MC_CHECK_SIZE(TexturePackRepository, 0x84);

} // namespace mc
