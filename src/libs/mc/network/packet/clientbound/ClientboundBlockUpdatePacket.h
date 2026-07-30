#pragma once

#include "../../../internal/boost/shared_ptr.hpp"
#include "../../../item/ItemInstance.hpp"
#include "../../../network/packet/Packet.hpp"
#include "../../../util/BlockPos.hpp"
#include <cstdint>

namespace mc
{
    class ClientboundBlockUpdatePacket : public Packet
    {
    public:
        ClientboundBlockUpdatePacket(Level *level, BlockPos *pos)
        {
            __ct(this, level, pos);
        }
        static ClientboundBlockUpdatePacket *__ct(ClientboundBlockUpdatePacket *this__, Level *level, BlockPos *pos)
        {
            return ((ClientboundBlockUpdatePacket * (*) (ClientboundBlockUpdatePacket *, Level *, BlockPos *) ) 0x021DF3C8)(this__, level, pos);
        }

        unsigned int field_0x10;
        unsigned int field_0x14;
        unsigned int field_0x18;
        unsigned int field_0x1C;
        unsigned int field_0x20;
        unsigned int field_0x24;
        unsigned int field_0x28;
        unsigned int field_0x2C;
    };
    MC_CHECK_SIZE(ClientboundBlockUpdatePacket, 0x30);
}