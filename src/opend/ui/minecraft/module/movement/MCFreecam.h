#pragma once

#include <mutex>
#include <utils/kernel.hpp>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/clientbound/ClientboundAddPlayerPacket.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class MCFreecam : public OpenDToggleModule, public MCHookEvent
{
    mc_boost::shared_ptr<mc::Player> fakePlayer;
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> old_me;
    bool stopLocalPlayer_sendPosition = false;

public:
    MCFreecam(OpenD *parent)
        : OpenDToggleModule(parent, ("Freecam"), OPEN_D_MESSAGE_MOVEMENT_FREECAM, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();

        if (!minecraft)
            return;

        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;

        if (!me)
        {
            fakePlayer = nullptr;
            return;
        }

        mc::Level *level = me->level;

        if (!level)
            return;

        if (IsActive() || old_me.get() != me.get())
        {
            if (IsEnable())
            {
                unsigned int uid[4] = {0xFA9EFA9E, 0xFA9EFA9E, 0xFA9EFA9E, 0xFA9EFA9E};

                kernel_write_value(0x0299B9CC, 0x4E800020);
                me->packetListener->handleAddPlayer(mc::ClientboundAddPlayerPacket::__ct(nullptr, me.get(), uid, uid, 0, 0, 0, 0, 0, 0));
                kernel_write_value(0x0299B9CC, 0x7C0802A6);

                for (auto &player : level->players)
                {
                    if (player->firstUid.uid[4])
                        continue;
                    fakePlayer = player.get();
                    fakePlayer->moveTo(me->position.x, me->position.y, me->position.z, me->yaw, me->pitch);
                    fakePlayer->yaw = me->yaw;
                    fakePlayer->pitch = me->pitch;
                    fakePlayer->yaw_old = me->yaw;
                    fakePlayer->pitch_old = me->pitch;
                    fakePlayer->setCustomCape(me->customCapeId);
                    fakePlayer->setCustomSkin(me->customSkinId);
                }

                stopLocalPlayer_sendPosition = true;
                old_me = me;
            }
            else if(fakePlayer)
            {
                me->moveTo(fakePlayer->position.x, fakePlayer->position.y, fakePlayer->position.z, fakePlayer->yaw, fakePlayer->pitch);
                me->GetLevel()->removeEntity(fakePlayer.get());
                fakePlayer = nullptr;

                stopLocalPlayer_sendPosition = false;
            }
        }

        if (IsEnable())
        {
            me->noClip = true;
            me->abilities.isFlying = true;
            me->abilities.isEnableFly = true;
        }
        else if (IsActive())
        {
            me->noClip = false;
            me->abilities.isFlying = false;
            if (!me->abilities.isInvulnerable)
                me->abilities.isEnableFly = false;
        }

        DisableActive();
    }

    inline bool LocalPlayer_sendPosition_Hook_SkipReal() override
    {
        return stopLocalPlayer_sendPosition;
    }

    inline void ServerboundMovePlayerPacket_Pos__ct_Hook_GetResult(mc::ServerboundMovePlayerPosPacket *&this__) override
    {
        std::mutex mtx;

        mtx.lock();

        if(IsEnable() && fakePlayer)
        {
            this__->x = fakePlayer->position.x;
            this__->y = fakePlayer->position.y;
            this__->z = fakePlayer->position.z;
        }
        mtx.unlock();
    }
};