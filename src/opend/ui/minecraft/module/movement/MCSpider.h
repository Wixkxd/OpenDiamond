#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCSpider : public OpenDToggleModule
{
    float speed = 1.0f;
    bool stopFlag = false;

public:
    MCSpider(OpenD *parent)
        : OpenDToggleModule(parent, ("Spider"), OPEN_D_MESSAGE_MOVEMENT_SPIDER, OPEN_D_TEXTURE_NULL)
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
        
        speed = GetConfig("speed", 2.0f);
    }

    inline void Main() override
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();

        if (!minecraft)
            return;
        
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;

        if (!me)
            return;

        if (IsEnable()) {
            double motionY = speed / 10.0;

            if (!me->collidedHorizontally) {
                if (stopFlag) {
                    me->motion.y = 0.2;
                }
                stopFlag = false;
            }
            else {
                me->motion.y = motionY;

                stopFlag = true;
            }
        }
    }
};