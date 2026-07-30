#include "MCChatPacketHandlePatch.h"

#include <libs/hook/ReplaceFunc.hpp>
#include <libs/mc/entity/player/ServerPlayer.hpp>
#include <libs/mc/world/level/ServerLevel.hpp>
#include <libs/mc/network/server/MinecraftServer.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/listener/ServerGamePacketListenerImpl.hpp>
#include <libs/mc/network/packet/clientbound/ClientboundChatPacket.hpp>

#include <mutex>

#include <utils/logger.h>
#include <utils/strUtils.h>

#include "OpenDiamondConfig.h"

#include "../MCPlayerInfo.h"

namespace mc_patch
{

    hook::ReplaceFunc<void, mc::ServerGamePacketListenerImpl *, mc_boost::shared_ptr<mc::ClientboundChatPacket>> ServerGamePacketListenerImpl_handleChatObj;

#ifndef CHEAT_EXTERMINATION_ADVERTISEMENT_ENABLED

    std::deque<std::wstring> *sendChatQueue = nullptr;
    std::mutex sendChatQueueMtx;

    void ServerGamePacketListenerImpl_handleChat(mc::ServerGamePacketListenerImpl *listener, mc_boost::shared_ptr<mc::ClientboundChatPacket> packet)
    {
        if (!listener || !listener->player || !packet || packet->str_v.size() == 0 || !sendChatQueue)
        {
            return;
        }

        std::wstring msg;
        auto t = listener->player->createDisplayName();
        if (!t)
        {
            return;
        }

        msg += L'<';
        for (int i = 0; t->c_str()[i]; i++)
        {
            msg += t->c_str()[i];
        }
        msg += L'>';
        msg += L' ';
        for (int i = 0; (*packet->str_v.begin()).c_str()[i]; i++)
        {
            msg += (*packet->str_v.begin()).c_str()[i];
        }

        {
            std::lock_guard<std::mutex> lock(sendChatQueueMtx);
            sendChatQueue->emplace_back(std::move(msg));
        }

        delete t;
    }

#else

    void ServerGamePacketListenerImpl_handleChat(mc::ServerGamePacketListenerImpl *listener, mc_boost::shared_ptr<mc::ClientboundChatPacket> packet)
    {
        if (!listener || !listener->player || !packet || packet->str_v.size() == 0)
        {
            return;
        }

        mc::MinecraftServer *minecraftServer = mc::MinecraftServer::GetInstance();
        if (!minecraftServer)
            return;
        mc::ServerLevel *serverLevel = minecraftServer->getLevel(0);
        if (!serverLevel)
            return;

        std::wstring msg;
        auto t = listener->player->createDisplayName();
        if (!t)
        {
            return;
        }

        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (minecraft && minecraft->thePlayer &&
            MCPlayerInfo(listener->player->firstUid.uid).getPid() != MCPlayerInfo(minecraft->thePlayer->firstUid.uid).getPid())
        {
            msg += L'<';
            msg.append(t->c_str());
            msg += L'>';
            msg += L' ';
        }

        delete t;

        msg.append((*packet->str_v.begin()).c_str());

        mc_boost::shared_ptr<mc::Packet> p(mc::ClientboundChatPacket::__ct(nullptr, msg.c_str(), mc::ClientboundChatPacket::EChatPacketMessage::unk_0, 0));
        for (mc_boost::shared_ptr<mc::Player> player : serverLevel->players)
        {
            if (player && player.get() && ((mc::ServerPlayer *)player.get())->packetListener)
            {
                ((mc::ServerPlayer *)player.get())->packetListener->send(p);
            }
        }
        p->deletePacket();
    }

#endif

    hook::ReplaceFunc<void, mc::ClientPacketListener *, mc_boost::shared_ptr<mc::ClientboundChatPacket>> ClientPacketListener_handleChatObj;

    std::deque<std::string> *handleChatMsgs = nullptr;
    unsigned int handleChatMsgLimit = 0x100;

