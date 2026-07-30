#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNoWeb : public OpenDToggleModule
{
public:
    inline MCNoWeb(OpenD *opend)
        : OpenDToggleModule(opend, ("NoWeb"), OPEN_D_MESSAGE_MOVEMENT_NO_WEB, OPEN_D_TEXTURE_NULL)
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

        if (IsEnable())
        {
            me->VelocityChanged = false;
        }
        else if (IsActive() && me->isInWeb)
        {
            me->VelocityChanged = true;
        }
        DisableActive();
    }
};