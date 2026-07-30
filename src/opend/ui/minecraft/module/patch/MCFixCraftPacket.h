#pragma once

#include <unordered_map>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc
{

class CraftItemPacket;
class Inventory;
class Recipe;
class ServerGamePacketListenerImpl;

} // namespace mc

class MCFixCraftPacket : public OpenDToggleModule, public MCHookEvent
{
private:
    mc::ServerGamePacketListenerImpl *ServerGamePacketListenerImpl_handleCraftItem_Hook_this;
    mc_boost::shared_ptr<mc::CraftItemPacket> ServerGamePacketListenerImpl_handleCraftItem_Hook_packet;

    bool skipOnce = false;

    bool HasIngredients(mc::Inventory *inventory, mc::Recipe *recipe);

    bool ServerGamePacketListenerImpl_handleCraftItem_Hook_SkipReal() override;
    void ServerGamePacketListenerImpl_handleCraftItem_Hook_GetArg(mc::ServerGamePacketListenerImpl *this_, mc_boost::shared_ptr<mc::CraftItemPacket> *packet) override;

public:
    MCFixCraftPacket(OpenD *opend);
};
