#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundSwingPacket : public Packet{
        public:
        static Packet* __ct(int arg0)
        {
            return ((Packet*(*)(void*, int))0x28B1C80)(nullptr, arg0);
        }
    };

    class OB_ServerboundSwingPacket : public OB_Packet{
        public:
        static OB_Packet* __ct(int arg0)
        {
            return ((OB_Packet*(*)(void*, int))(0x28B1C80))(nullptr, arg0);
        }
    };
}