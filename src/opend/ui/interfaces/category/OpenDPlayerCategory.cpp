#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "OpenDPlayerCategory.h"

#include <algorithm>
#include <mutex>
#include <regex>

#include <OpenDiamondConfig.h>

#include <utils/strUtils.h>

#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/server/MinecraftServer.hpp>
#include <libs/mc/network/packet/TeleportCommand.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>

#include "../../OpenD.h"
#include "../../minecraft/cheat/MCServerPlayerCrashPacket.h"
#include "../../minecraft/define/MCIsHostInMiniGame.h"
#include "../../minecraft/define/MCInWorldDraw.h"
#include "../../minecraft/hook/MCKickPlayerByShortIdHook.h"
#include "../../minecraft/hook/MCNQRAddConnectedPlayerHook.h"
#include "../../minecraft/hook/MCXuidBannedPatch.h"

namespace
{
    constexpr int MAX_PLAYER_CATEGORY_NETWORK_PLAYERS = 8;

    int GetSafePlayerCount(nn::NQRNetworkManager_WiiU *nnm)
    {
        if (!nnm)
            return 0;

        int count = nnm->GetPlayerCount();
        if (count < 0)
            return 0;
        return std::min(count, MAX_PLAYER_CATEGORY_NETWORK_PLAYERS);
    }

    void UCS2ToUTF8Buffer(const wchar_t *src, char *dst, size_t dstSize)
    {
        if (!dst || dstSize == 0)
            return;

        dst[0] = '\0';
        if (!src)
            return;

        size_t used = 0;
        for (int i = 0; src[i] && i < 128; i++)
        {
            wchar_t ch = src[i];
            char bytes[3];
            size_t byteCount = 0;

            if (ch <= 0x7F)
            {
                bytes[0] = static_cast<char>(ch);
                byteCount = 1;
            }
            else if (ch <= 0x7FF)
            {
                bytes[0] = static_cast<char>(0xC0 | ((ch >> 6) & 0x1F));
                bytes[1] = static_cast<char>(0x80 | (ch & 0x3F));
                byteCount = 2;
            }
            else
            {
                bytes[0] = static_cast<char>(0xE0 | ((ch >> 12) & 0x0F));
                bytes[1] = static_cast<char>(0x80 | ((ch >> 6) & 0x3F));
                bytes[2] = static_cast<char>(0x80 | (ch & 0x3F));
                byteCount = 3;
            }

            if (used + byteCount >= dstSize)
                break;

            for (size_t j = 0; j < byteCount; j++)
                dst[used++] = bytes[j];
        }
        dst[used] = '\0';
    }

    void CopyWideStringToBuffer(const wchar_t *src, wchar_t *dst, size_t dstCount)
    {
        if (!dst || dstCount == 0)
            return;

        dst[0] = L'\0';
        if (!src)
            return;

        size_t i = 0;
        for (; i + 1 < dstCount && i < 128 && src[i]; i++)
            dst[i] = src[i];
        dst[i] = L'\0';
    }
}

OpenDPlayerCategory::OpenDPlayerCategory(OpenD *opend)
    : OpenDCategory(opend, "Player", OPEN_D_MESSAGE_PLAYER, OPEN_D_TEXTURE_CATEGORY_PLAYER, {})
{
    for (auto &banPlayer : banPlayerList)
    {
        bannedPlayers += banPlayer;
        generalBanPlayerList += banPlayer;
    }
#if OPEND_EDITION >= OPEND_EDITION_PREMIUM
    for (auto &banPlayer : crashBanPlayerList) generalBanPlayerList += banPlayer;
    for (auto &banPlayer : ipBanPlayerList) generalIpBanPlayerList += banPlayer;
    for (auto &banPlayer : ipCrashBanPlayerList) generalIpBanPlayerList += banPlayer;
#endif

    MCKickPlayerByShortIdHook();
    MCNQRAddConnectedPlayerHook();
    MCXuidBannedPatch();
    MCSetPatchTmpBannedPlayerInfo(&bannedPlayers, &tmpBanPlayerList);
    MCSetPatchMetPlayerInfo(&metPlayerList);
    MCSetPatchBannedPlayerInfo(&bannedPlayers);
#if OPEND_EDITION >= OPEND_EDITION_PREMIUM
    MCSetPatchIPBannedPlayerInfo(&ipBanPlayerList);
#endif
}

OpenDPlayerCategory::~OpenDPlayerCategory()
{
}

std::string OpenDPlayerCategory::insertPlayerNameInMsg(const char *name, EOpenDMessageTable msg)
{
    return std::regex_replace(opend->getOpenDMsgTable()[msg], std::regex("\\{player\\}"), name);
}

