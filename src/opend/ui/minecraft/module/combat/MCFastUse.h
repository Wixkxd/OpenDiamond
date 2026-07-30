#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCFastUse : public OpenDToggleModule
{
public:
    inline MCFastUse(OpenD *opend)
        : OpenDToggleModule(opend, ("FastUse"), OPEN_D_MESSAGE_COMBAT_FAST_USE, OPEN_D_TEXTURE_NULL)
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

            me->field_0x990 = 0;
        }
    }
};
