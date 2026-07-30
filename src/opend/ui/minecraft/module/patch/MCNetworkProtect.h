#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNetworkProtect : public OpenDToggleModule
{
public:
    inline MCNetworkProtect(OpenD *opend)
        : OpenDToggleModule(opend, ("NetworkProtect"), OPEN_D_MESSAGE_PATCH_NETWORK_PROTECT, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (!IsActive())
            return;
        if (IsEnable())
        {
            kernel_write_value(0x02703DAC, 0x60000000);
            kernel_write_value(0x02703D84, 0x60000000);
            kernel_write_value(0x02703DB4, 0x48000090);
        }
        else
        {
            kernel_write_value(0x02703DAC, 0x4E800421);
            kernel_write_value(0x02703D84, 0x4E800421);
            kernel_write_value(0x02703DB4, 0x40820090);
        }
        DisableActive();
    }
};