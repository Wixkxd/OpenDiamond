#pragma once

#include <opend/ui/OpenD.h>
#include <utils/kernel.hpp>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/packet/PlayerReadyPacket.hpp>
#include <libs/mc/client/nn/CGameNetworkManager.hpp>

#include "../../../interfaces/module/OpenDModule.h"

class MCMGStart : public OpenDModule
{
private:
    int64_t lastUpdateTime = 0;
    
public:
    MCMGStart(OpenD *opend)
        : OpenDModule(opend, "MGStart", OPEN_D_MESSAGE_MISC_MINIGAME_START, OPEN_D_TEXTURE_NULL)
    {
    }

    void Main() override
    {
        int64_t currentTime = mc::Minecraft::currentTimeMillis();
        
        if (IsActive())
        {
            {
                mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
                if (!minecraft)
                    goto END;
        
                mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
                if (!me)
                {
                    opend->getNoticeUI()->notify(
                        opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_MINIGAME_START],
                        opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_MINIGAME_START_REQUIRE_IN_WORLD],
                        6.0f);
                    goto END;
                }
        
                mc::ClientPacketListener *listener = me->packetListener;
                if (!listener)
                    goto END;
        
                nn::CGameNetworkManager *nn = nn::CGameNetworkManager::getInstance();
                if (!nn)
                    goto END;
        
                if (!nn->IsHost())
                {
                    for (int i = 0; i < nn->GetPlayerCount(); ++i)
                    {
                        mc_boost::shared_ptr<mc::Packet> packet(mc::PlayerReadyPacket::__ct(
                                nullptr, i, true));
                        listener->send(packet);
                        packet->deletePacket();
                    }
                }
                else
                {
                    kernel_write_value(0x02C7C008, 0x38600000);
                    lastUpdateTime = currentTime;
                }
            }

END:
            DisableActive();
        }

        if (lastUpdateTime != 0 && currentTime - lastUpdateTime > 1000)
        {
            kernel_write_value(0x02C7C008, 0x83A1000C);
            lastUpdateTime = 0;
        }
    }
};
