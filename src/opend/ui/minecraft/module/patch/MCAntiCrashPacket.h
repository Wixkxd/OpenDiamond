#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAntiCrashPacket : public OpenDToggleModule
{
public:
    inline MCAntiCrashPacket(OpenD *opend)
        : OpenDToggleModule(opend, ("AntiCrashPacket"), OPEN_D_MESSAGE_PATCH_ANTI_CRASH_PACKET, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (!IsActive())
            return;
        if (IsEnable())
            kernel_write_value(0x0306F368, 0x60000000);
        else
            kernel_write_value(0x0306F368, 0x4E800421);
        DisableActive();
    }
};
