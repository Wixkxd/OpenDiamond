#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCFastAction : public OpenDToggleModule
{
public:
    inline MCFastAction(OpenD *opend)
        : OpenDToggleModule(opend, ("FastAction"), OPEN_D_MESSAGE_COMBAT_FAST_ACTION, OPEN_D_TEXTURE_NULL)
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

            if (mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_ACTION))
            {
                me->repeatedHits = 4;
            }
        }
    }
};