bool OpenDPlayerCategory::playerListTable()
{
    static GHUITableFlags flags =
            GHUITableFlags_Resizable | GHUITableFlags_Reorderable | GHUITableFlags_Hideable | GHUITableFlags_BordersOuter |
            GHUITableFlags_BordersV | GHUITableFlags_NoBordersInBody | GHUITableFlags_ScrollY;

    bool result = GHUI::BeginTable("PLAYERS", OPEND_EDITION >= OPEND_EDITION_BASIC ? (OPEND_EDITION >= OPEND_EDITION_PREMIUM ? 5 : 4) : 2, flags);

    if (result)
    {
        GHUI::TableSetupColumn("NNID", GHUITableColumnFlags_WidthFixed, nnidColumnWidthSize > 0.0f ? nnidColumnWidthSize : 120.0f);
        GHUI::TableSetupColumn("Mii", GHUITableColumnFlags_WidthFixed, miiColumnWidthSize > 0.0f ? miiColumnWidthSize : 120.0f);
        if constexpr (OPEND_EDITION >= OPEND_EDITION_BASIC)
            GHUI::TableSetupColumn("PID", GHUITableColumnFlags_WidthFixed, GHUI::CalcTextSize("A").x * 8.0f);
        if constexpr (OPEND_EDITION >= OPEND_EDITION_PREMIUM)
            GHUI::TableSetupColumn("IP", GHUITableColumnFlags_WidthFixed, GHUI::CalcTextSize("255.255.255.255").x);
        if constexpr (OPEND_EDITION >= OPEND_EDITION_BASIC)
            GHUI::TableSetupColumn("XUID", GHUITableColumnFlags_WidthFixed, GHUI::CalcTextSize("A").x * 32.0f);
        GHUI::TableSetupScrollFreeze(0, 1); // Make row always visible
        GHUI::TableHeadersRow();
    }
    return result;
}

void OpenDPlayerCategory::playerListPopup(MCPlayerInfo &playerInfo, Page moderatePage)
{
    if (GHUI::BeginPopup("player_management_popup"))
    {
        OpenDPlayerCategory::playerListCommand(playerInfo);
        OpenDPlayerCategory::playerListModerate(playerInfo);
#ifdef USER_KITSUNECH
        OpenDPlayerCategory::playerListTeam(playerInfo);
#elif defined(USER_NIGAMIX)
        OpenDPlayerCategory::playerListTeam(playerInfo);
#elif OPEND_EDITION == OPEND_EDITION_DEV
        OpenDPlayerCategory::playerListTeam(playerInfo);
#endif
        OpenDPlayerCategory::playerListUnModerate(playerInfo, moderatePage);
        OpenDPlayerCategory::playerListMute(playerInfo);
        GHUI::EndPopup();
    }
}

void OpenDPlayerCategory::playerListModerate(MCPlayerInfo &playerInfo)
{
    auto msg_Moderate = opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE];

    if (!GHUI::BeginMenu(msg_Moderate))
        return;

    auto mc_server = mc::MinecraftServer::GetInstance();
    auto playerList = mc_server ? mc_server->playerList : nullptr;
    auto playerName = playerInfo.getNameString();

    MCKickPlayerByShortIdHookDisable();

    if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_KICK]))
    {
        auto player = playerInfo.getServerPlayerPtr();
        if (player)
        {
            mc_boost::shared_ptr<mc::Packet> packet(mc::DisconnectPacket::__ct(nullptr, mc::DisconnectPacket::CONNECTION_LOST));
            player->getPacketListener()->send(packet);
            packet->deletePacket();
            opend->getNoticeUI()->notify(msg_Moderate, insertPlayerNameInMsg(playerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_KICK), 6.0f, -1);
        }
    }
    if (playerList && GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_TMP_BAN]))
    {
        if (playerInfo.getNetworkPlayer())
            playerList->kickPlayerByShortId(playerInfo.getNetworkPlayer()->GetSmallId());
        bannedPlayers += playerInfo;
        tmpBanPlayerList += playerInfo;
        opend->getNoticeUI()->notify(msg_Moderate, insertPlayerNameInMsg(playerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_TMP_BAN), 6.0f, -1);
    }
    if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_BAN]))
    {
        if (playerList && playerInfo.getNetworkPlayer())
            playerList->kickPlayerByShortId(playerInfo.getNetworkPlayer()->GetSmallId());
        banPlayerList += playerInfo;
        //banPlayerList.save_back();
        bannedPlayers += playerInfo;
        generalBanPlayerList += playerInfo;
        opend->getNoticeUI()->notify(msg_Moderate, insertPlayerNameInMsg(playerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_BAN), 6.0f, -1);
    }
#if OPEND_EDITION >= OPEND_EDITION_PREMIUM
    if (playerInfo.getIP() && GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_IPBAN]))
    {
        if (playerList && playerInfo.getNetworkPlayer())
            playerList->kickPlayerByShortId(playerInfo.getNetworkPlayer()->GetSmallId());
        ipBanPlayerList += playerInfo;
        ipBanPlayerList.save_back();
        generalIpBanPlayerList += playerInfo;
        opend->getNoticeUI()->notify(msg_Moderate, insertPlayerNameInMsg(playerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_IPBAN), 6.0f, -1);
    }
