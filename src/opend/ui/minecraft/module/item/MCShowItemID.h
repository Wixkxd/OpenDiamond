#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCShowItemID : public OpenDToggleModule
{
public:
    inline MCShowItemID(OpenD *opend)
        : OpenDToggleModule(opend, ("ShowItemID"), OPEN_D_MESSAGE_ITEM_SHOW_ITEM_ID, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x02492C34, 0x38600001);
        }
        else
            kernel_write_value(0x02492C34, 0x4E800421);
    }
};
