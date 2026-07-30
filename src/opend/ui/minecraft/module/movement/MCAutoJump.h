#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCAutoJump : public OpenDToggleModule
{

public:
    MCAutoJump(OpenD *parent)
        : OpenDToggleModule(parent, ("AutoJump"), OPEN_D_MESSAGE_MOVEMENT_AUTO_JUMP, OPEN_D_TEXTURE_NULL)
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

            me->jumpTime = 1;
        }
    }
};