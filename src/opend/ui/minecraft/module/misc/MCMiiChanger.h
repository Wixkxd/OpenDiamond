#pragma once

#include <string>

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>
#include <utils/strUtils.h>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCRoleManager.h"

class OpenD;

class MCMiiChanger : public OpenDToggleModule
{
    char mii[64]{};
    char originMii[64]{};

    inline void setMii(const char *src)
    {
        if (!src)
            return;

        mc::CProfile *profileInstance = mc::CProfile::getInstance_OB();
        if (!profileInstance)
            return;

        mc::CProfile::PROFILE_DETAILS *profileDetails = profileInstance->getProfileDetails();
        if (!profileDetails)
            return;

        std::wstring wstr = UTF8ToUCS2(src);

        profileDetails->setMiiName_OB(wstr.c_str());
    }

public:
    MCMiiChanger(OpenD *opend)
        : OpenDToggleModule(opend, ("MiiChanger"), OPEN_D_MESSAGE_MISC_MII_CHANGER, OPEN_D_TEXTURE_NULL)
    {
        mc::CProfile *profileInstance = mc::CProfile::getInstance_OB();
        mc::CProfile::PROFILE_DETAILS *profileDetails = profileInstance ? profileInstance->getProfileDetails() : nullptr;
        auto currentMiiName = profileDetails ? UCS2ToUTF8(profileDetails->getMiiName()) : std::string();
        strncpy(originMii, currentMiiName.c_str(), 63);
        originMii[63] = '\0';
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        if(GHUI::InputText("Mii", mii, 64))
        {
            if(IsEnable())
            {   
#if OPEND_EDITION <= OPEND_EDITION_PRO
                    setMii(mii);
#endif
            }
            InsertConfig("mii", std::string(mii));
        }
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        strcpy(mii, GetConfig("mii", std::string(originMii)).c_str());
    }

    inline void Main() override
    {
        if (!IsActive()) return;
#if OPEND_EDITION <= OPEND_EDITION_PRO
        setMii(IsEnable() ? mii : originMii);
#endif

        DisableActive();
    }
};
