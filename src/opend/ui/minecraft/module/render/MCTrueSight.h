#pragma once

#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCTrueSight : public OpenDToggleModule
{
public:
    MCTrueSight(OpenD *opend)
        : OpenDToggleModule(opend, ("TrueSight"), OPEN_D_MESSAGE_RENDER_TRUE_SIGHT, OPEN_D_TEXTURE_NULL)
    {
    }

    void Main() override
    {
        if (!IsActive())
            return;
        
        if (IsEnable())
        {
            kernel_write_value(0x02340754, 0x42800084); // Entity::isInvisibleTo
            kernel_write_value(0x02726E14, 0x4280017C); // Player::isInvisibleTo
            kernel_write_value(0x0271B700, 0x3BE00000); // Player::hasInvisiblePrivilege
        }
        else
        {
            kernel_write_value(0x02340754, 0x7C0802A6); // Entity::isInvisibleTo
            kernel_write_value(0x02726E14, 0x9421ffe0); // Player::isInvisibleTo
            kernel_write_value(0x0271B700, 0x3BE00001); // Player::hasInvisiblePrivilege
        }

        DisableActive();
    }
};
