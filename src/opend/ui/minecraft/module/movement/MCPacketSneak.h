#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCPacketSneak : public OpenDToggleModule
{
public:
    inline MCPacketSneak(OpenD *opend)
        : OpenDToggleModule(opend, ("PacketSneak"), OPEN_D_MESSAGE_MOVEMENT_PACKET_SNEAK, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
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

        if (IsEnable())
        {
            mc_boost::shared_ptr<mc::OB_Packet> packet(mc::OB_ServerboundPlayerCommandPacket::__ct(
                    nullptr, me->entity, mc::OB_ServerboundPlayerCommandPacket::Action::startSneaking));
            listener->send(packet);
            packet->deletePacket();
        }
        else if (IsActive() && !me->isSneaking())
        {
            mc_boost::shared_ptr<mc::OB_Packet> packet(mc::OB_ServerboundPlayerCommandPacket::__ct(
                    nullptr, me->entity, mc::OB_ServerboundPlayerCommandPacket::Action::stopSneaking));
            listener->send(packet);
            packet->deletePacket();
        }
        DisableActive();
    }
};