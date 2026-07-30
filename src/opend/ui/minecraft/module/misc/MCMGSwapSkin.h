#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCMGSwapSkin : public OpenDToggleModule
{

public:
    MCMGSwapSkin(OpenD *opend)
        : OpenDToggleModule(opend, ("MGSwapSkin"), OPEN_D_MESSAGE_MISC_MINIGAME_SWAP_SKIN, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x02E63C58, 0x38600001);
        }
        else if (IsActive())
        {
            kernel_write_value(0x02E63C58, 0x4E800421);
        }
        DisableActive();
    }
};