#endif
    if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_FORCED_KICK]))
    {
        auto player = playerInfo.getServerPlayerPtr();
        if (player)
        {
            mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundInteractPacket::__ct(nullptr));
            player->getPacketListener()->send(packet);
            packet->deletePacket();
            opend->getNoticeUI()->notify(msg_Moderate, insertPlayerNameInMsg(playerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_FORCED_KICK), 6.0f, -1);
        }
    }
    if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_FORCED_TMP_BAN]))
    {
        auto player = playerInfo.getServerPlayerPtr();
        auto networkPlayer = playerInfo.getNetworkPlayer();
        if (player)
        {
            mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundInteractPacket::__ct(nullptr));
            player->getPacketListener()->send(packet);
            packet->deletePacket();
            if (playerList && networkPlayer)
                playerList->kickPlayerByShortId(networkPlayer->GetSmallId());
            bannedPlayers += playerInfo;
            tmpBanPlayerList += playerInfo;
            opend->getNoticeUI()->notify(msg_Moderate, insertPlayerNameInMsg(playerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_FORCED_TMP_BAN), 6.0f, -1);
        }
    }
    if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_FORCED_BAN]))
    {
        auto player = playerInfo.getServerPlayerPtr();
        auto networkPlayer = playerInfo.getNetworkPlayer();
        if (player)
        {
            mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundInteractPacket::__ct(nullptr));
            player->getPacketListener()->send(packet);
            packet->deletePacket();
            if (playerList && networkPlayer)
                playerList->kickPlayerByShortId(networkPlayer->GetSmallId());
            banPlayerList += playerInfo;
            //banPlayerList.save_back();
            bannedPlayers += playerInfo;
            generalBanPlayerList += playerInfo;
            opend->getNoticeUI()->notify(msg_Moderate, insertPlayerNameInMsg(playerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_FORCED_BAN), 6.0f, -1);
        }
    }
#if OPEND_EDITION >= OPEND_EDITION_PREMIUM
    if (playerInfo.getIP() && GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_FORCED_IPBAN]))
    {
        auto player = playerInfo.getServerPlayerPtr();
        auto networkPlayer = playerInfo.getNetworkPlayer();
        if (player)
        {
            mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundInteractPacket::__ct(nullptr));
            player->getPacketListener()->send(packet);
            packet->deletePacket();
            if (playerList && networkPlayer)
                playerList->kickPlayerByShortId(networkPlayer->GetSmallId());
            ipBanPlayerList += playerInfo;
            ipBanPlayerList.save_back();
            generalIpBanPlayerList += playerInfo;
            opend->getNoticeUI()->notify(msg_Moderate, insertPlayerNameInMsg(playerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_FORCED_IPBAN), 6.0f, -1);
        }
    }
    if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_CRASH]))
    {
        auto player = playerInfo.getServerPlayerPtr();
        if (player)
        {
            MCServerPlayerCrashPacket(player->getPacketListener());
            opend->getNoticeUI()->notify(msg_Moderate, insertPlayerNameInMsg(playerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_CRASH), 6.0f, -1);
        }
    }
    if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_CRASH_BAN]))
    {
        crashBanPlayerList += playerInfo;
        crashBanPlayerList.save_back();
        generalBanPlayerList += playerInfo;
        opend->getNoticeUI()->notify(msg_Moderate, insertPlayerNameInMsg(playerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_CRASH_BAN), 6.0f, -1);
    }
    if (playerInfo.getIP() && GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_CRASH_IPBAN]))
    {
        ipCrashBanPlayerList += playerInfo;
        ipCrashBanPlayerList.save_back();
        generalIpBanPlayerList += playerInfo;
        opend->getNoticeUI()->notify(msg_Moderate, insertPlayerNameInMsg(playerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_CRASH_IPBAN), 6.0f, -1);
    }
#endif
    MCKickPlayerByShortIdHookEnable();

    GHUI::EndMenu();
}

#if OPEND_EDITION >= OPEND_EDITION_PREMIUM

