#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include <libs/mc/rendering/Font.hpp>
#include <utils/VPadInput.h>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCDropStack : public OpenDToggleModule
{
public:
    inline MCDropStack(OpenD *opend)
        : OpenDToggleModule(opend, ("DropStack"), OPEN_D_MESSAGE_ITEM_DROP_STACK, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x031F5A28, 0x38800003);
        }
        else if (IsActive())
        {
            kernel_write_value(0x031F5A28, 0x38800004);
        }
        DisableActive();
    }
};
