#pragma once

#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundTeleportToEntityPacket : public Packet{
        public:
        static Packet* __ct()
        {
            return ((Packet*(*)(void*))0x28B1F7C)(nullptr);
        }
    };
}