void OpenDPlayerCategory::playerListCommand(MCPlayerInfo &playerInfo)
{
    auto me = mc::Minecraft::OB_GetInstance()->thePlayer;

    if (!me)
        return;

    if (!GHUI::BeginMenu(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND]))
        return;
    if (GHUI::BeginMenu(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_ENCHANT]))
    {
        static int id = 0;
        static int level = 0;

        GHUI::InputInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_ENCHANT_ID], &id);
        GHUI::InputInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_ENCHANT_LEVEL], &level);
        if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_SEND_COMMAND]))
        {
            auto player = playerInfo.getLocalPlayerPtr();
            if (player)
            {
                mc_boost::shared_ptr<mc::Packet> packet(
                        EnchantItemCommand::preparePacket(player, id, level));
                me->packetListener->send(packet);
                packet->deletePacket();
            }
        }
        GHUI::EndMenu();
    }
    if (GHUI::BeginMenu(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_GAME_MODE]))
    {
        int mode = -1;

        if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_GAME_MODE_SURVIVAL]))
            mode = 0;
        if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_GAME_MODE_CREATIVE]))
            mode = 1;
        if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_GAME_MODE_ADVENTURE]))
            mode = 2;
        if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_GAME_MODE_SPECTATOR]))
            mode = 3;
        if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_GAME_MODE_LOBBY]))
            mode = 4;
        if (mode != -1)
        {
            mc_boost::shared_ptr<mc::Packet> packet(
                    mc::GameModeCommand::preparePacket(playerInfo.getXuid(), (char) mode));
            me->packetListener->send(packet);
            packet->deletePacket();
        }
        GHUI::EndMenu();
    }
    if (GHUI::BeginMenu(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_GIVE]))
    {
        static int id = 0;
        static int count = 0;
        static int damage = 0;

        GHUI::InputInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_GIVE_ID], &id);
        GHUI::InputInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_GIVE_COUNT], &count);
        GHUI::InputInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_GIVE_DAMAGE], &damage);
        if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_SEND_COMMAND]))
        {
            auto player = playerInfo.getLocalPlayerPtr();
            if (player)
            {
                mc_boost::shared_ptr<mc::Packet> packet(
                        GiveItemCommand::preparePacket(player, id, count, damage, L"give"));
                me->packetListener->send(packet);
                packet->deletePacket();
            }
        }
        GHUI::EndMenu();
    }
    if (GHUI::BeginMenu(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_TELEPORT]))
    {
        unsigned int *result = nullptr;
        bool isTeleportHere = false;
        auto teleportList = []() -> unsigned int * {
            nn::NQRNetworkManager_WiiU *nnm = nn::NQRNetworkManager_WiiU::getInstance_OB();
            if (nnm && nnm->GetPlayerCount() && mc::Minecraft::GetInstance()->thePlayer)
            {
                for (int i = 0; i < nnm->GetPlayerCount(); i++)
                {
                    auto networkPlayer = nnm->GetPlayerByIndex_OB(i);

                    if (!networkPlayer)
                        continue;
                    if (GHUI::MenuItem(networkPlayer->GetNetworkName()))
                        return networkPlayer->GetUID();
                }
            }
            return nullptr;
        };
        if (GHUI::BeginMenu(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_TELEPORT_TO]))
        {
            result = teleportList();

            GHUI::Separator();

            static float pos[3] = {};

            GHUI::InputFloat("X", pos);
            GHUI::InputFloat("Y", pos + 1);
            GHUI::InputFloat("Z", pos + 2);
            if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_TELEPORT_TO_THIS_POSITION]))
            {
                mc_boost::shared_ptr<mc::Packet> packet(
                        mc::TeleportCommand::preparePacket(playerInfo.getXuid(), pos[0], pos[1], pos[2]));
                me->packetListener->send(packet);
                packet->deletePacket();
            }
            GHUI::EndMenu();
        }
        if (GHUI::BeginMenu(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_TELEPORT_HERE]))
        {
            result = teleportList();
            isTeleportHere = true;
            GHUI::EndMenu();
        }
        if (result)
        {
            mc_boost::shared_ptr<mc::Packet> packet(
                    mc::TeleportCommand::preparePacket(isTeleportHere ? result : playerInfo.getXuid(), isTeleportHere ? playerInfo.getXuid() : result));
            me->packetListener->send(packet);
            packet->deletePacket();
        }
        GHUI::EndMenu();
    }
    if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_COMMAND_SET_SPAWNPOINT]))
    {
        mc_boost::shared_ptr<mc::Packet> packet(
                mc::SetSpawnpointCommand::preparePacket(playerInfo.getXuid()));
        me->packetListener->send(packet);
        packet->deletePacket();
    }
    GHUI::EndMenu();
}

#else

void OpenDPlayerCategory::playerListCommand(MCPlayerInfo &playerInfo)
{
}

#endif

void OpenDPlayerCategory::playerListTeam(MCPlayerInfo &playerInfo)
{
//    if (GHUI::BeginMenu("Team"))
//    {
//        opend->mcPlayerTeam.GetMutex().lock();
//        if (GHUI::BeginMenu("AddTeam"))
//        {
//            static char addTeamInputBuf[128] = {};
//
//            GHUI::InputText("Name", addTeamInputBuf, sizeof(addTeamInputBuf));
//            if(GHUI::Button("AddTeam")) opend->mcPlayerTeam.AddTeam(addTeamInputBuf, 0);
//            GHUI::EndMenu();
//        }
//
//        if (GHUI::BeginMenu("DeleteTeam"))
//        {
//            for(auto &name : opend->mcPlayerTeam.GetTeamNames())
//            {
//                if (GHUI::MenuItem(name.c_str()))
//                {
//                    opend->mcPlayerTeam.DeleteTeam(name);
//                }
//            }
//            GHUI::EndMenu();
//        }
//
//        if (GHUI::BeginMenu("Join"))
//        {
//            for(auto &name : opend->mcPlayerTeam.GetTeamNames())
//            {
//                if (GHUI::MenuItem(name.c_str()))
//                {
//                    opend->mcPlayerTeam.LeaveTeam(playerInfo);
//                    opend->mcPlayerTeam.JoinTeam(playerInfo, name);
//                }
//            }
//            GHUI::EndMenu();
//        }
//        if (GHUI::MenuItem("Leave"))
//        {
//            opend->mcPlayerTeam.LeaveTeam(playerInfo);
//        }
//        GHUI::EndMenu();
//        opend->mcPlayerTeam.GetMutex().unlock();
//    }
}

