#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include "../Packet.hpp"

namespace mc
{

class ItemInstance;

class ServerboundContainerClickPacket : public Packet
{
public:
    enum class ClickType
    {
        TAKE,
        QUICK_MOVE
    };
    
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int containerId;
    unsigned int slotNum;
    unsigned int buttonNum;
    unsigned int uid;
    mstd::vector<mc_boost::shared_ptr<ItemInstance>> items;
    ClickType clickType;
    unsigned int numSlots;

    static ServerboundContainerClickPacket *__ct(ServerboundContainerClickPacket *ptr,int unk_04, int slot, int unk_06, ClickType clickType, mc_boost::shared_ptr<ItemInstance> itemInstance, short unk_09)
    {
        return ((ServerboundContainerClickPacket *(*)(ServerboundContainerClickPacket *, int, int, int, ClickType, mc_boost::shared_ptr<ItemInstance>, short))0x028AAAFC)
            (ptr, unk_04, slot, unk_06, clickType, itemInstance, unk_09);
    }
};
MC_CHECK_SIZE(ServerboundContainerClickPacket, 0x40);

} // namespace mc
