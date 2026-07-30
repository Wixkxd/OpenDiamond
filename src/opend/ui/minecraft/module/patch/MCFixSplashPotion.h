#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCFixSplashPotion : public OpenDToggleModule
{
public:
    inline MCFixSplashPotion(OpenD *opend)
        : OpenDToggleModule(opend, ("FixSplashPotion"), OPEN_D_MESSAGE_PATCH_FIX_SPLASH_POTION, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (!IsActive())
            return;
        if (IsEnable())
            kernel_write_value(0x0291293C, 0x38800000);
        else
            kernel_write_value(0x0291293C, 0x38800001);
        DisableActive();
    }
};