    void ClientPacketListener_handleChat(mc::ClientPacketListener *listener, mc_boost::shared_ptr<mc::ClientboundChatPacket> packet)
    {
        if (handleChatMsgs && packet && packet->str_v.size() > 0)
        {
            const auto& firstMsg = *packet->str_v.begin();
            if (firstMsg.size() > 0 && firstMsg.c_str()[0] == L'<')
            {
                std::string msg;

                if(firstMsg.size() <= 8)
                {
                    msg = UCS2ToUTF8(firstMsg.c_str()) + "       ";
                }
                else
                {
                    msg = UCS2ToUTF8(firstMsg.c_str());
                }
                handleChatMsgs->push_back(std::move(msg));
                if (handleChatMsgs->size() > handleChatMsgLimit)
                    handleChatMsgs->pop_front();
            }
        }
        ClientPacketListener_handleChatObj.real(listener, packet);
    }

}

void MCChatPacketHandlePatchInit()
{
    mc_patch::ServerGamePacketListenerImpl_handleChatObj.init();
    mc_patch::ClientPacketListener_handleChatObj.init();
    delete mc_patch::sendChatQueue;
    delete mc_patch::handleChatMsgs;
    mc_patch::sendChatQueue = new std::deque<std::wstring>;
    mc_patch::handleChatMsgs = new std::deque<std::string>;
}

void MCChatPacketHandlePatchShutdown()
{
    mc_patch::ServerGamePacketListenerImpl_handleChatObj.restore();
    mc_patch::ClientPacketListener_handleChatObj.restore();
    delete mc_patch::sendChatQueue;
    mc_patch::sendChatQueue = nullptr;
    delete mc_patch::handleChatMsgs;
    mc_patch::handleChatMsgs = nullptr;
}

void MCChatPacketHandlePatch(bool enable)
{
    if (enable)
    {
        mc_patch::ServerGamePacketListenerImpl_handleChatObj.replace(0x032E68A4, mc_patch::ServerGamePacketListenerImpl_handleChat);
        mc_patch::ClientPacketListener_handleChatObj.replace(0x03054C08, mc_patch::ClientPacketListener_handleChat);
    }
    else
    {
        mc_patch::ServerGamePacketListenerImpl_handleChatObj.restore();
        mc_patch::ClientPacketListener_handleChatObj.restore();
    }
}

void MCChatPacketHandleUpdate()
{
    std::lock_guard<std::mutex> lock(mc_patch::sendChatQueueMtx);

    mc::MinecraftServer *minecraftServer = mc::MinecraftServer::GetInstance();
    if (!minecraftServer)
        return;
    mc::ServerLevel *serverLevel = minecraftServer->getLevel(0);
    if (!serverLevel)
        return;
    
    if (mc_patch::sendChatQueue && !mc_patch::sendChatQueue->empty())
    {
        for (auto &msg : *mc_patch::sendChatQueue)
        {
            std::string str = UCS2ToUTF8(msg.c_str());
            //std::wstring dmTargetPlayerName;
            //size_t dmTargetPlayerNamePos = str.find("dm@<");
            //if (dmTargetPlayerNamePos != std::string::npos) {
            //    size_t endPos = str.find(">", dmTargetPlayerNamePos);
            //    if (endPos != std::string::npos) {
            //        dmTargetPlayerName = UTF8ToUCS2(str.substr(dmTargetPlayerNamePos + 4, endPos - (dmTargetPlayerNamePos + 4)).c_str());
            //        str.erase(dmTargetPlayerNamePos, endPos - dmTargetPlayerNamePos + 1);
            //    }
            //}

            mc_boost::shared_ptr<mc::Packet> p(mc::ClientboundChatPacket::__ct(nullptr, UTF8ToUCS2(str.c_str()).c_str(), mc::ClientboundChatPacket::EChatPacketMessage::unk_0, 0));
            for (mc_boost::shared_ptr<mc::Player> player : serverLevel->players)
            {
                if (player && player.get() && ((mc::ServerPlayer *)player.get())->packetListener)
                {
                    //if (dmTargetPlayerName.empty() || UCS2ToUTF8(player->name.c_str()) == UCS2ToUTF8(dmTargetPlayerName.c_str()))
                    {
                        ((mc::ServerPlayer *)player.get())->packetListener->send(p);
                    }
                }
            }
            p->deletePacket();
        }
        mc_patch::sendChatQueue->clear();
    }
}

std::deque<std::string> &MCChatPacketHandlePatchGetMsgs()
{
    return *mc_patch::handleChatMsgs;
}

void MCChatPacketHandlePatchSetMsgLimit(unsigned int msgLimit)
{
    mc_patch::handleChatMsgLimit = msgLimit;
}
