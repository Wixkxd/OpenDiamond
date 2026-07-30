#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCBowAimBot : public OpenDToggleModule
{
    bool playerOnly = true;
    bool alwaysMaxChargeAngle = true;
    float angle = 10.0f;

    bool used = false;
    mc_boost::shared_ptr<mc::Entity> target;

public:
    inline MCBowAimBot(OpenD *opend)
        : OpenDToggleModule(opend, ("BowAimBot"), OPEN_D_MESSAGE_COMBAT_BOW_AIM_BOT, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_BOW_AIM_BOT_PLAYER_ONLY], &playerOnly);
        GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_BOW_AIM_BOT_ALWAYS_MAX_CHARGE_ANGLE], &alwaysMaxChargeAngle);
        GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_BOW_AIM_BOT_DETECTION_ANGLE], &angle, 0.0f, 180.0f);

        InsertConfig("player_only", playerOnly);
        InsertConfig("always_max_charge_angle", alwaysMaxChargeAngle);
        InsertConfig("detection_angle", angle);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        playerOnly = GetConfig("player_only", true);
        alwaysMaxChargeAngle = GetConfig("always_max_charge_angle", true);
        angle = GetConfig("detection_angle", 10.0f);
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
            
            if (!used)
            {
                if (me->isUsingItem())
                {
                    target = playerOnly ? me->getClosestEntity(level->players, 400.0f, angle * (3.14159265358979323846f / 180.0f), 0.0f, true).get() : me->getClosestEntity(level->entities, 400.0f, angle * (3.14159265358979323846f / 180.0f), 0.0f, true).get();
                    used = true;
                }
            }
            else if (!me->isUsingItem())
            {
                if (target)
                {
                    auto pos = target->position;

                    pos.y += target->invoke_getEyeHeight();
                    me->lookAt(pos, 1.0f, 0.0f);
                }
                used = false;
                target = nullptr;
            }


            if (!target)
                return;

            auto pos = target->position;

            pos.y += target->height / 2;

            double v_0;
            if (!alwaysMaxChargeAngle)
            {
                v_0 = (72000.0 - me->duration) / 20.0;
                v_0 = (v_0 * v_0 + v_0 * 2.0) / 3.0;
                if (v_0 < 0.0)
                {
                    v_0 = 0.0;
                }
                else if (v_0 > 1.0)
                {
                    v_0 = 1.0;
                }
            }
            else
                v_0 = 1.0;

            me->lookAt(pos, 1.0f, 0.0f, 0.006, v_0);
        }
    }
};
