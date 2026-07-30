#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCUnlockDLC : public OpenDToggleModule
{

public:
    MCUnlockDLC(OpenD *opend)
        : OpenDToggleModule(opend, ("UnlockDLC"), OPEN_D_MESSAGE_MISC_UNLOCK_DLC, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x02AE8AC4, 0x3BE00001);
        }
        else if (IsActive())
        {
            kernel_write_value(0x02AE8AC4, 0x3BE00000);
        }
        DisableActive();
    }
};