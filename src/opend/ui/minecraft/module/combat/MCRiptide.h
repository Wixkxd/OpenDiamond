#pragma once

#include <libs/mc/mc.h>
#include <OpenDiamondConfig.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCRiptide : public OpenDToggleModule
{
public:
    inline MCRiptide(OpenD *opend)
        : OpenDToggleModule(opend, ("Riptide"), OPEN_D_MESSAGE_COMBAT_RIPTIDE, OPEN_D_TEXTURE_NULL)
    {

    }

    inline void Main() override
    {
        if(IsEnable()) kernel_write_value(0x031F5484, 0x38630A08);
        else if(IsActive()) kernel_write_value(0x031F5484, 0x88630A08);
        DisableActive();
    }
};  
