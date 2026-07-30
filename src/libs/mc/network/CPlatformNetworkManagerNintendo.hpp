#ifndef __C_PLATFORM_NETWORK_MANAGER_NINTENDO_H__
#define __C_PLATFORM_NETWORK_MANAGER_NINTENDO_H__

#include <utils/InstanceAddress.h>

#include <cstdint>
#include <net/library/vector.hpp>
#include <net/minecraft/network/FriendSessionInfo.hpp>

namespace net_link {
    static const unsigned int GetSessionList__31CPlatformNetworkManagerNintendoFiT1b = 0x0346DCC8;
}

class CPlatformNetworkManagerNintendo {
public:

    static CPlatformNetworkManagerNintendo *GetInstance() {
        return *(CPlatformNetworkManagerNintendo**)0x109C91E4_IA;
    }

    std::vector<FriendSessionInfo *> *GetSessionList(int unk_i0, int unk_i1, bool unk_b0) {
        return  ((std::vector<FriendSessionInfo *>*(*)(CPlatformNetworkManagerNintendo*, int, int, bool))net_link::GetSessionList__31CPlatformNetworkManagerNintendoFiT1b)
        (this, unk_i0, unk_i1, unk_b0);
    }

};

#endif