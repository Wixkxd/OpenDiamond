#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCAirJump : public OpenDToggleModule
{

public:
    MCAirJump(OpenD *parent)
        : OpenDToggleModule(parent, ("AirJump"), OPEN_D_MESSAGE_MOVEMENT_AIR_JUMP, OPEN_D_TEXTURE_NULL)
    {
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

            me->onGround = true;
        }
    }
};