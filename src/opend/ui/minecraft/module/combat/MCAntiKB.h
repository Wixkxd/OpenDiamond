#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAntiKB : public OpenDToggleModule
{
    mc::Vec3 motion;

public:
    inline MCAntiKB(OpenD *opend)
        : OpenDToggleModule(opend, ("AntiKB"), OPEN_D_MESSAGE_COMBAT_ANTI_KB, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;

        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;

        if (IsEnable() && me->knockbackTime == 0xA)
            me->motion = motion;
        else if (IsActive())
            motion = me->motion;
        DisableActive();
    }
};
