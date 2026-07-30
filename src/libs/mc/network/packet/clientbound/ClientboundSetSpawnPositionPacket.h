#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"
#include "../../../internal/boost/shared_ptr.hpp"
#include "../../../item/ItemInstance.hpp"

namespace mc {
    class ClientboundSetSpawnPositionPacket : public Packet {
    public:
        static ClientboundSetSpawnPositionPacket* __ct(ClientboundSetSpawnPositionPacket *this__, int x, int y, int z)
        {
            return ((ClientboundSetSpawnPositionPacket*(*)(ClientboundSetSpawnPositionPacket*, int, int, int))0x02224574)(this__, x, y, z);
        }
    };
}