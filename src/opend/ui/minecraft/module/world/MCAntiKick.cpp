#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCAntiKick.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/client/app/CProfile.hpp>
#include <libs/mc/network/packet/DisconnectPacket.hpp>
#include <libs/mc/resources/StringID.hpp>
// #include <libs/mc/resources/L10N.hpp>
#include <opend/ui/OpenD.h>

#include <random>

#define NOTIF_DISPLAY_TIME 5.0f

MCAntiKick::MCAntiKick(OpenD *opend)
    : OpenDToggleModule(opend, ("AntiKick"), OPEN_D_MESSAGE_WORLD_ANTI_KICK, OPEN_D_TEXTURE_NULL)
    , reasonMap{
        {mc::DisconnectPacket::CONNECTION_LOST,      mc::StringID::CONNECTION_LOST},
        {mc::DisconnectPacket::HOST_LEFT,            mc::StringID::THE_HOST_HAS_EXITED_GAME},
        {mc::DisconnectPacket::KICKED_FOR_FLYING,    mc::StringID::YOU_WERE_KICKED_FROM_GAME_FOR_FLYING},
        {mc::DisconnectPacket::KICKED_FROM_THE_GAME, mc::StringID::YOU_WERE_KICKED_FROM_GAME},
        {mc::DisconnectPacket::SERVER_IS_FULL,       mc::StringID::THE_SERVER_IS_FULL},
        {mc::DisconnectPacket::OLDER_VERSION,        mc::StringID::YOU_CANNOT_JOIN_THIS_GAME_AS_PLAYER_YOU_AN_OLDER},
        {mc::DisconnectPacket::NEWER_VERSION,        mc::StringID::YOU_CANNOT_JOIN_THIS_GAME_AS_PLAYER_YOU},
        {mc::DisconnectPacket::CONTENT_PRIVILEGE_TOO_LOW, mc::StringID::YOU_ARE_NOT_ALLOWED_TO_CREATE_JOIN_THIS},
        {mc::DisconnectPacket::TOO_RESTRICTIVE, mc::StringID::YOU_ARE_NOT_ALLOWED_TO_JOIN_THIS_GAME_YOUR_IS_TOO_RESTRICTIVE_PLEASE},
        {mc::DisconnectPacket::NOT_FRIENDS_WITH_ANYONE, mc::StringID::YOU_CANNOT_JOIN_THIS_GAME_AS_YOU_ARE},
        {mc::DisconnectPacket::PREVIOUSLY_KICKED,    mc::StringID::YOU_CANNOT_JOIN_THIS_GAME_AS_YOU_HAVE},
        {mc::DisconnectPacket::FRIENDS_OF_FRIENDS,   mc::StringID::YOU_CANNOT_JOIN_THIS_GAME_BECAUSE_IT_HAS},
        {mc::DisconnectPacket::MII_ALREADY_SELECTED, mc::StringID::THE_MII_YOU_HAVE_SELECTED_IS_ALREADY_BEING},
        {mc::DisconnectPacket::NO_GAME_FOUND,        mc::StringID::NO_SUITABLE_GAME_CAN_BE_FOUND_TO_JOIN}}
{
    CaptureOriginXUID();
}

namespace
{
bool IsProfileAddressValid(const void *ptr)
{
    uintptr_t address = reinterpret_cast<uintptr_t>(ptr);
    return address >= 0x10000000 && address < 0x20000000;
}
}

mc::CProfile::PROFILE_DETAILS *MCAntiKick::GetProfileDetails() const
{
    mc::CProfile *profile = *(mc::CProfile **) 0x109CED18_IA; // mc::CProfile::getInstance()のとはまた別のインスタンス
    if (!IsProfileAddressValid(profile))
        return nullptr;

    mc::CProfile::PROFILE_DETAILS *details = profile->getProfileDetails();
    if (!IsProfileAddressValid(details))
        return nullptr;

    return details;
}

void MCAntiKick::CaptureOriginXUID()
{
    mc::CProfile::PROFILE_DETAILS *profile = GetProfileDetails();
    if (profile)
    {
        unsigned int *currentXuid = profile->getXuid();
        for (int i = 0; i < 4; i++)
            originXuid[i] = currentXuid[i];
    }
}

void MCAntiKick::RandomizeXUID()
{
    mc::CProfile::PROFILE_DETAILS *profile = GetProfileDetails();
    if (!profile)
        return;

    if (!xuidChanged)
        CaptureOriginXUID();
    
    unsigned int randomXuid[4];
    for (int i = 0; i < 4; i++)
        randomXuid[i] = static_cast<unsigned int>(rand()) | (static_cast<unsigned int>(rand()) << 16);
    profile->setXuid(randomXuid);
    xuidChanged = true;

    opend->getNoticeUI()->notify(
        opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_ANTI_KICK],
        "XUID has been randomized.",
        NOTIF_DISPLAY_TIME);
}

void MCAntiKick::ResetXUID()
{
    if (!xuidChanged)
        return;
    
    mc::CProfile::PROFILE_DETAILS *profile = GetProfileDetails();
    if (!profile)
        return;
    
    profile->setXuid(originXuid);
    xuidChanged = false;
    
    opend->getNoticeUI()->notify(
        opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_ANTI_KICK],
        "XUID has been reset.",
        NOTIF_DISPLAY_TIME);
}

void MCAntiKick::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();

#if OPEND_EDITION == OPEND_EDITION_DEV // TODO: 多言語対応して一般公開
    GHUI::BeginDisabled(!IsEnable());
        if (GHUI::Button("Randomize XUID"))
            RandomizeXUID();
        GHUI::BeginDisabled(!xuidChanged);
            if (GHUI::Button("Reset XUID", {-FLT_MIN, 0}))
                ResetXUID();
        GHUI::EndDisabled();
    GHUI::EndDisabled();
#endif
}

void MCAntiKick::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);
}

void MCAntiKick::Main()
{
    if (IsActive())
    {
        if (!IsEnable())
            ResetXUID();
    }
    DisableActive();
}

void MCAntiKick::ClientPacketListener_handleDisconnect_Hook_GetArg(
    mc::ClientPacketListener *this_, mc_boost::shared_ptr<mc::DisconnectPacket>* packet)
{
    if(!IsEnable())
        return;
    
    ClientPacketListener_handleDisconnect_Hook_packet = *packet;
}

bool MCAntiKick::ClientPacketListener_handleDisconnect_Hook_SkipReal()
{
    bool shouldSkipFunc = false;

    if(!IsEnable())
        return shouldSkipFunc;

    const bool isInWorld = mc::Minecraft::GetInstance()->thePlayer.get() != nullptr;
    if (!isInWorld)
        return shouldSkipFunc;
    
    const mc::DisconnectPacket::eDisconnectReason &reason =
        ClientPacketListener_handleDisconnect_Hook_packet->reason;

    if (auto it = reasonMap.find(reason); it != reasonMap.end())
    {
#if 0 /* TODO: はみ出る 通知改良してこれに置き換える*/
        opend->getNoticeUI()->notify(
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_ANTI_KICK],
            std::format("{}\n{}: {}",
                opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_ANTI_KICK_MSG],
                opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_ANTI_KICK_REASON],
                UCS2ToUTF8(L10N::GetString(it->second))),
            NOTIF_DISPLAY_TIME);
#else
        opend->getNoticeUI()->notify(
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_ANTI_KICK],
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_ANTI_KICK_MSG],
            NOTIF_DISPLAY_TIME);
        shouldSkipFunc |= true;
#endif
    }

    return shouldSkipFunc;
}

#endif // MICRO_DIAMOND_ENABLED
