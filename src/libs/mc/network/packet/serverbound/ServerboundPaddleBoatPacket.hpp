#pragma once

#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundPaddleBoatPacket : public Packet{
        public:
        static Packet* __ct(bool arg0, bool arg1)
        {
            return ((Packet*(*)(void*, bool, bool))0x28AE18C)(nullptr, arg0, arg1);
        }
    };
}