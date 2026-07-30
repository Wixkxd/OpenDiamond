#pragma once

#include <libs/mc/mc.h>
#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCAntiCrashTP : public OpenDToggleModule, public MCHookEvent
{
private:
public:
    MCAntiCrashTP(OpenD *opend)
        : OpenDToggleModule(opend, ("AntiCrashTP"), OPEN_D_MESSAGE_PATCH_ANTI_CRASH_TP, OPEN_D_TEXTURE_NULL)
    {
    }

    void ClientboundPlayerPositionPacket_handle_Hook_GetArg(mc::ClientboundPlayerPositionPacket *this__, mc_boost::shared_ptr<mc::ClientPacketListener> *listener) override
    {
        if (!IsEnable())
            return; 

        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;

        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;

        mc::Vec3 &pos = this__->pos; 

        if (pos.y < 0 || pos.y > 512 ||
            abs(pos.x) > 432 || abs(pos.z) > 432)
        {
            pos = me->position;

            me->fallDistance = 0.0f;
            me->boundingBox->setPos(pos);

            mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundMovePlayerPosPacket::__ct(
                nullptr, pos.x, pos.y, 0, pos.z, true, false));
            me->packetListener->send(packet);
            packet->deletePacket();

            opend->getNoticeUI()->notify(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PATCH_ANTI_CRASH_TP], opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PATCH_ANTI_CRASH_TP_NOTICE_MSG], 5.0f);
        }
    }
};
