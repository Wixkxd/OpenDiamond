#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCChestSteal : public OpenDToggleModule
{
public:
    inline MCChestSteal(OpenD *opend)
        : OpenDToggleModule(opend, ("ChestSteal"), OPEN_D_MESSAGE_ITEM_CHEST_STEAL, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x02DEC064, 0x60000000); // InMiniGame
            kernel_write_value(0x02DEC080, 0x60000000); // IsTakeEverythingEnabled
        }
        else if (IsActive())
        {
            kernel_write_value(0x02DEC064, 0x4E800421);
            kernel_write_value(0x02DEC080, 0x4E800421);
        }
        DisableActive();
    }
};
