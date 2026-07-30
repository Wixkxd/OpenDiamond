#include "MCNQRAddConnectedPlayerHook.h"

#include <mutex>

hook::ReplaceFunc<void, nn::NQRNetworkManager_WiiU *, nn::NQRNetworkPlayer *> mc_patch::nqrNetworkManager_WiiU_AddConnectedPlayerObj;
MCPlayerInfoList *mc_patch::mcMetPlayerInfoListObj;

namespace
{
    constexpr int MAX_PENDING_MET_PLAYERS = 16;
    constexpr int MAX_PENDING_NAME_LENGTH = 128;

    struct PendingMetPlayerInfo
    {
        wchar_t nnid[MAX_PENDING_NAME_LENGTH + 1]{};
        wchar_t mii[MAX_PENDING_NAME_LENGTH + 1]{};
        unsigned int xuid[4]{};
        unsigned int pid{0};
    };

    std::mutex pendingMetPlayersMutex;
    PendingMetPlayerInfo pendingMetPlayers[MAX_PENDING_MET_PLAYERS];
    int pendingMetPlayerCount = 0;

    void CopyWideBounded(const wchar_t *src, wchar_t *dst, int dstCount)
    {
        if (!dst || dstCount <= 0)
            return;

        dst[0] = L'\0';
        if (!src)
            return;

        int i = 0;
        for (; i + 1 < dstCount && i < MAX_PENDING_NAME_LENGTH && src[i]; i++)
            dst[i] = src[i];
        dst[i] = L'\0';
    }
}

void mc_patch::QueueMetPlayerFromNetworkThread(nn::NQRNetworkPlayer *networkPlayer)
{
    if (!networkPlayer)
        return;

    std::lock_guard<std::mutex> guard(pendingMetPlayersMutex);
    if (pendingMetPlayerCount >= MAX_PENDING_MET_PLAYERS)
        return;

    PendingMetPlayerInfo &pending = pendingMetPlayers[pendingMetPlayerCount++];
    CopyWideBounded(networkPlayer->GetNetworkNameW(), pending.nnid, MAX_PENDING_NAME_LENGTH + 1);
    CopyWideBounded(networkPlayer->GetMiiName(), pending.mii, MAX_PENDING_NAME_LENGTH + 1);
    auto uid = networkPlayer->GetUID();
    if (uid)
    {
        for (int i = 0; i < 4; i++)
            pending.xuid[i] = uid[i];
    }
    pending.pid = networkPlayer->pid;
}

void mc_patch::DrainMetPlayerQueue(MCPlayerInfoList *mcPlayerInfoList)
{
    if (!mcPlayerInfoList)
        return;

    PendingMetPlayerInfo localPending[MAX_PENDING_MET_PLAYERS];
    int localCount = 0;

    {
        std::lock_guard<std::mutex> guard(pendingMetPlayersMutex);
        localCount = pendingMetPlayerCount;
        for (int i = 0; i < localCount; i++)
            localPending[i] = pendingMetPlayers[i];
        pendingMetPlayerCount = 0;
    }

    for (int i = 0; i < localCount; i++)
    {
        MCPlayerInfo playerInfo(localPending[i].nnid, localPending[i].mii, localPending[i].xuid, localPending[i].pid);
        *mcPlayerInfoList += playerInfo;
        mcPlayerInfoList->save_back();
    }
}
