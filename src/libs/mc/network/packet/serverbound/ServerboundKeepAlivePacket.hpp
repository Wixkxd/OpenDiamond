#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundKeepAlivePacket : public Packet{
        public:
        static Packet* __ct(int arg0)
        {
            return ((Packet*(*)(void*, int))0x28B1C80)(nullptr, arg0);
        }
    };
}