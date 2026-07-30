#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCSkinSizeChange : public OpenDToggleModule
{
    float size = 0.5f;

public:
    inline MCSkinSizeChange(OpenD *opend)
        : OpenDToggleModule(opend, ("SkinSizeChange"), OPEN_D_MESSAGE_RENDER_SKIN_SIZE_CHANGE, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat("size", &size, 0.0f, 10.0f);

        InsertConfig("size", size);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        size = GetConfig("size", 0.5f);
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            *(float *)0x1091B90C = size;
        }
        else
        {
            *(float *)0x1091B90C = 0.9375;
        }
    }
};