#pragma once

#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAntiCrashFish : public OpenDToggleModule
{
public:
    inline MCAntiCrashFish(OpenD *opend)
        : OpenDToggleModule(opend, ("AntiCrashFish"), OPEN_D_MESSAGE_PATCH_ANTI_CRASH_FISH, OPEN_D_TEXTURE_NULL)
    {
        
    }

    inline void Main() override
    {
        if (!IsActive())
            return;
        
        if (IsEnable())
        {
            kernel_write_value(0x02376920, 0x28000003); // cmplwi r0,3
            kernel_write_value(0x02376924, 0x40810008); // ble 0xc
            kernel_write_value(0x02376928, 0x38000000); // li r0, 0
        }
        else
        {
            kernel_write_value(0x02376920, 0x38600000); // li r3, 0
            kernel_write_value(0x02376924, 0x28000004); // cmplwi r0, 4
            kernel_write_value(0x02376928, 0x4C800020); // bgelr
        }

        DisableActive();
    }
};