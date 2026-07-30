#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNoParticles : public OpenDToggleModule
{
public:
    inline MCNoParticles(OpenD *opend)
        : OpenDToggleModule(opend, ("NoParticles"), OPEN_D_MESSAGE_RENDER_NO_PARTICLES, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x0325F588, 0x4E800020);
            kernel_write_value(0x0325F6A8, 0x4E800020);
            kernel_write_value(0x0325F834, 0x4E800020);
            kernel_write_value(0x032611C8, 0x4E800020);
            kernel_write_value(0x03261714, 0x4E800020);
            kernel_write_value(0x03261C14, 0x4E800020);
        }
        else if (IsActive())
        {
            kernel_write_value(0x0325F588, 0x7C0802A6);
            kernel_write_value(0x0325F6A8, 0x7C0802A6);
            kernel_write_value(0x0325F834, 0x9421FFE0);
            kernel_write_value(0x032611C8, 0x9421FEC0);
            kernel_write_value(0x03261714, 0x9421FF58);
            kernel_write_value(0x03261C14, 0x9421FFE0);
        }
        DisableActive();
    }
};