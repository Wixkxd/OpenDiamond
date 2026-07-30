#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"
#include "../../..//item/ItemInstance.hpp"

namespace mc{
    class ServerboundSetCreativeModeSlotPacket : public Packet{
        public:
        static Packet* __ct(void *ptr, int slot, mc_boost::shared_ptr<ItemInstance> item)
        {
            return ((Packet*(*)(void*, int, mc_boost::shared_ptr<ItemInstance>))0x28B09F8)(ptr, slot, item);
        }
    };
}