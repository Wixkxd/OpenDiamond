#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCJetpack : public OpenDToggleModule
{
    float ascentSpeed = 5.0f;
public:
    MCJetpack(OpenD *parent)
        : OpenDToggleModule(parent, ("Jetpack"), OPEN_D_MESSAGE_MOVEMENT_JETPACK, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat("AscentSpeed", &ascentSpeed, 0.0f, 10.0f);

        InsertConfig("AscentSpeed", ascentSpeed);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        ascentSpeed = GetConfig("AscentSpeed", 5.0f);
    }

    inline void Main() override
    {
        if(!IsEnable()) return;

        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();

        if (!minecraft)
            return;

        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;

        if (!me)
            return;

        if(mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_JUMP))
        {
            me->motion.y += ascentSpeed / 100.0;
        }
    }
};