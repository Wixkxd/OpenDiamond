#include "packet.h"

#include "building_data/Direction.h"

#include <libs/mc/item/Item.hpp>
#include <libs/mc/util/Direction.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundMovePlayerPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundUseItemOnPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundPlayerActionPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundSetCreativeModeSlotPacket.hpp>

namespace we::packet
{

void movePlayerPos(mc::ClientPacketListener *listener, const Vec3i &pos)
{
    mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundMovePlayerPosPacket::__ct(
        nullptr, pos.x, pos.y, 0.0f, pos.z, true, true));
    listener->send(packet);
    packet->deletePacket();
}

void setBlock(mc::ClientPacketListener *listener, const Vec3i &pos, bool offHand)
{
    mc::BlockPos blockPos(pos.x, pos.y, pos.z);

    mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundUseItemOnPacket::__ct(
        nullptr, blockPos, mc::Direction::DOWN, (int) offHand, 0, 0, 0));
    listener->send(packet);
    packet->deletePacket();
}

void setBlock(mc::ClientPacketListener *listener, const Vec3i &pos, const bd::Direction &direction, bool offHand)
{
    mc::BlockPos blockPos(pos.x, pos.y, pos.z);

    const mc::Direction *mcdir = mc::Direction::DOWN;
    int yaw = 0, pitch = 0;
    
    if      (direction & bd::Direction::UP)   pitch = -90, mcdir = mc::Direction::DOWN;
    else if (direction & bd::Direction::DOWN) pitch = 90,  mcdir = mc::Direction::UP;

    if      (direction & bd::Direction::EAST)  { yaw = 270; if (direction & bd::Direction::APPLY_FACING) mcdir = mc::Direction::EAST; }
    else if (direction & bd::Direction::WEST)  { yaw = 90;  if (direction & bd::Direction::APPLY_FACING) mcdir = mc::Direction::WEST; }
    else if (direction & bd::Direction::SOUTH) { yaw = 0;   if (direction & bd::Direction::APPLY_FACING) mcdir = mc::Direction::SOUTH; }
    else if (direction & bd::Direction::NORTH) { yaw = 180; if (direction & bd::Direction::APPLY_FACING) mcdir = mc::Direction::NORTH; }

    mc::Packet *packets[2] = {
        mc::ServerboundMovePlayerRotPacket::__ct(nullptr, yaw, pitch, true, 0),
        mc::ServerboundUseItemOnPacket::__ct(nullptr, blockPos, mcdir, (int) offHand, 0, 0, 0)
    };

    for (mc::Packet *packet : packets)
    {
        listener->send(packet);
        packet->deletePacket();
    }
}

void removeBlock(mc::ClientPacketListener *listener, const Vec3i &pos)
{
    mc::BlockPos blockPos(pos.x, pos.y, pos.z);
    
    mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundPlayerActionPacket::__ct(
        nullptr, mc::ServerboundPlayerActionPacket::Action::startDestroyBlock, blockPos, mc::Direction::UP, 0));
    listener->send(packet);
    packet->deletePacket();
}

void setCreativeModeSlot(mc::ClientPacketListener *listener, mc::ItemInstance *itemInstance, int slot)
{
    mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundSetCreativeModeSlotPacket::__ct(
        nullptr, slot, itemInstance));
    listener->send(packet);
    packet->deletePacket();
}

void setCreativeModeSlot(mc::ClientPacketListener *listener, int itemId, int itemDamage, int itemCount, int slot)
{
    mc_boost::shared_ptr<mc::ItemInstance> itemInstance(mc::ItemInstance::__ct(nullptr, mc::Item::byId(itemId), itemCount));
    itemInstance->setAuxValue(itemDamage);
    
    mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundSetCreativeModeSlotPacket::__ct(
        nullptr, slot, itemInstance));
    listener->send(packet);
    packet->deletePacket();

    itemInstance->__dt();
}

} // namespace we::packet
