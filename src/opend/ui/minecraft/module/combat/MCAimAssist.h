#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <utils/kernel.hpp>

#include "../../../OpenD.h"
#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAimAssist : public OpenDToggleModule
{
    bool playerOnly = true;
    bool prioritizeAngle = false;

    float range = 5.0f;
    float angle = 40.0f;
    float speed = 0.15f;
    float heightOffset = -0.5f;

public:
    inline MCAimAssist(OpenD *opend)
        : OpenDToggleModule(opend, ("AimAssist"), OPEN_D_MESSAGE_COMBAT_AIM_ASSIST, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_AIM_ASSIST_PLAYER_ONLY], &playerOnly);
        GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_AIM_ASSIST_PRIORITIZE_ANGLE], &prioritizeAngle);
        GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_AIM_ASSIST_DETECTION_RANGE], &range, 0.0f, 100.0f);
        GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_AIM_ASSIST_DETECTION_ANGLE], &angle, 0.0f, 180.0f);
        GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_AIM_ASSIST_SPEED], &speed, 0.0f, 1.0f);
        GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_AIM_ASSIST_HEIGHT_OFFSET], &heightOffset, -2.0f, 2.0f);

        InsertConfig("player_only", playerOnly);
        InsertConfig("prioritize_angle", prioritizeAngle);
        InsertConfig("detection_range", range);
        InsertConfig("detection_angle", angle);
        InsertConfig("speed", speed);
        InsertConfig("height_offset", heightOffset);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        playerOnly = GetConfig("player_only", true);
        prioritizeAngle = GetConfig("prioritize_angle", false);
        range = GetConfig("detection_range", 5.0f);
        angle = GetConfig("detection_angle", 40.0f);
        speed = GetConfig("speed", 0.15f);
        heightOffset = GetConfig("height_offset", -0.5f);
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
            
            mc_boost::shared_ptr<mc::Entity> target = playerOnly ? me->getClosestEntity(level->players, range, angle * (3.14159265358979323846f / 180.0f), heightOffset, prioritizeAngle).get() : me->getClosestEntity(level->entities, range, angle * (3.14159265358979323846f / 180.0f), heightOffset, prioritizeAngle).get();

            if (!target)
                return;

            auto pos = target->position;

            pos.y += target->invoke_getEyeHeight();

            me->lookAt(pos, speed, heightOffset);
        }
    }
};
