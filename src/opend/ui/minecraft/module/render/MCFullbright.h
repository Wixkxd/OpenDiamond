#pragma once

#include <utils/kernel.hpp>
#include <libs/barista/instruction.h>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCFullbright : public OpenDToggleModule
{
public:
    MCFullbright(OpenD *opend)
        : OpenDToggleModule(opend, ("Fullbright"), OPEN_D_MESSAGE_RENDER_FULLBRIGHT, OPEN_D_TEXTURE_NULL)
    {
    }

    void Main() override
    {
        using namespace barista;

        if (IsActive())
        {
            if (IsEnable())
                kernel_write_value(0x031038A8, BLR().encode());
            else
                kernel_write_value(0x031038A8, STWU(r1, {-32, r1}).encode());
        }
        DisableActive();
    }
};
