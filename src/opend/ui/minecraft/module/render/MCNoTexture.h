#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNoTexture : public OpenDToggleModule
{
public:
    inline MCNoTexture(OpenD *opend)
        : OpenDToggleModule(opend, ("NoTexture"), OPEN_D_MESSAGE_RENDER_NO_TEXTURE, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
            kernel_write_value(0x0339825C, 0x4E800020);
        else if (IsActive())
            kernel_write_value(0x0339825C, 0x7C0802A6);
        DisableActive();
    }
};