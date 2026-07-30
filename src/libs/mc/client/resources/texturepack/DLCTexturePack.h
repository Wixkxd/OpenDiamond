#pragma once

#include "AbstractTexturePack.h"

namespace mc
{

class DLCPack;

class DLCTexturePack : public AbstractTexturePack
{
public:
    unsigned int field_0xF0;
    unsigned int field_0xF4;
    unsigned int field_0xF8;
    unsigned int field_0xFC;
    unsigned int field_0x100;
    unsigned int field_0x104;

    void loadIcon()
    {
        ((void(*)(DLCTexturePack*))0x030B470C)(this);
    }
    void loadName()
    {
        ((void(*)(DLCTexturePack*))0x030B48EC)(this);
    }
    void loadDescription()
    {
        ((void(*)(DLCTexturePack*))0x030B4C68)(this);
    }
    static DLCTexturePack *__ct(DLCTexturePack *ptr, unsigned int arg2, DLCPack *arg3, TexturePack *arg4)
    {
        return ((DLCTexturePack*(*)(DLCTexturePack*,unsigned int,DLCPack*,TexturePack*))0x030B4F04)(ptr, arg2, arg3, arg4);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(DLCTexturePack*,bool))0x030B5204)(this, disposing);
    }
    void getResource(const mstd::wstring &arg1)
    {
        ((void(*)(DLCTexturePack*,const mstd::wstring&))0x030B5458)(this, arg1);
    }
    void getDLCPack()
    {
        ((void(*)(DLCTexturePack*))0x030B54F4)(this);
    }
    void getDesc1()
    {
        ((void(*)(DLCTexturePack*))0x030B54FC)(this);
    }
    void getName(const mstd::wstring &name)
    {
        ((void(*)(DLCTexturePack*,const mstd::wstring&))0x030B57F0)(this, name);
    }
    void getWorldName(const mstd::wstring &name)
    {
        ((void(*)(DLCTexturePack*,const mstd::wstring&))0x030B5AE4)(this, name);
    }
    void loadComparison()
    {
        ((void(*)(DLCTexturePack*))0x030B5C10)(this);
    }
    void getResourceImplementation(const mstd::wstring &arg1)
    {
        ((void(*)(DLCTexturePack*,const mstd::wstring&))0x030B5DBC)(this, arg1);
    }
    bool hasFile(const mstd::wstring &arg1)
    {
        return ((bool(*)(DLCTexturePack*,const mstd::wstring&))0x030B5DC4)(this, arg1);
    }
    bool isTerrainUpdateCompatible()
    {
        return ((bool(*)(DLCTexturePack*))0x030B5E14)(this);
    }
    void getPath(bool arg1, char const *arg2)
    {
        ((void(*)(DLCTexturePack*,bool,char const*))0x030B5E1C)(this, arg1, arg2);
    }
    void getAnimationString(const mstd::wstring &arg1, const mstd::wstring &arg2, const mstd::wstring &arg3)
    {
        ((void(*)(DLCTexturePack*,const mstd::wstring&,const mstd::wstring&,const mstd::wstring&))0x030B5EB8)(this, arg1, arg2, arg3);
    }
    void getImageResource(const mstd::wstring &arg1, bool arg2, bool arg3, const mstd::wstring &arg4)
    {
        ((void(*)(DLCTexturePack*,const mstd::wstring&,bool,bool,const mstd::wstring&))0x030B624C)(this, arg1, arg2, arg3, arg4);
    }
    void loadMaterialTable()
    {
        ((void(*)(DLCTexturePack*))0x030B63CC)(this);
    }
    void loadColourTable()
    {
        ((void(*)(DLCTexturePack*))0x030B6598)(this);
    }
    void loadStructureManager()
    {
        ((void(*)(DLCTexturePack*))0x030B68EC)(this);
    }
    bool hasData()
    {
        return ((bool(*)(DLCTexturePack*))0x030B6948)(this);
    }
    bool hasValidData()
    {
        return ((bool(*)(DLCTexturePack*))0x030B6950)(this);
    }
    bool isLoadingData()
    {
        return ((bool(*)(DLCTexturePack*))0x030B6958)(this);
    }
    void loadCustomModels()
    {
        ((void(*)(DLCTexturePack*))0x030B6960)(this);
    }
    void loadBehaviours()
    {
        ((void(*)(DLCTexturePack*))0x030B6E6C)(this);
    }
    static void packMounted(void *arg1, int arg2, unsigned int arg3, unsigned int arg4)
    {
        ((void(*)(void*,int,unsigned int,unsigned int))0x030B71AC)(arg1, arg2, arg3, arg4);
    }
    void loadData()
    {
        ((void(*)(DLCTexturePack*))0x030B8048)(this);
    }
    void loadUI()
    {
        ((void(*)(DLCTexturePack*))0x030B820C)(this);
    }
    void unloadUI()
    {
        ((void(*)(DLCTexturePack*))0x030B83CC)(this);
    }
    void unloadAudio()
    {
        ((void(*)(DLCTexturePack*))0x030B847C)(this);
    }
    void getArchiveFile()
    {
        ((void(*)(DLCTexturePack*))0x030B8480)(this);
    }
    void getDLCParentPackId()
    {
        ((void(*)(DLCTexturePack*))0x030B8488)(this);
    }
    void getDLCInfoParentPack()
    {
        ((void(*)(DLCTexturePack*))0x030B849C)(this);
    }
    void getDLCSubPackId()
    {
        ((void(*)(DLCTexturePack*))0x030B84B0)(this);
    }
};
MC_CHECK_SIZE(DLCTexturePack, 0x108);
    
} // namespace mc
