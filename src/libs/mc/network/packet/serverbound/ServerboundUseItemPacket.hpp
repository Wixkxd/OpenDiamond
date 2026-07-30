#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"


namespace mc{
    class ServerboundUseItemPacket : public Packet{
        public:
        static Packet* __ct(ServerboundUseItemPacket *this__, int arg0)
        {
            return ((Packet*(*)(void*, int))0x28B2B8C)(this__, arg0);
        }
    };

    class OB_ServerboundUseItemPacket : public OB_Packet{
        public:
        static OB_Packet* __ct(OB_ServerboundUseItemPacket *this__, int arg0)
        {
            return ((OB_Packet*(*)(void*, int))(0x28B2B8C))(this__, arg0);
        }
    };
}