#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "MCAutoArmorCore.h"

#include "../../../OpenD.h"
#include "../../../interfaces/module/OpenDToggleModule.h"

class MCAutoArmor : public OpenDToggleModule
{
public:
    MCAutoArmor(OpenD *opend)
        : OpenDToggleModule(opend, ("AutoArmor"), OPEN_D_MESSAGE_COMBAT_AUTO_ARMOR, OPEN_D_TEXTURE_NULL)
    {
        if(!MCAutoArmorCore::Instance) MCAutoArmorCore::Instance = new MCAutoArmorCore::AutoArmor_OB;
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            MCAutoArmorCore::Instance->enableAutoArmor();
        }
        else if (IsActive())
        {
            MCAutoArmorCore::Instance->disableAutoArmor();
        }
        DisableActive();
    }
};