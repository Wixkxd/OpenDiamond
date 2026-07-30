#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNoFallDamage : public OpenDToggleModule, public MCHookEvent
{
    
public:
    inline MCNoFallDamage(OpenD *opend)
        : OpenDToggleModule(opend, ("NoFallDamage"), OPEN_D_MESSAGE_MOVEMENT_NO_FALL_DAMAGE, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void LocalPlayer_sendPosition_Hook_BeginCall() override
    {
        if (IsEnable())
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

            if (me->fallDistance > 2.0f)
            {
                me->fallDistance = 2.0f;
                
                mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundMovePlayerPosPacket::__ct(
                        nullptr, me->position.x, me->position.y, 0.0, me->position.z, true, true));
                listener->send(packet);
                packet->deletePacket();
            }
        }
    }
};