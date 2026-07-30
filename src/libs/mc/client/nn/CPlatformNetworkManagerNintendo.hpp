#pragma once

#include <utils/InstanceAddress.h>

#include "../../internal/std/vector.hpp"

#include "FriendSessionInfo.hpp"

namespace nn{

class CPlatformNetworkManagerNintendo{
public:
    static CPlatformNetworkManagerNintendo *getInstance(){
        return *(CPlatformNetworkManagerNintendo**)0x109C91E4_IA;
    }
    void GetFullFriendSessionInfo(FriendSessionInfo *friendSessionInfo, void*(*unk2)(bool, void*), void *unk3){
        ((void(*)(CPlatformNetworkManagerNintendo*, FriendSessionInfo*, void*(*)(bool, void*), void*))0x0346e01c)(this,friendSessionInfo,unk2,unk3);
    }
    mstd::vector<FriendSessionInfo*> *GetSessionList(int unk1, int unk2, bool unk3){
        return ((mstd::vector<FriendSessionInfo*>*(*)(CPlatformNetworkManagerNintendo*, int, int, bool))0x0346DCC8)(this,unk1,unk2,unk3);
    }
};

}