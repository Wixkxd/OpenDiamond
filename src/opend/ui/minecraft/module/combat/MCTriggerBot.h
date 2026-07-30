#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCTriggerBot : public OpenDToggleModule
{
    int intervalVal{10};
    int interval{0};
public:
    inline MCTriggerBot(OpenD *opend)
        : OpenDToggleModule(opend, ("TriggerBot"), OPEN_D_MESSAGE_COMBAT_TRIGGER_BOT, OPEN_D_TEXTURE_NULL)
    {

    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderInt("interval", &intervalVal, 0, 100);
        InsertConfig("interval", intervalVal);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        intervalVal = GetConfig("interval", 10);
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
            if (!minecraft)
                return;

            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
            if (!me)
                return;

            if (minecraft->targetEntity)
            {
                if(!interval) me->repeatedHits = 4;
                interval++;
                if(interval > intervalVal) interval = 0;
            }
            else interval = 0;
        }
    }
};
