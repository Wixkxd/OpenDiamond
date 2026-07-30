#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundSetCarriedItemPacket : public Packet{
        public:
        static Packet* __ct(ServerboundSetCarriedItemPacket *ptr, int slot)
        {
            return ((Packet*(*)(ServerboundSetCarriedItemPacket*, int))0x28B0550)(ptr, slot);
        }
    };

    class OB_ServerboundSetCarriedItemPacket : public OB_Packet{
        public:
        static OB_Packet* __ct(ServerboundSetCarriedItemPacket *ptr, int slot)
        {
            return ((OB_Packet*(*)(ServerboundSetCarriedItemPacket*, int))(0x28B0550))(ptr, slot);
        }
    };
}