#if OPEND_EDITION >= OPEND_EDITION_BASIC && OPEND_EDITION != OPEND_EDITION_SAAYA

void OpenDPlayerCategory::playerListMute(MCPlayerInfo &playerInfo)
{
//    bool isEnable = false;
//
//    for (auto &p : mutePlayerList)
//        if (p == playerInfo)
//            isEnable = true;
//    if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_VC_MUTE], "", &isEnable))
//    {
//        if (isEnable)
//            mutePlayerList += playerInfo;
//        else
//            nn::NintendoVoiceChat_WiiU::AddPlayer(playerInfo.getNetworkPlayer());
//    }
//    if (isEnable)
//        nn::NintendoVoiceChat_WiiU::RemovePlayer(playerInfo.getNetworkPlayer());
//    else
//        mutePlayerList -= playerInfo;
}

#else

bool isLicenseInfoPopup = false;

void OpenDPlayerCategory::playerListMute(MCPlayerInfo &playerInfo)
{
    //GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_VC_MUTE], "", &isLicenseInfoPopup);
}

#endif

void OpenDPlayerCategory::playerListUnModerate(MCPlayerInfo &playerInfo, Page moderatePage)
{
    switch (moderatePage)
    {
    case OPEN_D_CHEAT_FORM_PAGE_TMP_BAN:
        if (GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_UN_TMP_BAN]))
        {
            tmpBanPlayerList -= playerInfo;
            bannedPlayers -= playerInfo;
        }
        break;
    case OPEN_D_CHEAT_FORM_PAGE_BAN:
    {
        if (banPlayerList == playerInfo && GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_UN_BAN]))
        {
            if (tmpBanPlayerList != playerInfo)
                bannedPlayers -= playerInfo;
            banPlayerList -= playerInfo;
            if (crashBanPlayerList != playerInfo)
                generalBanPlayerList -= playerInfo;
        }
        if (crashBanPlayerList == playerInfo && GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_UN_CRASH_BAN]))
        {
            crashBanPlayerList -= playerInfo;
            if (banPlayerList != playerInfo)
                generalBanPlayerList -= playerInfo;
        }
    }
    break;
    case OPEN_D_CHEAT_FORM_PAGE_IPBAN:
    {
        if (ipBanPlayerList == playerInfo && GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_UN_IPBAN]))
        {
            ipBanPlayerList -= playerInfo;
            if (ipCrashBanPlayerList != playerInfo)
                generalIpBanPlayerList -= playerInfo;
        }
        if (ipCrashBanPlayerList == playerInfo && GHUI::MenuItem(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE_UN_CRASH_IPBAN]))
        {
            ipCrashBanPlayerList -= playerInfo;
            if (ipBanPlayerList != playerInfo)
                generalIpBanPlayerList -= playerInfo;
        }
    }
    break;
    default:
        break;
    }
}

