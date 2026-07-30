#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCUnlockHome : public OpenDToggleModule
{

public:
    MCUnlockHome(OpenD *opend)
        : OpenDToggleModule(opend, ("UnlockHome"), OPEN_D_MESSAGE_MISC_UNLOCK_HOME, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            *(int *) 0x1004F71C = 0x0;
        }
    }
};