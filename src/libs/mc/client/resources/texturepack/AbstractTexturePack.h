#pragma once

#include <utils/InstanceAddress.h>

#include <libs/mc/internal/common.h>
#include <libs/mc/internal/ghs/VTable.hpp>

#include "TexturePack.h"

namespace mc
{

class AbstractTexturePack;

} // namespace mc

namespace mc_vtbl
{

struct VTable_AbstractTexturePack_Functions
{
    MC_VFUNC(void, mc::AbstractTexturePack, __dt__Fv, bool);
    MC_VFUNC(void, mc::AbstractTexturePack, __pure_virtual_called);
    MC_VFUNC(void, mc::AbstractTexturePack, __pure_virtual_called_1);
    MC_VFUNC(bool, mc::AbstractTexturePack, hasAudio__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, setHasAudio__Fb);
    MC_VFUNC(void, mc::AbstractTexturePack, __pure_virtual_called_2);
    MC_VFUNC(void, mc::AbstractTexturePack, loadData__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, unload__FP8Textures);
    MC_VFUNC(void, mc::AbstractTexturePack, load__FP8Textures);
    MC_VFUNC(void, mc::AbstractTexturePack, getResource__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wb, const mstd::wstring&, bool);
    MC_VFUNC(void, mc::AbstractTexturePack, getResource__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w);
    MC_VFUNC(unsigned int, mc::AbstractTexturePack, getId__19AbstractTexturePackFv);
    MC_VFUNC(void, mc::AbstractTexturePack, getName__Fv, const mstd::wstring&);
    MC_VFUNC(void, mc::AbstractTexturePack, getDesc1__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, getDesc2__Fv);
    MC_VFUNC(bool, mc::AbstractTexturePack, hasFile__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wb);
    MC_VFUNC(void, mc::AbstractTexturePack, __pure_virtual_called_3);
    MC_VFUNC(void, mc::AbstractTexturePack, __pure_virtual_called_4);
    MC_VFUNC(void, mc::AbstractTexturePack, getPath__FbPCc);
    MC_VFUNC(void, mc::AbstractTexturePack, getAnimationString__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wN21b);
    MC_VFUNC(void, mc::AbstractTexturePack, getImageResource__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wbT2T1);
    MC_VFUNC(void, mc::AbstractTexturePack, loadColourTable__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, loadMaterialTable__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, loadStructureManager__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, loadUI__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, unloadUI__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, unloadAudio__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, getPackIcon__FRUi);
    MC_VFUNC(void, mc::AbstractTexturePack, getPackComparison__FRUi);
    MC_VFUNC(void, mc::AbstractTexturePack, getDLCParentPackId__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, getDLCSubPackId__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, getColourTable__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, getMaterialTable__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, getStructureManager__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, __pure_virtual_called_5);
    MC_VFUNC(void, mc::AbstractTexturePack, getArchiveFile__Fv);
    MC_VFUNC(bool, mc::AbstractTexturePack, HasCustomModel__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w);
    MC_VFUNC(void, mc::AbstractTexturePack, GetCustomModel__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w);
    MC_VFUNC(void, mc::AbstractTexturePack, loadIcon__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, loadComparison__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, loadDescription__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, loadName__Fv);
    MC_VFUNC(void, mc::AbstractTexturePack, __pure_virtual_called_6);
    MC_VFUNC(void, mc::AbstractTexturePack, __pure_virtual_called_7);
    MC_VFUNC(void, mc::AbstractTexturePack, getWorldName__Fv, const mstd::wstring&);
    MC_VFUNC(void, mc::AbstractTexturePack, getAnimationString__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wN21);
};

struct VTable_AbstractTexturePack : public mc_ghs::VTable, public VTable_AbstractTexturePack_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class AbstractTexturePack : public TexturePack
{
public:
    mc_vtbl::VTable_AbstractTexturePack *vtable;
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
    unsigned int field_0xB0;
    unsigned int field_0xB4;
    unsigned int field_0xB8;
    unsigned int field_0xBC;
    unsigned int field_0xC0;
    unsigned int field_0xC4;
    unsigned int field_0xC8;
    unsigned int field_0xCC;
    unsigned int field_0xD0;
    unsigned int field_0xD4;
    unsigned int field_0xD8;
    unsigned int field_0xDC;
    unsigned int field_0xE0;
    unsigned int field_0xE4;
    unsigned int field_0xE8;
    unsigned int field_0xEC;

