#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../../widget/MCModuleWidget.h"

class MCNetworkDisconnection : public MCModuleWidget
{

public:
    MCNetworkDisconnection(OpenDBaseForm *parent)
        : MCModuleWidget(parent, "OPEND_CHEAT_NETWORK_DISCONNECTION"), OPEN_D_MESSAGE_NULL), OPEN_D_MESSAGE_NULL, false)
    {
    }

    inline void moduleBackground() override
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;
        mc::ClientPacketListener *listener = me->packetListener;
        if (!listener)
            return;

        if (!isChangeEnable())
            return;
        if (isEnable())
        {
            mc_boost::shared_ptr<mc::Packet> packet(mc::ClientboundRotateHeadPacket::__ct(nullptr));
            listener->send(packet);
            packet->deletePacket();
        }
    }
};