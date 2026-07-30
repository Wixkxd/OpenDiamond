#pragma once

#include <memory.h>
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundMovePlayerPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundInteractPacket.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCTargetStrafe : public OpenDToggleModule, public MCHookEvent
{
    float detectionRange = 10.0f;
    float strafeRange = 10.0f;
    float speed = 10.0f;

    bool stopLocalPlayer_sendPosition = false;

public:
    inline MCTargetStrafe(OpenD *opend)
        : OpenDToggleModule(opend, ("TargetStrafe"), OPEN_D_MESSAGE_COMBAT_TARGET_STRAFE, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_TARGET_STRAFE_DETECTION_RANGE], &detectionRange, 0.0f, 100.0f);
        GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_TARGET_STRAFE_STRAFE_RANGE], &strafeRange, 0.0f, 100.0f);
        GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_TARGET_STRAFE_SPEED], &speed, 0.0f, 100.0f);

        InsertConfig("detection_range", detectionRange);
        InsertConfig("strafe_range", strafeRange);
        InsertConfig("speed", speed);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        detectionRange = GetConfig("detection_range", 10.0f);
        strafeRange = GetConfig("strafe_range", 10.0f);
        speed = GetConfig("speed", 10.0f);
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            if (mc::Minecraft::GetInstance() == nullptr)
                return;
            else if (!mc::Minecraft::GetInstance()->thePlayer)
                return;

            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = mc::Minecraft::GetInstance()->thePlayer;
            mc::Level *level = me->level;
            mc::ClientPacketListener *listener = me->packetListener;

            if (!level)
                return;

            auto target = me->getClosestEntity(level->players, detectionRange);
            static float angle = 0.0f;

            stopLocalPlayer_sendPosition = true;

            if (!target)
            {
                stopLocalPlayer_sendPosition = false;
                return;
            }

            float radian = angle * (M_PI / 180.0f);
            float newX = target->position.x + strafeRange * std::cos(radian);
            float newY = target->position.z + strafeRange * std::sin(radian);

            static int count = 0;

            if (count > 10)
            {
                mc_boost::shared_ptr<mc::Packet> move1(mc::ServerboundMovePlayerPosPacket::__ct(
                        nullptr, target->position.x, target->position.y + 1.0, 0.0, target->position.z, true, true));
                listener->send(move1);
                move1->deletePacket();

                mc_boost::shared_ptr<mc::Packet> move2(mc::ServerboundMovePlayerPosPacket::__ct(
                        nullptr, target->position.x, target->position.y, 0.0, target->position.z, false, false));
                listener->send(move2);
                move2->deletePacket();

                mc_boost::shared_ptr<mc::Packet> interact1(mc::ServerboundInteractPacket::__ct(
                        nullptr, target.get()));
                listener->send(interact1);
                interact1->deletePacket();
                count = 0;
            }
            count++;

            mc_boost::shared_ptr<mc::Packet> move3(mc::ServerboundMovePlayerPosPacket::__ct(
                    nullptr, newX, target->position.y, 0.0f, newY, false, false));
            listener->send(move3);
            move3->deletePacket();

            angle += speed;
        }
        else
            stopLocalPlayer_sendPosition = false;
    }

    inline bool LocalPlayer_sendPosition_Hook_SkipReal() override
    {
        return stopLocalPlayer_sendPosition;
    }
};
