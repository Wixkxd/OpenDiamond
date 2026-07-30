#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include <libs/mc/rendering/Font.hpp>
#include <utils/VPadInput.h>

#include "../../../interfaces/module/OpenDModule.h"

class OpenD;

class MCToMenu : public OpenDModule
{
public:
    inline MCToMenu(OpenD *opend)
        : OpenDModule(opend, ("ToMenu"), OPEN_D_MESSAGE_MISC_TO_MENU, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsActive())
        {
            nn::NQRNetworkManager_WiiU::getInstance()->LeaveRoom(false);
        }
        DisableActive();
    }
};
