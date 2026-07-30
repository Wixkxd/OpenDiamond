#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCFastFall : public OpenDToggleModule
{

public:
    MCFastFall(OpenD *parent)
        : OpenDToggleModule(parent, ("FastFall"), OPEN_D_MESSAGE_MOVEMENT_FAST_FALL, OPEN_D_TEXTURE_NULL)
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

            me->motion.y -= 10.0f;
        }
    }
};