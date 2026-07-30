#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"
#include "../../../internal/boost/shared_ptr.hpp"
#include "../../../item/ItemInstance.hpp"

namespace mc {
    class ClientboundContainerSetSlotPacket : public Packet {
    public:
        static ClientboundContainerSetSlotPacket* __ct(ClientboundContainerSetSlotPacket *this__, int id, int slot, mc_boost::shared_ptr<ItemInstance> item)
        {
            return ((ClientboundContainerSetSlotPacket*(*)(ClientboundContainerSetSlotPacket*, int, int, mc_boost::shared_ptr<ItemInstance>))0x021D739C)(this__, id, slot, item);
        }
    };

    class OB_ClientboundContainerSetSlotPacket : public OB_Packet {
    public:
        static OB_ClientboundContainerSetSlotPacket* __ct(OB_ClientboundContainerSetSlotPacket *this__, int id, int slot, mc_boost::shared_ptr<ItemInstance> item)
        {
            return ((OB_ClientboundContainerSetSlotPacket*(*)(OB_ClientboundContainerSetSlotPacket*, int, int, mc_boost::shared_ptr<ItemInstance>))0x021D739C)(this__, id, slot, item);
        }
    };
}