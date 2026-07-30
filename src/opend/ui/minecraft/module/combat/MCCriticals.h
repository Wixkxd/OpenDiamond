#pragma once
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundMovePlayerPacket.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCCriticals : public OpenDToggleModule, public MCHookEvent
{
public:
    MCCriticals(OpenD *opend)
        : OpenDToggleModule(opend, ("Criticals"), OPEN_D_MESSAGE_COMBAT_CRITICALS, OPEN_D_TEXTURE_NULL)
    {
    }

    void MultiPlayerGameMode_attack_Hook_GetArg(mc::MultiPlayerGameMode *this_, mc_boost::shared_ptr<mc::Player> arg1, mc_boost::shared_ptr<mc::Entity> arg2) override
    {
        if (!IsEnable())
            return;
        
        auto player = mc::Minecraft::GetInstance()->thePlayer;

        if (player.get() != arg1.get()) // 多分必要ない
            return;
        
        // Uses thread storage
        mc::Vec3 *pos = player->getPos(0.0f);

        mc::Packet *packets[] = {
            mc::ServerboundMovePlayerPosPacket::__ct(
                nullptr, pos->x, pos->y + 1.0, 0.0, pos->z, true, true),
            mc::ServerboundMovePlayerPosPacket::__ct(
                nullptr, pos->x, pos->y, 0.0, pos->z, false, false)
        };
        
        for (mc::Packet *packet : packets)
        {
            mc_boost::shared_ptr<mc::Packet> boost_packet(packet);
            player->packetListener->send(boost_packet);
            boost_packet->deletePacket();
        }
    }
};
