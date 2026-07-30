#pragma once

#include "Packet.hpp"

namespace net_link {
    static const unsigned int __ct__17PlayerReadyPacketFUib = 0x02786734;
}

namespace mc{

class PlayerReadyPacket : public Packet {
public:

    static inline PlayerReadyPacket *__ct(void *ptr, unsigned int unk_0, bool unk_1) {
        return ((PlayerReadyPacket*(*)(void*,unsigned int,bool))net_link::__ct__17PlayerReadyPacketFUib)
        (ptr,unk_0,unk_1);
    }

};

}