#pragma once

#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundResourcePackPacket : public Packet{
        public:
        static Packet* __ct()
        {
            return ((Packet*(*)(void*))0x28B0088)(nullptr);
        }
    };
}