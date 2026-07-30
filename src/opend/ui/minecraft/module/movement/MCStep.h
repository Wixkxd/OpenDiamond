#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCStep : public OpenDToggleModule
{
    float maxHeight = 10.0f;
    
public:
    inline MCStep(OpenD *opend)
        : OpenDToggleModule(opend, ("Step"), OPEN_D_MESSAGE_MOVEMENT_STEP, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat("max height", &maxHeight, 0.0f, 100.0f);

        InsertConfig("max_height", maxHeight);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        maxHeight = GetConfig("max_height", 10.0f);
    }

    inline void Main() override
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;

        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;

        if (IsEnable())
        {
            me->stepHeight = maxHeight;
        }
        else if (IsActive())
        {
            me->stepHeight = 0.6f;
        }
        DisableActive();
    }
};
