#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAimBot : public OpenDToggleModule
{
    bool playerOnly = true;
    float range = 4.5f;

public:
    inline MCAimBot(OpenD *opend)
        : OpenDToggleModule(opend, ("AimBot"), OPEN_D_MESSAGE_COMBAT_AIM_BOT, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_AIM_BOT_PLAYER_ONLY], &playerOnly);
        GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_AIM_BOT_RANGE], &range, 0.0f, 25.0f);

        InsertConfig("player_only", playerOnly);
        InsertConfig("range", range);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        playerOnly = GetConfig("player_only", true);
        range = GetConfig("range", 4.5f);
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
            
            mc::Level *level = me->level;

            mc_boost::shared_ptr<mc::Entity> target = playerOnly ? me->getClosestEntity(level->players, range).get() : me->getClosestEntity(level->entities, range).get();

            if (!target)
                return;

            auto pos = target->position;

            pos.y += target->invoke_getEyeHeight();

            me->lookAt(pos);
        }
    }
};
