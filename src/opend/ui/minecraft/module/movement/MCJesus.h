#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCJesus : public OpenDToggleModule
{

public:
    MCJesus(OpenD *parent)
        : OpenDToggleModule(parent, ("Jesus"), OPEN_D_MESSAGE_MOVEMENT_JESUS, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x025A963C, 0x4BB3ECC4);
            kernel_write_value(0x0217CB20, 0x4BF6B7E0);
        }
        else if (IsActive())
        {
            kernel_write_value(0x025A963C, 0x3C601006);
            kernel_write_value(0x0217CB20, 0x38600000);
        }
        DisableActive();
    }
};