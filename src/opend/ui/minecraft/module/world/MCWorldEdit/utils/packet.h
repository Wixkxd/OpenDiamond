#pragma once

#include "Vec3i.h"
#include "building_data/Direction.h"

namespace mc
{

class ClientPacketListener;
class ItemInstance;

} // namespace mc

namespace we::packet
{

void setBlock(mc::ClientPacketListener *listener, const Vec3i &pos, bool offHand = false);
void setBlock(mc::ClientPacketListener *listener, const Vec3i &pos, const bd::Direction &direction, bool offHand = false);
void movePlayerPos(mc::ClientPacketListener *listener, const Vec3i &pos);
void removeBlock(mc::ClientPacketListener *listener, const Vec3i &pos);
void setCreativeModeSlot(mc::ClientPacketListener *listener, mc::ItemInstance *itemInstance, int slot);
void setCreativeModeSlot(mc::ClientPacketListener *listener, int itemId, int itemDamage, int itemCount, int slot);

} // namespace we::packet
