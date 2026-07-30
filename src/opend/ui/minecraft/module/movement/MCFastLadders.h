#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCFastLadders : public OpenDToggleModule
{
    float speed = 1.0f;
    bool down = false;

public:
    MCFastLadders(OpenD *parent)
        : OpenDToggleModule(parent, ("FastLadders"), OPEN_D_MESSAGE_MOVEMENT_FAST_LADDERS, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat("speed", &speed, 0.0f, 10.0f);

        InsertConfig("speed", speed);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        speed = GetConfig("speed", 1.0f);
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
            static bool undo = false;

            if (me->onLadder() && me->collidedHorizontally)
            {
                me->motion.y = speed;
                undo = true;
            }
            else if (undo)
            {
                me->motion.y = 0.0;
                undo = false;
            }
        }
    }
};