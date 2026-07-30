#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCInventoryWalk : public OpenDToggleModule
{

public:
    MCInventoryWalk(OpenD *parent)
        : OpenDToggleModule(parent, ("InventoryWalk"), OPEN_D_MESSAGE_MOVEMENT_INVENTORY_WALK, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if(IsEnable())
        {
            *(int*)0x10A09374_IA = 0x01010101;
        }
    }
};