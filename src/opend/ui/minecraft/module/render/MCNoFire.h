#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNoFire : public OpenDToggleModule
{
    float low = 1.0f;

public:
    inline MCNoFire(OpenD *opend)
        : OpenDToggleModule(opend, ("NoFire"), OPEN_D_MESSAGE_RENDER_NO_FIRE, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat("low", &low, 0.0f, 1.0f);

        InsertConfig("low", low);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        low = GetConfig("low", low);
    }

    inline void Main() override
    {
        if (IsEnable())
            *(float *) 0x108E271C_IA = -0.3f - low * 0.525f;
        else if (IsActive())
            *(float *) 0x108E271C_IA = -0.3f;
        DisableActive();
    }
};
