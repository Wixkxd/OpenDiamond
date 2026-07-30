#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNoMCFont : public OpenDToggleModule
{
public:
    inline MCNoMCFont(OpenD *opend)
        : OpenDToggleModule(opend, ("NoMCFont"), OPEN_D_MESSAGE_RENDER_NO_MC_FONT, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
            kernel_write_value(0x02BB0A60, 0x38600000);
        else if (IsActive())
            kernel_write_value(0x02BB0A60, 0x57E3063E);
        DisableActive();
    }
};