#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCYaw : public OpenDToggleModule
{

public:
    MCYaw(OpenD *parent)
        : OpenDToggleModule(parent, ("Yaw"), OPEN_D_MESSAGE_MOVEMENT_YAW, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
    }
};