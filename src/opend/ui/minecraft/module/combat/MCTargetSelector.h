#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCTargetSelector : public OpenDToggleModule
{
public:
    inline MCTargetSelector(OpenD *opend)
        : OpenDToggleModule(opend, ("TargetSelector"), OPEN_D_MESSAGE_COMBAT_TARGET_SELECTOR, OPEN_D_TEXTURE_NULL)
    {

    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
    }

    inline void Main() override
    {
        
    }
};
