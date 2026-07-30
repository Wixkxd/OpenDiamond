#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCFoFBypass : public OpenDToggleModule
{

public:
    MCFoFBypass(OpenD *opend)
        : OpenDToggleModule(opend, ("FoFBypass"), OPEN_D_MESSAGE_MISC_FOF_BYPASS, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x02D5731C, 0x38600001);
            kernel_write_value(0x02D57320, 0x4E800020);
        }
        else if (IsActive())
        {
            kernel_write_value(0x02D5731C, 0x7C0802A6);
            kernel_write_value(0x02D57320, 0x9421FFF0);
        }
        DisableActive();
    }
};
