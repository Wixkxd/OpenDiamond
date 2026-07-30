#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class TexturePack
{
public:
    unsigned int field_0x0;

    bool hasAudio()
    {
        return ((bool(*)(TexturePack*))0x02FC80F8)(this);
    }
    void setHasAudio(bool arg1)
    {
        ((void(*)(TexturePack*,bool))0x02FC8100)(this, arg1);
    }
    void loadData()
    {
        ((void(*)(TexturePack*))0x02FC8108)(this);
    }
    void getResource(const mstd::wstring &arg1)
    {
        ((void(*)(TexturePack*,const mstd::wstring&))0x02FC810C)(this, arg1);
    }
    // bool hasAudio()
    // {
    //     return ((bool(*)(TexturePack*))0x030DC498)(this);
    // }
    // void setHasAudio(bool arg1)
    // {
    //     ((void(*)(TexturePack*,bool))0x030DC4A0)(this, arg1);
    // }
    // void loadData()
    // {
    //     ((void(*)(TexturePack*))0x030DC4A8)(this);
    // }
    // void getResource(const mstd::wstring &arg1)
    // {
    //     ((void(*)(TexturePack*,const mstd::wstring&))0x030DC4AC)(this, arg1);
    // }
    // bool hasAudio()
    // {
    //     return ((bool(*)(TexturePack*))0x03155BD4)(this);
    // }
    // void setHasAudio(bool arg1)
    // {
    //     ((void(*)(TexturePack*,bool))0x03155BDC)(this, arg1);
    // }
    // void loadData()
    // {
    //     ((void(*)(TexturePack*))0x03155BE4)(this);
    // }
    // void getResource(const mstd::wstring &arg1)
    // {
    //     ((void(*)(TexturePack*,const mstd::wstring&))0x03155BE8)(this, arg1);
    // }
    void getPath(bool arg1, char const *arg2)
    {
        ((void(*)(TexturePack*,bool,char const*))0x03395E08)(this, arg1, arg2);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(TexturePack*,bool))0x033D9F30)(this, disposing);
    }
    // bool hasAudio()
    // {
    //     return ((bool(*)(TexturePack*))0x033D9F50)(this);
    // }
    // void setHasAudio(bool arg1)
    // {
    //     ((void(*)(TexturePack*,bool))0x033D9F58)(this, arg1);
    // }
    // void loadData()
    // {
    //     ((void(*)(TexturePack*))0x033D9F60)(this);
    // }
    // void getResource(const mstd::wstring &arg1)
    // {
    //     ((void(*)(TexturePack*,const mstd::wstring&))0x033D9F64)(this, arg1);
    // }
    void getDLCPack()
    {
        ((void(*)(TexturePack*))0x033D9FDC)(this);
    }
};
    
} // namespace mc
