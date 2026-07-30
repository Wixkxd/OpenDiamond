#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCHitBox : public OpenDToggleModule
{
public:
    inline MCHitBox(OpenD *opend)
        : OpenDToggleModule(opend, ("HitBox"), OPEN_D_MESSAGE_RENDER_HIT_BOX, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x030FA018, 0x42800088);
            kernel_write_value(0x030F9BA8, 0x3C8000FF);
            kernel_write_value(0x030F9BB0, 0x38840000);
        }
        else if (IsActive())
        {
            kernel_write_value(0x030FA018, 0x418200BC);
            kernel_write_value(0x030F9BA8, 0x3C800100);
            kernel_write_value(0x030F9BB0, 0x3884FFFF);
        }
        DisableActive();
    }
};