#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAutoDisconnect : public OpenDToggleModule
{
    float hp_threshold = 5.0f;

public:
    inline MCAutoDisconnect(OpenD *opend)
        : OpenDToggleModule(opend, ("AutoDisconnect"), OPEN_D_MESSAGE_COMBAT_AUTO_DISCONNECT, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_AUTO_DISCONNECT_HP_THRESHOLD], &hp_threshold, 0.0f, 20.0f);

        InsertConfig("hp_threshold", hp_threshold);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        hp_threshold = GetConfig("hp_threshold", 5.0f);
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

            if (me->getHealth() < hp_threshold)
                *(int *) (*(int *) 0x10AD1C58_IA + 0x1C8) = 0xFFFFFFFF;
        }
    }
};
