#pragma once

#include "Packet.hpp"

namespace net_link {
    static const unsigned int __ct__10VotePacketFicN21  = 0x02aa5d0c;
}

namespace mc{

class VotePacket : public Packet {
public:

    static inline VotePacket *__ct(void *ptr ,char mode, int count,  int playerIndex1, int playerIndex2) {
        return ((VotePacket*(*)(void*,int,char,int,int))net_link::__ct__10VotePacketFicN21)
        (ptr,mode,count,playerIndex1,playerIndex2);
    }
};

}