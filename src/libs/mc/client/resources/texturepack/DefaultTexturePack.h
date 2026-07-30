#pragma once

#include <utils/InstanceAddress.h>

#include "AbstractTexturePack.h"

namespace mc
{

class DefaultTexturePack : public AbstractTexturePack
{
public:
    static DefaultTexturePack *GetInstance()
    {
        return *(DefaultTexturePack **) 0x109CE2C0_IA;
    }
    void loadIcon()
    {
        ((void(*)(DefaultTexturePack*))0x030A7A8C)(this);
    }
    void loadName()
    {
        ((void(*)(DefaultTexturePack*))0x030A7BF4)(this);
    }
    void loadDescription()
    {
        ((void(*)(DefaultTexturePack*))0x030A7C6C)(this);
    }
    void loadCustomModels()
    {
        ((void(*)(DefaultTexturePack*))0x030A7CD0)(this);
    }
    static DefaultTexturePack *__ct(DefaultTexturePack *ptr)
    {
        return ((DefaultTexturePack*(*)(DefaultTexturePack*))0x030A827C)(ptr);
    }
    bool hasFile(const mstd::wstring &arg1)
    {
        return ((bool(*)(DefaultTexturePack*,const mstd::wstring&))0x030A8410)(this, arg1);
    }
    bool isTerrainUpdateCompatible()
    {
        return ((bool(*)(DefaultTexturePack*))0x030A8418)(this);
    }
    void getName(const mstd::wstring &name)
    {
        ((void(*)(DefaultTexturePack*,const mstd::wstring&))0x030A8420)(this, name);
    }
    void getDesc1()
    {
        ((void(*)(DefaultTexturePack*))0x030A84D4)(this);
    }
    void getResourceImplementation(const mstd::wstring &arg1)
    {
        ((void(*)(DefaultTexturePack*,const mstd::wstring&))0x030A8588)(this, arg1);
    }
    void loadUI()
    {
        ((void(*)(DefaultTexturePack*))0x030A8764)(this);
    }
    void unloadUI()
    {
        ((void(*)(DefaultTexturePack*))0x030A87B0)(this);
    }
    void getDLCPack()
    {
        ((void(*)(DefaultTexturePack*))0x030DC954)(this);
    }
    bool hasData()
    {
        return ((bool(*)(DefaultTexturePack*))0x030DC95C)(this);
    }
    bool hasValidData()
    {
        return ((bool(*)(DefaultTexturePack*))0x030DC964)(this);
    }
    bool hasAudio()
    {
        return ((bool(*)(DefaultTexturePack*))0x030DC96C)(this);
    }
    bool isLoadingData()
    {
        return ((bool(*)(DefaultTexturePack*))0x030DC974)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(DefaultTexturePack*,bool))0x030DC97C)(this, disposing);
    }
};
MC_CHECK_SIZE(DefaultTexturePack, 0xF0);
    
} // namespace mc
