#pragma once

#include <vector>

#include <libs/hook/ReplaceFunc.hpp>
#include <libs/mc/mc.h>
#include <libs/mc/network/server/PlayerList.hpp>

#include <utils/logger.h>

#include "../MCPlayerInfo.h"
#include "../MCPlayerInfoList.h"

namespace mc_patch
{

    extern hook::ReplaceFunc<bool, mc::PlayerList *, mc::PlayerUID *> playerList_isXuidBannedPatchFuncObj;
    extern MCPlayerInfoList *mcBannedPlayerInfoListObj;
    extern MCPlayerInfoList *mcIPBannedPlayerInfoListObj;

    inline bool playerList_isXuidBannedPatchFunc(mc::PlayerList *__this, mc::PlayerUID *uid)
    {
        if (mcBannedPlayerInfoListObj)
        {
            MCPlayerInfoList &plist = *mcBannedPlayerInfoListObj;
            MCPlayerInfo p((unsigned int *) uid->uid);
            if (plist == p.getPid())
                return true;
        }
        if (mcIPBannedPlayerInfoListObj)
        {
            MCPlayerInfoList &plist = *mcIPBannedPlayerInfoListObj;
            MCPlayerInfo target((unsigned int *) uid->uid);
            for (auto &player : plist)
                if (player.getIP() == target.getIP())
                    return true;
        }
        return false;
    }

}

inline void MCXuidBannedPatch()
{
    mc_patch::mcBannedPlayerInfoListObj = nullptr;
    mc_patch::mcIPBannedPlayerInfoListObj = nullptr;
    mc_patch::playerList_isXuidBannedPatchFuncObj.init();
    mc_patch::playerList_isXuidBannedPatchFuncObj.replace(0x032A8CBC, mc_patch::playerList_isXuidBannedPatchFunc);
}

inline void MCSetPatchBannedPlayerInfo(MCPlayerInfoList *mcPlayerInfoList)
{
    mc_patch::mcBannedPlayerInfoListObj = mcPlayerInfoList;
}

inline void MCSetPatchIPBannedPlayerInfo(MCPlayerInfoList *mcPlayerInfoList)
{
    mc_patch::mcIPBannedPlayerInfoListObj = mcPlayerInfoList;
}