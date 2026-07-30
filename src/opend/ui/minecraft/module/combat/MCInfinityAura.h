#pragma once
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundMovePlayerPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundInteractPacket.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCInfinityAura : public OpenDToggleModule
{
    int interval = 0;
    int intervalTime = 35;

public:
    inline MCInfinityAura(OpenD *opend)
        : OpenDToggleModule(opend, ("InfinityAura"), OPEN_D_MESSAGE_COMBAT_INFINITE_AURA, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderInt("interval", &intervalTime, 0, 100);

        InsertConfig("interval", intervalTime);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        intervalTime = GetConfig("interval", 35);
    }

    inline void Main() override
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;

        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;
        
        mc::Level *level = me->level;
        if (!level)
            return;

        if (IsEnable())
        {
            interval++;
            if (interval > intervalTime)
                interval = 0;
        }

        if (IsEnable() && interval == 1)
        {
            mc::Vec3 me_pos = me->position;

            mc::ClientPacketListener *listener = me->packetListener;
            mc_boost::shared_ptr<mc::Packet> move1(mc::ServerboundMovePlayerPosPacket::__ct(
                    nullptr, me_pos.x, me_pos.y + 1, 0.0, me_pos.z, true, true));
            listener->send(move1);
            move1->deletePacket();

            for (mc_boost::shared_ptr<mc::Entity> &entity : level->entities)
            {
                mc::Vec3 entity_pos = entity->position;

                float distance = me_pos.distanceTo(entity_pos);
                if (distance > 256.0f)
                    continue;

                mc_boost::shared_ptr<mc::Packet> move1(mc::ServerboundMovePlayerPosPacket::__ct(
                        nullptr, entity_pos.x, entity_pos.y, 0.0f, entity_pos.z, true, true));
                listener->send(move1);
                move1->deletePacket();

                mc_boost::shared_ptr<mc::Packet> move2(mc::ServerboundMovePlayerPosPacket::__ct(
                        nullptr, entity_pos.x, entity_pos.y - 0.1f, 0.0f, entity_pos.z, false, false));
                listener->send(move2);
                move2->deletePacket();

                mc_boost::shared_ptr<mc::Packet> interact1(mc::ServerboundInteractPacket::__ct(
                        nullptr, entity.get()));
                listener->send(interact1);
                interact1->deletePacket();
            }
            mc_boost::shared_ptr<mc::Packet> move3(mc::ServerboundMovePlayerPosPacket::__ct(
                    nullptr, me_pos.x, me_pos.y, 0.0f, me_pos.z, true, true));
            listener->send(move3);
            move3->deletePacket();
        }
    }
};