void OpenDPlayerCategory::PushPlayerColor(int smallId)
{
    int colId = mc::CMinecraftApp::getInstance()->GetPlayerColour(smallId);

    if (colId == 0)
        GHUI::PushStyleColor(GHUICol_Header, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_WHITE]);
    else if (colId == 1)
        GHUI::PushStyleColor(GHUICol_Header, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_GREEN]);
    else if (colId == 2)
        GHUI::PushStyleColor(GHUICol_Header, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_RED]);
    else if (colId == 3)
        GHUI::PushStyleColor(GHUICol_Header, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_BLUE]);
    else if (colId == 4)
        GHUI::PushStyleColor(GHUICol_Header, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_PINK]);
    else if (colId == 5)
        GHUI::PushStyleColor(GHUICol_Header, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_ORANGE]);
    else if (colId == 6)
        GHUI::PushStyleColor(GHUICol_Header, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_YELLOW]);
    else if (colId == 7)
        GHUI::PushStyleColor(GHUICol_Header, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_LIGHT_BLUE]);
    else
        GHUI::PushStyleColor(GHUICol_Header, opend->getOpenDStyleColors()[GHUICol_FormBg]);

    if (colId == 0)
        GHUI::PushStyleColor(GHUICol_HeaderHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_WHITE]);
    else if (colId == 1)
        GHUI::PushStyleColor(GHUICol_HeaderHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_GREEN]);
    else if (colId == 2)
        GHUI::PushStyleColor(GHUICol_HeaderHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_RED]);
    else if (colId == 3)
        GHUI::PushStyleColor(GHUICol_HeaderHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_BLUE]);
    else if (colId == 4)
        GHUI::PushStyleColor(GHUICol_HeaderHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_PINK]);
    else if (colId == 5)
        GHUI::PushStyleColor(GHUICol_HeaderHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_ORANGE]);
    else if (colId == 6)
        GHUI::PushStyleColor(GHUICol_HeaderHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_YELLOW]);
    else if (colId == 7)
        GHUI::PushStyleColor(GHUICol_HeaderHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_LIGHT_BLUE]);
    else
        GHUI::PushStyleColor(GHUICol_HeaderHovered, opend->getOpenDStyleColors()[GHUICol_FormBg]);

    if (colId == 0)
        GHUI::PushStyleColor(GHUICol_HeaderActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_WHITE]);
    else if (colId == 1)
        GHUI::PushStyleColor(GHUICol_HeaderActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_GREEN]);
    else if (colId == 2)
        GHUI::PushStyleColor(GHUICol_HeaderActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_RED]);
    else if (colId == 3)
        GHUI::PushStyleColor(GHUICol_HeaderActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_BLUE]);
    else if (colId == 4)
        GHUI::PushStyleColor(GHUICol_HeaderActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_PINK]);
    else if (colId == 5)
        GHUI::PushStyleColor(GHUICol_HeaderActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_ORANGE]);
    else if (colId == 6)
        GHUI::PushStyleColor(GHUICol_HeaderActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_YELLOW]);
    else if (colId == 7)
        GHUI::PushStyleColor(GHUICol_HeaderActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_LIGHT_BLUE]);
    else
        GHUI::PushStyleColor(GHUICol_HeaderActive, opend->getOpenDStyleColors()[GHUICol_FormBg]);
}

void OpenDPlayerCategory::PopPlayerColor()
{
    GHUI::PopStyleColor(3);
}

