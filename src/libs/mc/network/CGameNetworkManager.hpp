#ifndef __CGAME_NETWORK_MANAGER_H__
#define __CGAME_NETWORK_MANAGER_H__

#include <utils/InstanceAddress.h>

#include <mc/network/FriendSessionInfo.hpp>

namespace net_link {
    static const unsigned int JoinGame__19CGameNetworkManagerFP17FriendSessionInfoib = 0x02D57558;
    static const unsigned int IsHost__19CGameNetworkManagerFv                        = 0x02D54BD4;
    static const unsigned int GetPlayerCount__19CGameNetworkManagerFv                = 0x02D54FCC;
}

class CGameNetworkManager {
public:

    static inline CGameNetworkManager *GetNetworkManager() {
        return (CGameNetworkManager*)0x109f83fc_IA;
    }

    void JoinGame(FriendSessionInfo *info, int unk_i0, bool unk_b0) {
        return ((void(*)(CGameNetworkManager*, FriendSessionInfo*, int, bool))net_link::JoinGame__19CGameNetworkManagerFP17FriendSessionInfoib)
        (this, info, unk_i0, unk_b0);
    }

    bool IsHost() {
        return ((bool(*)(CGameNetworkManager*))net_link::IsHost__19CGameNetworkManagerFv)
        (this);
    }

    int GetPlayerCount() {
        return ((int(*)(CGameNetworkManager*))net_link::GetPlayerCount__19CGameNetworkManagerFv)
        (this);
    }

};

#endif