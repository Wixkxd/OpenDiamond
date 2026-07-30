#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCAutoArmorCore.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/container/Inventory.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/item/Item.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/CraftItemPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundPlayerActionPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundSetCarriedItemPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundUseItemPacket.hpp>

namespace MCAutoArmorCore
{
    void AutoArmor_OB::setCarriedItemSlot(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, int targetItemSlot)
    {
        mc::ClientPacketListener *listener = me->packetListener;
        if (!listener)
            return;
        mc_boost::shared_ptr<mc::Packet> setCarriedItemPacket(mc::ServerboundSetCarriedItemPacket::__ct(nullptr, targetItemSlot));
        listener->send(setCarriedItemPacket);
        setCarriedItemPacket->deletePacket();
    }

    void AutoArmor_OB::craft(mc::ClientPacketListener *listener, int craftId)
    {
        mc_boost::shared_ptr<mc::Packet> craftPacket(mc::CraftItemPacket::__ct(nullptr, craftId, 0, 0));
        listener->send(craftPacket);
        craftPacket->deletePacket();
    }

    void AutoArmor_OB::itemUse(mc::ClientPacketListener *listener)
    {
        mc_boost::shared_ptr<mc::Packet> itemUsePacket(mc::ServerboundUseItemPacket::__ct(nullptr, 0));
        listener->send(itemUsePacket);
        itemUsePacket->deletePacket();
    }

    void AutoArmor_OB::fastCraft(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, bool tmp)
    {
        mc::ClientPacketListener *listener = me->packetListener;
        mc::not_null_ptr<mc::ItemInstance> item;
        mc::BlockPos pos(me.get());
        if (!listener)
            return;
        craft(listener, 0x19C);
        mc::not_null_ptr<mc::ItemInstance> item2(mc::ItemInstance::__ct(nullptr, mc::Item::byId(276), 1));
        me->inventory->add(item2);
        craft(listener, 0x170);
        item2 = mc::not_null_ptr<mc::ItemInstance>(mc::ItemInstance::__ct(nullptr, mc::Item::byId(261), 1));
        me->inventory->add(item2);
        for (int i = 0; i < 8; i++)
        {
            craft(listener, 0x197);
        }
        item2 = mc::not_null_ptr<mc::ItemInstance>(mc::ItemInstance::__ct(nullptr, mc::Item::byId(440), 64));
        me->inventory->add(item2);
        for (int i = 0; i < 64; i++)
        {
            craft(listener, 0x2A);
        }
        item2 = mc::not_null_ptr<mc::ItemInstance>(mc::ItemInstance::__ct(nullptr, mc::Item::byId(322), 64));
        me->inventory->add(item2);
        if (!tmp)
        {
            for (int armorSlot = 0; armorSlot < 4; armorSlot++)
            {
                me->inventory->getArmor(item, armorSlot);
                if (item->isEmpty())
                {
                    craft(listener, 0xAF - armorSlot);
                    mc::not_null_ptr<mc::ItemInstance> item2(mc::ItemInstance::__ct(nullptr, mc::Item::byId(313 - armorSlot), 1));
                    me->inventory->add(item2);
                }
            }
        }
        item2->__dt();
    }

    void AutoArmor_OB::autoArmor(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me)
    {
        mc::ClientPacketListener *listener = me->packetListener;
        if (!listener)
            return;

        for (int i = 3; i >= 0; i--)
        {
            armorItem[3 - i] = me->inventory->getArmor(i)->getItemId();
        }

        for (int a = 0; a < 4; a++)
            if (armorItem[a] != 310 + a)
            {
                bool isExists = false;
                for (int b = 0; b < 9; b++)
                {
                    if (me->inventory->getItem(b)->getItemId() == 310 + a)
                        isExists = true;
                }
                if (!isExists)
                {
                    craft(listener, 0xAC + a);
                    mc::not_null_ptr<mc::ItemInstance> item(mc::ItemInstance::__ct(nullptr, mc::Item::byId(310 + a), 1));
                    me->inventory->add(item);
                    item->__dt();
                }
            }

        for (int a = 0; a < 4; a++)
        {
            if (armorItem[a] != 310 + a)
                for (int b = 0; b < 9; b++)
                {
                    if (me->inventory->getItem(b)->getItemId() == 310 + a)
                    {
                        setCarriedItemSlot(me, b);
                        itemUse(me->packetListener);
                        undoSlotFlag = true;
                    }
                }
        }
    }

    void AutoArmor_OB::autoGapple(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me)
    {
        mc::ClientPacketListener *listener = me->packetListener;
        if (!listener)
            return;
        mc::not_null_ptr<mc::ItemInstance> item;
        mc::BlockPos pos(me.get());
        if (me->inventory->offHand()->getItemId() == 322 && me->inventory->offHand()->getAuxValue() == 1)
        {
            bool button = *(bool *) 0x103CBA20;
            mc_boost::shared_ptr<mc::Packet> itemUsePacket2(mc::ServerboundUseItemPacket::__ct(nullptr, 1));
            if (!button)
            {
                me->stopUsingItem();
                listener->send(itemUsePacket2);
                itemUsePacket2->deletePacket();
            }
            for (int count = me->inventory->offHand()->getCount(); count < 64; count++)
            {
                craft(listener, 0x2A);
                me->inventory->offHand()->count++;
            }
        }
        for (int slot = 0; slot < 9; slot++)
        {
            me->inventory->getItem(item, slot);
            if (item->getItemId() == 322 && me->inventory->offHand()->getItemId() != 322)
            {
                if (!isExecuted3)
                {
                    setCarriedItemSlot(me, slot);
                    undoSlotFlag = true;
                    mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundPlayerActionPacket::__ct(
                            nullptr, mc::ServerboundPlayerActionPacket::Action::swapHeldItems, pos, mc::Direction::UP, 0));
                    listener->send(packet);
                    packet->deletePacket();
                    isExecuted3 = true;
                }
            }
            if (me->inventory->offHand()->getItemId() == 322)
                isExecuted3 = false;
        }
    }

    int AutoArmor_OB::enableAutoArmor()
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return 0;

        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return 0;

        if(undoSlotFlag) setCarriedItemSlot(me, me->inventory->currentItem);
        //if (Button_ExecuteEasyHitArrow) return;

        if (me->entity->isAlive())
            isExecuted4 = false;
        if (!me->entity->isAlive() && !isExecuted4)
        {
            isExecuted4 = true;
            // kernel_write_value(0x031EA43C,0x886308F8);
            //fastCraft(me, isExecuted4);
        }
        //if (BUTTON_SR && BUTTON_DPAD_UP)
        //{
        //    if (!isButton)
        //    {
        //        // kernel_write_value(0x031EA43C,0x886308F8);
        //        fastCraft(me, isExecuted4);
        //        isButton = true;
        //    }
        //}
        //else
        //    isButton = false;
        autoArmor(me);

        is_enabled = true;
        return 0;
    }

    void AutoArmor_OB::enableAutoGapple()
    {
        if(isEHArrowEnable) return;
        
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;

        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;

        if(undoSlotFlag) setCarriedItemSlot(me, me->inventory->currentItem);
        
        autoGapple(me);
    }

    int AutoArmor_OB::disableAutoArmor()
    {
        for (int i = 0; i < 4; i++)
        {
            armorItem[i] = 0;
            isExecuted2[i] = false;
        }
        isExecuted3 = false;
        isExecuted4 = false;
        isExecuted5 = false;
        execute = false;
        isButton = false;

        is_enabled = false;
        return 0;
    }

    AutoArmor_OB *Instance{nullptr};
}

#endif // MICRO_DIAMOND_ENABLED