void OpenDPlayerCategory::playerList(Page page)
{
    if (!OpenDPlayerCategory::playerListTable())
        return;

    if (page == OPEN_D_CHEAT_FORM_PAGE_CURRENT_PLAYERS)
    {
        nn::NQRNetworkManager_WiiU *nnm = nn::NQRNetworkManager_WiiU::getInstance_OB();
        if (nnm && nnm->GetPlayerCount() && mc::Minecraft::GetInstance()->thePlayer)
        {
            // Demonstrate using clipper for large vertical lists
            GHUIListClipper clipper;
            bool openPlayerPopup = false;

            const int playerCount = GetSafePlayerCount(nnm);

            clipper.Begin(playerCount);
            while (clipper.Step())
                for (int row_n = clipper.DisplayStart; row_n < clipper.DisplayEnd; row_n++)
                {
                    bool isNull = false;

                    auto networkPlayer = nnm->GetPlayerByIndex_OB(row_n);

                    if (!networkPlayer || !networkPlayer->IsConnectionComplete())
                        isNull = true;

                    int smallId = isNull ? 0xFF : networkPlayer->GetSmallId();
                    char playerNNID[384];
                    char playerMii[384];
                    wchar_t playerNNIDW[129];
                    wchar_t playerMiiW[129];
                    unsigned int playerXuid[4] = {};
                    unsigned int playerPid = 0;

                    if (isNull)
                    {
                        snprintf(playerNNID, sizeof(playerNNID), "loading");
                        snprintf(playerMii, sizeof(playerMii), "loading");
                        playerNNIDW[0] = L'\0';
                        playerMiiW[0] = L'\0';
                    }
                    else
                    {
                        const wchar_t *networkNameW = networkPlayer->GetNetworkNameW();
                        const wchar_t *miiNameW = networkPlayer->GetMiiName();
                        CopyWideStringToBuffer(networkNameW, playerNNIDW, sizeof(playerNNIDW) / sizeof(playerNNIDW[0]));
                        CopyWideStringToBuffer(miiNameW, playerMiiW, sizeof(playerMiiW) / sizeof(playerMiiW[0]));
                        UCS2ToUTF8Buffer(playerNNIDW, playerNNID, sizeof(playerNNID));
                        UCS2ToUTF8Buffer(playerMiiW, playerMii, sizeof(playerMii));
                        auto uid = networkPlayer->GetUID();
                        if (uid)
                        {
                            for (int i = 0; i < 4; i++)
                                playerXuid[i] = uid[i];
                        }
                        playerPid = networkPlayer->pid;
                    }

                    // Display a data item
                    GHUI::PushID(row_n);
                    GHUI::TableNextRow();
                    GHUI::TableNextColumn();

                    bool selected = false;
                    float playerNNIDTextSize = GHUI::CalcTextSize(playerNNID).x;

                    if (nnidColumnWidthSize < playerNNIDTextSize)
                        nnidColumnWidthSize = playerNNIDTextSize;

                    OpenDPlayerCategory::PushPlayerColor(smallId);
                    GHUI::SetSelectableBackColor(GHUI::GetStyleColorVec4(GHUICol_Header));
                    if (GHUI::Selectable(playerNNID, &selected, GHUISelectableFlags_SpanAllColumns))
                    {
                        if (!isNull)
                        {
                            selectedPopupPlayerInfo = MCPlayerInfo(playerNNIDW, playerMiiW, playerXuid, playerPid);
                            selectedPopupPage = OPEN_D_CHEAT_FORM_PAGE_CURRENT_PLAYERS;
                            openPlayerPopup = true;
                        }
                    }
                    OpenDPlayerCategory::PopPlayerColor();
                    GHUI::SetSelectableBackColor({0.0f, 0.0f, 0.0f, 0.0f});
                    GHUI::TableNextColumn();

                    float playerMiiTextSize = GHUI::CalcTextSize(playerMii).x;

                    if (miiColumnWidthSize < playerMiiTextSize)
                        miiColumnWidthSize = playerMiiTextSize;

                    GHUI::TextUnformatted(playerMii);
                    if constexpr (OPEND_EDITION >= OPEND_EDITION_BASIC)
                    {
                        GHUI::TableNextColumn();
                        GHUI::Text("%08X", playerPid);
                    }

                    if constexpr (OPEND_EDITION >= OPEND_EDITION_PREMIUM)
                    {
                        GHUI::TableNextColumn();
                        if (!isNull)
                        {
                            MCPlayerInfo playerInfo(playerNNIDW, playerMiiW, playerXuid, playerPid);
                            auto playerIp = playerInfo.getIP();
                            if (playerIp)
                                GHUI::Text("%i.%i.%i.%i", (playerIp >> 24) & 0xFF, (playerIp >> 16) & 0xFF, (playerIp >> 8) & 0xFF, playerIp & 0xFF);
                        }
                    }

                    if constexpr (OPEND_EDITION >= OPEND_EDITION_BASIC)
                    {
                        GHUI::TableNextColumn();
                        if (!isNull)
                            GHUI::Text("%08X%08X%08X%08X", playerXuid[0], playerXuid[1], playerXuid[2], playerXuid[3]);
                    }

                    GHUI::PopID();
                }

            if (openPlayerPopup)
                GHUI::OpenPopup("player_management_popup");
            playerListPopup(selectedPopupPlayerInfo, selectedPopupPage);
        }
    }
    else
    {
        MCPlayerInfoList &playerInfoList = page == OPEN_D_CHEAT_FORM_PAGE_MET_PLAYERS ? metPlayerList : page == OPEN_D_CHEAT_FORM_PAGE_TMP_BAN ? tmpBanPlayerList
                                                                                                : page == OPEN_D_CHEAT_FORM_PAGE_BAN           ? generalBanPlayerList
                                                                                                : page == OPEN_D_CHEAT_FORM_PAGE_IPBAN         ? generalIpBanPlayerList
                                                                                                                                               : metPlayerList;
        GHUIListClipper clipper;

        clipper.Begin(playerInfoList.size());
        while (clipper.Step())
            for (int row_n = clipper.DisplayStart; row_n < clipper.DisplayEnd; row_n++)
            {
                auto playerInfo = playerInfoList[row_n];
                bool selected = false;
                std::string playerNNID = playerInfo.getNameString();
                float playerNNIDTextSize = GHUI::CalcTextSize(playerNNID.c_str()).x;
                std::string playerMii = playerInfo.getMiiName();
                float playerMiiTextSize = GHUI::CalcTextSize(playerMii.c_str()).x;

                if (nnidColumnWidthSize < playerNNIDTextSize)
                    nnidColumnWidthSize = playerNNIDTextSize;
                if (miiColumnWidthSize < playerMiiTextSize)
                    miiColumnWidthSize = playerMiiTextSize;

                GHUI::PushID(row_n);
                GHUI::TableNextRow();
                GHUI::TableNextColumn();
                if (GHUI::Selectable(playerNNID.c_str(), &selected, GHUISelectableFlags_SpanAllColumns))
                    GHUI::OpenPopup("player_management_popup");
                OpenDPlayerCategory::playerListPopup(playerInfo, page);
                GHUI::TableNextColumn();
                GHUI::TextUnformatted(playerMii.c_str());
                if constexpr (OPEND_EDITION >= OPEND_EDITION_BASIC)
                {
                    GHUI::TableNextColumn();
                    GHUI::Text("%08X", playerInfo.getPid());
                }

                if constexpr (OPEND_EDITION >= OPEND_EDITION_PREMIUM)
                {
                    GHUI::TableNextColumn();

                    auto playerIp = playerInfo.getIP();

                    if (playerIp)
                        GHUI::Text("%i.%i.%i.%i", (playerIp >> 24) & 0xFF, (playerIp >> 16) & 0xFF, (playerIp >> 8) & 0xFF, playerIp & 0xFF);
                }

                if constexpr (OPEND_EDITION >= OPEND_EDITION_BASIC)
                {
                    GHUI::TableNextColumn();
                    GHUI::Text("%08X%08X%08X%08X", playerInfo.getXuid()[0], playerInfo.getXuid()[1], playerInfo.getXuid()[2], playerInfo.getXuid()[3]);
                }
                GHUI::PopID();
            }
    }

    GHUI::EndTable();
}

