#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../OpenD.h"
#include "../../../interfaces/module/OpenDToggleModule.h"

class MCReach : public OpenDToggleModule
{
    float distance = 7.0f;

public:
    inline MCReach(OpenD *opend)
        : OpenDToggleModule(opend, ("Reach"), OPEN_D_MESSAGE_COMBAT_REACH, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_REACH_DISTANCE], &distance, 0.0f, 10.0f);

        InsertConfig("distance", distance);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        distance = GetConfig("distance", 7.0f);
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            *(float *) 0x108C9C20_IA = 500.0f;
            *(float *) 0x108F5620_IA = 4.5f + distance - 4.5f;
            *(float *) 0x108E0BDC_IA = 5.0f + distance - 4.5f;
        }
        else if (IsActive())
        {
            *(float *) 0x108C9C20_IA = 2.125f;
            *(float *) 0x108F5620_IA = 4.5f;
            *(float *) 0x108E0BDC_IA = 5.0f;
        }
        DisableActive();
    }
};
