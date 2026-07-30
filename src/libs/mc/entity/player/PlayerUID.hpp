#pragma once
#ifndef MC_PLAYERUID_H_
#define MC_PLAYERUID_H_

#include <libs/mc/internal/UseInternalAllocator.hpp>

#include "../../internal/common.h"

// forward declaration
namespace mc {
    class PlayerUID;
}

// linking for minecraft internal functions
namespace mc_link {
}

namespace mc {

class PlayerUID : public UseInternalAllocator {
public:
    unsigned int uid[5];

    PlayerUID(unsigned int *uid)
    {
        ((void(*)(PlayerUID*, unsigned int*, bool, bool))0x034a26e8)(this, uid, true, true);
    }

    bool operator==(const PlayerUID &o){
        bool result = true;
        for(int i = 0; i < 4; i++){
            if(uid[i] != o.uid[i]) result = false;
        }
        return result;
    }

    bool operator==(unsigned int *o){
        bool result = true;
        for(int i = 0; i < 4; i++){
            if(uid[i] != o[i]) result = false;
        }
        return result;
    }
};
MC_CHECK_SIZE(PlayerUID, 0x14);

}

#endif