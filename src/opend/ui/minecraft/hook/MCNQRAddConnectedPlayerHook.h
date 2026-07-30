#pragma once

#include <vector>

#include <libs/hook/ReplaceFunc.hpp>
#include <libs/mc/mc.h>

#include <utils/logger.h>

#include "../MCPlayerInfo.h"
#include "../MCPlayerInfoList.h"

namespace mc_patch
{

    extern hook::ReplaceFunc<void, nn::NQRNetworkManager_WiiU *, nn::NQRNetworkPlayer *> nqrNetworkManager_WiiU_AddConnectedPlayerObj;
    extern MCPlayerInfoList *mcMetPlayerInfoListObj;
    void QueueMetPlayerFromNetworkThread(nn::NQRNetworkPlayer *networkPlayer);
    void DrainMetPlayerQueue(MCPlayerInfoList *mcPlayerInfoList);

    inline void nqrNetworkManager_WiiU_AddConnectedPlayerFunc(nn::NQRNetworkManager_WiiU *__this, nn::NQRNetworkPlayer *networkPlayer)
    {
        if (mcMetPlayerInfoListObj && networkPlayer && !mc::CProfile::getInstance_OB()->getProfileDetails()->sameXuid(networkPlayer->GetUID()))
        {
            QueueMetPlayerFromNetworkThread(networkPlayer);
        }
        nqrNetworkManager_WiiU_AddConnectedPlayerObj.real(__this, networkPlayer);
    }

}

inline void MCNQRAddConnectedPlayerHook()
{
    mc_patch::mcMetPlayerInfoListObj = nullptr;
    mc_patch::nqrNetworkManager_WiiU_AddConnectedPlayerObj.init();
    mc_patch::nqrNetworkManager_WiiU_AddConnectedPlayerObj.replace(0x0348DEAC, mc_patch::nqrNetworkManager_WiiU_AddConnectedPlayerFunc);
}

inline void MCSetPatchMetPlayerInfo(MCPlayerInfoList *mcPlayerInfoList)
{
    mc_patch::mcMetPlayerInfoListObj = mcPlayerInfoList;
}

inline void MCDrainPatchMetPlayerInfo()
{
    mc_patch::DrainMetPlayerQueue(mc_patch::mcMetPlayerInfoListObj);
}
