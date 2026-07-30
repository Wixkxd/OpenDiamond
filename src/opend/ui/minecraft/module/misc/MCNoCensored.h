#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNoCensored : public OpenDToggleModule
{

public:
    MCNoCensored(OpenD *opend)
        : OpenDToggleModule(opend, ("NoCensored"), OPEN_D_MESSAGE_MISC_NO_CENSORED, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x02F5B52C, 0x38600000);
            kernel_write_value(0x02F5B530, 0x4E800020);
        }
        else if (IsActive())
        {
            kernel_write_value(0x02F5B52C, 0x7C0802A6);
            kernel_write_value(0x02F5B530, 0x9421FFF0);
        }
        DisableActive();
    }
};