#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundAcceptTeleportationPacket : public Packet{
        public:
        static Packet* __ct(int arg0)
        {
            return ((Packet*(*)(void*, int))0x28A789C)(nullptr, arg0);
        }
    };
}