void OpenDPlayerCategory::CategoryBackground()
{
    MCDrainPatchMetPlayerInfo();

    nn::NQRNetworkManager_WiiU *nnm = nn::NQRNetworkManager_WiiU::getInstance_OB();

    if (nnm && GetSafePlayerCount(nnm) && mc::Minecraft::GetInstance()->thePlayer)
    {
#if OPEND_EDITION >= OPEND_EDITION_PREMIUM
        if (crashBanPlayerList.size() == 0 && ipCrashBanPlayerList.size() == 0)
            return;

        const int playerCount = GetSafePlayerCount(nnm);
        for (int i = 0; i < playerCount; i++)
        {
            auto networkPlayer = nnm->GetPlayerByIndex_OB(i);
            bool isTarget = false;

            if (!networkPlayer)
                continue;

            MCPlayerInfo playerInfo = networkPlayer;
            auto player = playerInfo.getServerPlayer();
            bool isMatchIp = false;

            if (!player)
                continue;
            for (auto &p : crashBanPlayerList)
            {
                if (p == networkPlayer)
                    isTarget = true;
            }
            for (auto &p : ipCrashBanPlayerList)
            {
                if (p == networkPlayer)
                    isTarget = true;
            }
            if (!isTarget)
            {
                for (auto &ipCrashedPlayer : ipCrashBanPlayerList)
                {
                    if (ipCrashedPlayer.getIP() && ipCrashedPlayer.getIP() == playerInfo.getIP())
                        isMatchIp = true;
                }
                if (!isMatchIp)
                    continue;
            }

            if (crashedPlayers == networkPlayer)
                continue;

            std::string networkPlayerName = playerInfo.getNameString();

            MCServerPlayerCrashPacket(player->getPacketListener());

            if (!isMatchIp)
                opend->getNoticeUI()->notify(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE], insertPlayerNameInMsg(networkPlayerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_CRASH_BAN_AUTO), 6.0f, -1);
            else
                opend->getNoticeUI()->notify(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_PLAYER_MODERATE], insertPlayerNameInMsg(networkPlayerName.c_str(), OPEN_D_MESSAGE_PLAYER_MODERATE_NOTICE_CRASH_IPBAN_AUTO), 6.0f, -1);
            crashedPlayers += networkPlayer;
        }
        for (auto itr = crashedPlayers.begin(); itr != crashedPlayers.end();)
        {
            if (!itr->getServerPlayer())
                itr = crashedPlayers.erase(itr);
            else
                ++itr;
        }
#endif
    }
    else
    {
        for (auto &p : tmpBanPlayerList)
        {
            banPlayerList -= p.getPid();
        }
        tmpBanPlayerList.clear();
    }

#if !(OPEND_EDITION >= OPEND_EDITION_BASIC && OPEND_EDITION != OPEND_EDITION_SAAYA)
    if (isLicenseInfoPopup)
    {
        GHUI::Begin("ライセンス情報", "LICENSE_INFO_POPUP", NULL, GHUIFormFlags_NoMinimization);
        GHUI::Text("この機能はベーシックエディションの機能です。");
        GHUI::Text("無料版では使用できません。");
        if (GHUI::Button("OK", {GHUI::GetCurrentForm()->Size.x - GHUI::GetStyle().FormPadding.x * 2, 0}))
            isLicenseInfoPopup = false;
        GHUI::End();
    }
#endif
}

void OpenDPlayerCategory::CategoryForeground()
{
    GHDrawList *drawList = GHUI::GetFormDrawList();
    const GHVec2 backgroundPos1 = {20.0f, 20.0f};
    const GHVec2 backgroundPos2 = {1140.0f, 700.0f};
    GHVec4 bgColor = opend->getOpenDStyleColors()[GHUICol_FormBg];
    bgColor.w = 0.6f; // 半透明にする
    const GHU32 backgroundColor = GHColor(bgColor);
    const float backgroundRounding = 10.0f;
    const float startCursorPosX = 20.0f;
    const float startCursorY1 = 40.0f;

    drawList->AddRectFilled(backgroundPos1, backgroundPos2, backgroundColor, backgroundRounding);

    GHUI::SetCursorPos({startCursorPosX, startCursorY1});
    GHUI::BeginChild("Player", GHVec2(backgroundPos2.x - backgroundPos1.x - 20.0f, backgroundPos2.y - backgroundPos1.y - 40.0f), GHUIChildFlags_None, GHUIFormFlags_HorizontalScrollbar | GHUIFormFlags_NoNavFocus);

    GHUI::SameLine();
    playerList(OPEN_D_CHEAT_FORM_PAGE_CURRENT_PLAYERS);

    GHUI::EndChild();
}

#endif // MICRO_DIAMOND_ENABLED
