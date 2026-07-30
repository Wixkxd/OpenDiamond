#pragma once

#include <memory.h>

#include <OpenDiamondConfig.h>
#include <utils/InstanceAddress.h>
#include <utils/kernel.hpp>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundUseItemPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundPlayerActionPacket.hpp>

#include "../../../ghui/ghui.h"
#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCFastBow : public OpenDToggleModule
{
    int interval = 5;
    int volume = 1;
    int tmp = 0;

public:
    inline MCFastBow(OpenD *opend)
        : OpenDToggleModule(opend, ("FastBow"), OPEN_D_MESSAGE_COMBAT_FAST_BOW, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderInt("interval", &interval, 0, 10);
        GHUI::SliderInt("volume", &volume, 1, 99);

        InsertConfig("interval", interval);
        InsertConfig("volume", volume);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        interval = GetConfig("interval", 5);
        volume = GetConfig("volume", 1);
    }

    inline void Main() override
    {
        if (IsEnable() && tmp > interval)
        {
            if (mc::Minecraft::GetInstance() == nullptr)
                return;
            else if (!mc::Minecraft::GetInstance()->thePlayer)
                return;

            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = mc::Minecraft::GetInstance()->thePlayer;
            mc::ClientPacketListener *listener = me->packetListener;

            if (me->handHoldItem->getItemId() == 261 && me->duration != 0)
                for (int i = 0; i < volume; i++)
                {
                    mc_boost::shared_ptr<mc::Packet> useitem(mc::ServerboundUseItemPacket::__ct(nullptr, 0));
                    listener->send(useitem);
                    useitem->deletePacket();

                    mc_boost::shared_ptr<mc::Packet> action(mc::ServerboundPlayerActionPacket::__ct(nullptr, mc::ServerboundPlayerActionPacket::Action::releaseItem, me->getBlockPos(), mc::Direction::UP, 0));
                    listener->send(action);
                    action->deletePacket();
                }
            tmp = 0;
        }
        tmp++;
    }
};
