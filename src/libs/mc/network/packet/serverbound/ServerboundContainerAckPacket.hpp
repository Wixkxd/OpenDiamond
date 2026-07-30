#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundContainerAckPacket : public Packet{
        public:
        static Packet* __ct(int arg0, int16_t arg1, bool arg2)
        {
            return ((Packet*(*)(void*, int, int16_t, bool))0x28AA244)(nullptr, arg0, arg1, arg2);
        }
    };
}