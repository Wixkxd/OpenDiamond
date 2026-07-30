#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;
namespace mc { class Inventory; }

class MCFixTradePacket : public OpenDToggleModule, public MCHookEvent
{
public:
    MCFixTradePacket(OpenD *opend);

    bool ServerGamePacketListenerImpl_handleTradeItem_Hook_SkipReal() override { return IsEnable(); }
    void ServerGamePacketListenerImpl_handleTradeItem_Hook_GetArg(
        mc::ServerGamePacketListenerImpl *this_, mc_boost::shared_ptr<mc::TradeItemPacket> packet) override
    {
        if (IsEnable())
            CustomHandleTradeItem(this_, packet);
    }

    void CustomHandleTradeItem(mc::ServerGamePacketListenerImpl*, mc_boost::shared_ptr<mc::TradeItemPacket>);
};
