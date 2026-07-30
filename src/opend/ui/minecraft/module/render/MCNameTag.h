#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNameTag : public OpenDToggleModule
{
public:
    inline MCNameTag(OpenD *opend)
        : OpenDToggleModule(opend, ("NameTag"), OPEN_D_MESSAGE_RENDER_NAME_TAG, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
            kernel_write_value(0x031B2B4C, 0x38600001);
        else if (IsActive())
            kernel_write_value(0x031B2B4C, 0x38600000);
        DisableActive();
    }
};