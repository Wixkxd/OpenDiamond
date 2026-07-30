#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCMicMute : public OpenDToggleModule
{

public:
    MCMicMute(OpenD *opend)
        : OpenDToggleModule(opend, ("MicMute"), OPEN_D_MESSAGE_MISC_MIC_MUTE, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
#if OPEND_EDITION != OPEND_EDITION_FREE
        if (IsEnable())
        {
            kernel_write_value(0x035F3464, 0x4E800020);
        }
        else if (IsActive())
        {
            kernel_write_value(0x035F3464, 0x7C0802A6);
        }
#endif
        DisableActive();
    }
};