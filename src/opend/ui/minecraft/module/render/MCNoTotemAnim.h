#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNoTotemAnim : public OpenDToggleModule
{
public:
    inline MCNoTotemAnim(OpenD *opend)
        : OpenDToggleModule(opend, ("NoTotemAnim"), OPEN_D_MESSAGE_RENDER_NO_TOTEM_ANIM, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x03110E60, 0x4E800020);
        }
        else if (IsActive())
        {
            kernel_write_value(0x03110E60, 0x9421FF60);
        }
        DisableActive();
    }
};