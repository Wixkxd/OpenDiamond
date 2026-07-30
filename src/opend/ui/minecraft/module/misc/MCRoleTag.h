#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCRoleManager.h"

class OpenD;

class MCRoleTag : public OpenDToggleModule {
public:
    explicit MCRoleTag(OpenD* opend)
        : OpenDToggleModule(opend, ("RoleTag"), OPEN_D_MESSAGE_MISC_ROLE_TAG, OPEN_D_TEXTURE_NULL) 
    {
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
    }

    inline void Main() override 
    {
        // MCRoleManager is disabled.
    }
};
