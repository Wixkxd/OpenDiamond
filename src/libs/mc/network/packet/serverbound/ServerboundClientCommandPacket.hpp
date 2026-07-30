#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundClientCommandPacket : public Packet{
        public:
        static Packet* __ct(int arg0)
        {
            return ((Packet*(*)(void*, int))0x28A9D64)(nullptr, arg0);
        }
    };
}