    static AbstractTexturePack *__ct(AbstractTexturePack *ptr, unsigned int arg2, File *arg3, const mstd::wstring &arg4, TexturePack *arg5)
    {
        return ((AbstractTexturePack*(*)(AbstractTexturePack*,unsigned int,File*,const mstd::wstring&,TexturePack*))0x02F7BE68)(ptr, arg2, arg3, arg4, arg5);
    }
    void loadIcon()
    {
        ((void(*)(AbstractTexturePack*))0x02F7BF90)(this);
    }
    void loadComparison()
    {
        ((void(*)(AbstractTexturePack*))0x02F7BF94)(this);
    }
    void loadDescription()
    {
        ((void(*)(AbstractTexturePack*))0x02F7BF98)(this);
    }
    void loadName()
    {
        ((void(*)(AbstractTexturePack*))0x02F7BF9C)(this);
    }
    void getResource(const mstd::wstring &arg1, bool arg2)
    {
        ((void(*)(AbstractTexturePack*,const mstd::wstring&,bool))0x02F7BFA0)(this, arg1, arg2);
    }
    void unload(Textures *arg1)
    {
        ((void(*)(AbstractTexturePack*,Textures*))0x02F7C028)(this, arg1);
    }
    void load(Textures *arg1)
    {
        ((void(*)(AbstractTexturePack*,Textures*))0x02F7C058)(this, arg1);
    }
    bool hasFile(const mstd::wstring &arg1, bool arg2)
    {
        return ((bool(*)(AbstractTexturePack*,const mstd::wstring&,bool))0x02F7C0E8)(this, arg1, arg2);
    }
    unsigned int getId()
    {
        return ((unsigned int(*)(AbstractTexturePack*))0x02F7C170)(this);
    }
    void getName(const mstd::wstring &name)
    {
        ((void(*)(AbstractTexturePack*,const mstd::wstring&))0x02F7C178)(this, name);
    }
    void getDesc1()
    {
        ((void(*)(AbstractTexturePack*))0x02F7C1F0)(this);
    }
    void getDesc2()
    {
        ((void(*)(AbstractTexturePack*))0x02F7C268)(this);
    }
    void getWorldName(const mstd::wstring &name)
    {
        ((void(*)(AbstractTexturePack*,const mstd::wstring&))0x02F7C2E0)(this, name);
    }
    void getAnimationString(const mstd::wstring &arg1, const mstd::wstring &arg2, const mstd::wstring &arg3, bool arg4)
    {
        ((void(*)(AbstractTexturePack*,const mstd::wstring&,const mstd::wstring&,const mstd::wstring&,bool))0x02F7C358)(this, arg1, arg2, arg3, arg4);
    }
    void getAnimationString(const mstd::wstring &arg1, const mstd::wstring &arg2, const mstd::wstring &arg3)
    {
        ((void(*)(AbstractTexturePack*,const mstd::wstring&,const mstd::wstring&,const mstd::wstring&))0x02F7C368)(this, arg1, arg2, arg3);
    }
    void loadDefaultUI()
    {
        ((void(*)(AbstractTexturePack*))0x02F7D594)(this);
    }
    void loadDefaultColourTable()
    {
        ((void(*)(AbstractTexturePack*))0x02F7D5AC)(this);
    }
    void loadDefaultHTMLColourTable()
    {
        ((void(*)(AbstractTexturePack*))0x02F7D860)(this);
    }
    void loadDefaultStructureManager()
    {
        ((void(*)(AbstractTexturePack*))0x02F7DA00)(this);
    }
    void getImageResource(const mstd::wstring &arg1, bool arg2, bool arg3, const mstd::wstring &arg4)
    {
        ((void(*)(AbstractTexturePack*,const mstd::wstring&,bool,bool,const mstd::wstring&))0x02F7DA7C)(this, arg1, arg2, arg3, arg4);
    }
    void loadColourTable()
    {
        ((void(*)(AbstractTexturePack*))0x02F7DCC0)(this);
    }
    void loadMaterialTable()
    {
        ((void(*)(AbstractTexturePack*))0x02F7DD0C)(this);
    }
    void loadStructureManager()
    {
        ((void(*)(AbstractTexturePack*))0x02F7DD64)(this);
    }
    void loadUI()
    {
        ((void(*)(AbstractTexturePack*))0x02F7DD74)(this);
    }
    void unloadUI()
    {
        ((void(*)(AbstractTexturePack*))0x02F7DD84)(this);
    }
    void unloadAudio()
    {
        ((void(*)(AbstractTexturePack*))0x02F7DD88)(this);
    }
    void getPackIcon(unsigned int &arg1)
    {
        ((void(*)(AbstractTexturePack*,unsigned int&))0x02F7DD8C)(this, arg1);
    }
    void getPackComparison(unsigned int &arg1)
    {
        ((void(*)(AbstractTexturePack*,unsigned int&))0x02F7DDF8)(this, arg1);
    }
    void getDLCParentPackId()
    {
        ((void(*)(AbstractTexturePack*))0x02F7DE64)(this);
    }
    void getDLCSubPackId()
    {
        ((void(*)(AbstractTexturePack*))0x02F7DE6C)(this);
    }
    bool HasCustomModel(const mstd::wstring &arg1)
    {
        return ((bool(*)(AbstractTexturePack*,const mstd::wstring&))0x02F7DFB4)(this, arg1);
    }
    void GetCustomModel(const mstd::wstring &arg1)
    {
        ((void(*)(AbstractTexturePack*,const mstd::wstring&))0x02F7DFEC)(this, arg1);
    }
    void getColourTable()
    {
        ((void(*)(AbstractTexturePack*))0x02FC84E8)(this);
    }
    void getMaterialTable()
    {
        ((void(*)(AbstractTexturePack*))0x02FC84F0)(this);
    }
    void getStructureManager()
    {
        ((void(*)(AbstractTexturePack*))0x02FC84F8)(this);
    }
    void getArchiveFile()
    {
        ((void(*)(AbstractTexturePack*))0x02FC8500)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(AbstractTexturePack*,bool))0x02FC8508)(this, disposing);
    }
    // void getColourTable()
    // {
    //     ((void(*)(AbstractTexturePack*))0x030DC934)(this);
    // }
    // void getMaterialTable()
    // {
    //     ((void(*)(AbstractTexturePack*))0x030DC93C)(this);
    // }
    // void getStructureManager()
    // {
    //     ((void(*)(AbstractTexturePack*))0x030DC944)(this);
    // }
    // void getArchiveFile()
    // {
    //     ((void(*)(AbstractTexturePack*))0x030DC94C)(this);
    // }
    // void getColourTable()
    // {
    //     ((void(*)(AbstractTexturePack*))0x03156094)(this);
    // }
    // void getMaterialTable()
    // {
    //     ((void(*)(AbstractTexturePack*))0x0315609C)(this);
    // }
    // void getStructureManager()
    // {
    //     ((void(*)(AbstractTexturePack*))0x031560A4)(this);
    // }
    // void getArchiveFile()
    // {
    //     ((void(*)(AbstractTexturePack*))0x031560AC)(this);
    // }
};
MC_CHECK_SIZE(AbstractTexturePack, 0xF0);
    
} // namespace mc
