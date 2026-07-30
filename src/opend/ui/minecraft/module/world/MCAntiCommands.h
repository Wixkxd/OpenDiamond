#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/category/OpenDCategory.h"
#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCAntiCommands : public OpenDToggleModule, public MCHookEvent
{
    bool isInit = false;
    unsigned int originXuid[4] = {0, 0, 0, 0};
    unsigned int randomXuid[4] = {0, 0, 0, 0};
public:
    inline MCAntiCommands(OpenD *opend)
        : OpenDToggleModule(opend, ("AntiCommands"), OPEN_D_MESSAGE_WORLD_ANTI_COMMANDS, OPEN_D_TEXTURE_NULL)
    {
        
    }

    inline void Main() override
    {
#ifdef ANTI_COMMAND_ENABLED
#ifndef USER_NIGAMIX
        if (IsEnable())
        {
            mc::UIScene *uiScene = *(mc::UIScene **) 0x10A09490;
            if (!uiScene)
                return;
            mc::CProfile *profile_instance = mc::CProfile::getInstance_OB();
            if (!profile_instance)
                return;
            mc::CProfile::PROFILE_DETAILS *profile_details = profile_instance->getProfileDetails();
            if (!profile_details)
                return;
            if (!isInit)
            {
                for (int i = 0; i < 4; i++)
                {
                    originXuid[i] = profile_details->getXuid()[i];
                    randomXuid[i] = ((int (*)()) 0x03831594)() + (((int (*)()) 0x03831594)() << 0x10) + profile_details->getXuid()[i];
                    ;
                }
                isInit = true;
            }
            if (uiScene->field_0x40 != (uint32_t) 0x01000001)
                profile_details->setXuid(randomXuid);
            else
                profile_details->setXuid(originXuid);

            nn::NQRNetworkManager_WiiU *nqrNetworkManager = nn::NQRNetworkManager_WiiU::getInstance_OB();
            if (!nqrNetworkManager)
                return;
            for (int i = 0; i < 8; i++)
            {
                nn::NQRNetworkPlayer *nqrNetworkPlayer = nqrNetworkManager->GetPlayerByIndex_OB(i);
                if (!nqrNetworkPlayer)
                    break;
                bool matching = true;
                for (int j = 0; j < 4; j++)
                    if (nqrNetworkPlayer->uid[j] != randomXuid[j])
                        matching = false;
                if (!matching)
                    continue;
                for (int j = 0; j < 4; j++) nqrNetworkPlayer->uid[j] = originXuid[j];
            }
        }
        else if (IsActive())
        {
            mc::CProfile *profile_instance = mc::CProfile::getInstance_OB();
            if (!profile_instance)
                return;
            mc::CProfile::PROFILE_DETAILS *profile_details = profile_instance->getProfileDetails();
            if (!profile_details)
                return;
            profile_details->setXuid(originXuid);
            isInit = false;
        }
#endif
#else
        if (IsEnable())
        {
            opend->getNoticeUI()->notify(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_NOTICE], opend->getOpenDMsgTable()[OPEN_D_MESSAGE_NON_PURCHASE_ALERT], 5.0f);
            DisableToggle();
        }
#endif
    }
};
