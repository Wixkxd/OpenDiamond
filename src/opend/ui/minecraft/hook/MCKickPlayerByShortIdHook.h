#pragma once

#include <vector>

#include <libs/hook/ReplaceFunc.hpp>

#include <libs/mc/client/nn/NQRNetworkManager_WiiU.hpp>

#include <utils/logger.h>

#include "../MCPlayerInfo.h"
#include "../MCPlayerInfoList.h"

namespace mc { class ServerPlayer; class PlayerList; }

namespace mc_patch
{

    extern hook::ReplaceFunc<void, mc::PlayerList *, unsigned char> playerList_kickPlayerByShortIdObj;
    extern MCPlayerInfoList *mcBanPlayerInfoListObj;
    extern MCPlayerInfoList *mcTmpBanPlayerInfoListObj;
    extern bool isMCKickPlayerByShortIdHookEnable;

    inline void playerList_kickPlayerByShortIdFunc(mc::PlayerList *__this, unsigned char smallId)
    {
        if (!isMCKickPlayerByShortIdHookEnable)
            return playerList_kickPlayerByShortIdObj.real(__this, smallId);

        auto nnm = nn::NQRNetworkManager_WiiU::getInstance_OB();

        if (mcTmpBanPlayerInfoListObj && nnm)
        {
            auto networkPlayer = nnm->GetPlayerBySmallId(smallId);

            if (networkPlayer)
            {
                *mcBanPlayerInfoListObj += networkPlayer;
                *mcTmpBanPlayerInfoListObj += networkPlayer;
            }
        }
        playerList_kickPlayerByShortIdObj.real(__this, smallId);
    }

}

inline void MCKickPlayerByShortIdHook()
{
    mc_patch::mcBanPlayerInfoListObj = nullptr;
    mc_patch::mcTmpBanPlayerInfoListObj = nullptr;
    mc_patch::playerList_kickPlayerByShortIdObj.init();
    mc_patch::playerList_kickPlayerByShortIdObj.replace(0x032A8BE4, mc_patch::playerList_kickPlayerByShortIdFunc);
}

inline void MCSetPatchTmpBannedPlayerInfo(MCPlayerInfoList *mcBannedPlayerInfoList, MCPlayerInfoList *mcTmpBannedPlayerInfoList)
{
    mc_patch::mcBanPlayerInfoListObj = mcBannedPlayerInfoList;
    mc_patch::mcTmpBanPlayerInfoListObj = mcTmpBannedPlayerInfoList;
}

inline void MCKickPlayerByShortIdHookEnable()
{
    mc_patch::isMCKickPlayerByShortIdHookEnable = true;
}

inline void MCKickPlayerByShortIdHookDisable()
{
    mc_patch::isMCKickPlayerByShortIdHookEnable = false;
}