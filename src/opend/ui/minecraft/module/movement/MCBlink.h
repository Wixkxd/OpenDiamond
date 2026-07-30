#pragma once
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class MCBlink : public OpenDToggleModule, public MCHookEvent
{
    bool stopLocalPlayer_sendPosition = false;

public:
    MCBlink(OpenD *parent)
        : OpenDToggleModule(parent, ("Blink"), OPEN_D_MESSAGE_MOVEMENT_BLINK, OPEN_D_TEXTURE_NULL)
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
            stopLocalPlayer_sendPosition = true;
        }
        else if (IsActive())
        {
            mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundMovePlayerPosPacket::__ct(
                    nullptr, me->position.x, me->position.y, 0.0f, me->position.z, true, true));
            listener->send(packet);

            stopLocalPlayer_sendPosition = false;
        }
        DisableActive();
    }

    inline bool LocalPlayer_sendPosition_Hook_SkipReal() override
    {
        return stopLocalPlayer_sendPosition;
    }
};