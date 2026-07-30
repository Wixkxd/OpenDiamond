#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCBhop : public OpenDToggleModule
{
    float inertia = 0.0f;
    float speed = 2.5f;

public:
    inline MCBhop(OpenD *opend)
        : OpenDToggleModule(opend, ("Bhop"), OPEN_D_MESSAGE_MOVEMENT_BHOP, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat("inertia", &inertia, 0.0f, 1.0f);
        GHUI::SliderFloat("speed", &speed, 0.0f, 10.0f);

        InsertConfig("inertia", inertia);
        InsertConfig("speed", speed);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        inertia = GetConfig("inertia", 0.0f);
        speed = GetConfig("speed", 2.5f);
    }

    inline void Main() override
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();

        if (!minecraft)
            return;

        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;

        if (!me)
            return;

        if (IsEnable() && !me->inWater && !me->onGround)
        {
            float s = speed / 10.0f * 4.0f;

            me->motion.x /= 1.0f - inertia + 1.0f;
            me->motion.z /= 1.0f - inertia + 1.0f;
            me->field_0x3F0 = 0.5f + s;
        }
        else if (IsActive())
        {
            me->field_0x3F0 = 0.5f;
        }
        DisableActive();
    }
};
