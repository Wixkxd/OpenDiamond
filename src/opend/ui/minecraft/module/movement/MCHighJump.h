#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCHighJump : public OpenDToggleModule
{
    float val = 1.0f;

public:
    MCHighJump(OpenD *parent)
        : OpenDToggleModule(parent, ("HighJump"), OPEN_D_MESSAGE_MOVEMENT_HIGH_JUMP, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat("value", &val, 0.0f, 10.0f);

        InsertConfig("value", val);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        val = GetConfig("value", 1.0f);
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            *(float *) 0x1066AAD4_IA = val;
        }
        else if (IsActive())
        {
            *(float *) 0x1066AAD4_IA = 0.42f;
        }
    }
};