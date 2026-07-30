#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNoClip : public OpenDToggleModule
{
public:
    inline MCNoClip(OpenD *opend)
        : OpenDToggleModule(opend, ("NoClip"), OPEN_D_MESSAGE_MOVEMENT_NO_CLIP, OPEN_D_TEXTURE_NULL)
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
            me->noClip = true;
        }
        else if (IsActive())
            me->noClip = false;
        DisableActive();
    }
};
