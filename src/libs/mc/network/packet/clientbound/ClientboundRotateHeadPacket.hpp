#pragma once

#include "../Packet.hpp"

namespace net_link {
    static const unsigned int __ct__27ClientboundRotateHeadPacketFv = 0x021E0AD4;
}

namespace mc {

class ClientboundRotateHeadPacket : public Packet {
public:

    static inline ClientboundRotateHeadPacket *__ct(ClientboundRotateHeadPacket *ptr) {
        return ((ClientboundRotateHeadPacket*(*)(ClientboundRotateHeadPacket*))net_link::__ct__27ClientboundRotateHeadPacketFv)
        (ptr);
    }

};

}