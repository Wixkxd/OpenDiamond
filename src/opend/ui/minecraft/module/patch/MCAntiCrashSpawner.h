#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAntiCrashSpawner : public OpenDToggleModule
{
public:
    inline MCAntiCrashSpawner(OpenD *opend)
        : OpenDToggleModule(opend, ("AntiCrashSpawner"), OPEN_D_MESSAGE_PATCH_ANTI_CRASH_SPAWNER, OPEN_D_TEXTURE_NULL)
    {
        
    }

    inline void Main() override
    {
        if (!IsActive())
            return;
        if (IsEnable())
        {
            kernel_write_value(0x0206A37C, 0x49F82B84);
            kernel_write_value(0x03FECF00, 0x80C10018);
            kernel_write_value(0x03FECF04, 0x28060000);
            kernel_write_value(0x03FECF08, 0x40A20054);
            kernel_write_value(0x03FECF0C, 0xBA2100D4);
            kernel_write_value(0x03FECF10, 0xC3C10168);
            kernel_write_value(0x03FECF14, 0xC3810148);
            kernel_write_value(0x03FECF18, 0xCBC10160);
            kernel_write_value(0x03FECF1C, 0xC3610138);
            kernel_write_value(0x03FECF20, 0xCB810140);
            kernel_write_value(0x03FECF24, 0xCB610130);
            kernel_write_value(0x03FECF28, 0xC3410128);
            kernel_write_value(0x03FECF2C, 0xC3A10158);
            kernel_write_value(0x03FECF30, 0xCB410120);
            kernel_write_value(0x03FECF34, 0xCBA10150);
            kernel_write_value(0x03FECF38, 0xC3210118);
            kernel_write_value(0x03FECF3C, 0xC3E10178);
            kernel_write_value(0x03FECF40, 0xCB210110);
            kernel_write_value(0x03FECF44, 0xCBE10170);
            kernel_write_value(0x03FECF48, 0x4C00012C);
            kernel_write_value(0x03FECF4C, 0x80010184);
            kernel_write_value(0x03FECF50, 0x7C0803A6);
            kernel_write_value(0x03FECF54, 0x38210180);
            kernel_write_value(0x03FECF58, 0x4E800020);
            kernel_write_value(0x03FECF5C, 0x4A07D424);
        }
        else
        {
            kernel_write_value(0x0206A37C, 0x80C10018);
        }
        DisableActive();
    }
};