#pragma once

#include <unordered_map>

#include <libs/mc/client/app/CProfile.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;
namespace mc_boost { template <typename T> class shared_ptr; }
namespace mc { class ClientPacketListener; class DisconnectPacket; }

class MCAntiKick : public OpenDToggleModule, public MCHookEvent
{
private:
    const std::unordered_map<int, unsigned int> reasonMap;
    mc_boost::shared_ptr<mc::DisconnectPacket> ClientPacketListener_handleDisconnect_Hook_packet;

    unsigned int originXuid[4];
    bool xuidChanged = false;

    mc::CProfile::PROFILE_DETAILS *GetProfileDetails() const;
    void CaptureOriginXUID();

public:
    MCAntiKick(OpenD *opend);
    void RandomizeXUID();
    void ResetXUID();
    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;
    void Main() override;
    void ClientPacketListener_handleDisconnect_Hook_GetArg(mc::ClientPacketListener *this_, mc_boost::shared_ptr<mc::DisconnectPacket> *packet) override;
    bool ClientPacketListener_handleDisconnect_Hook_SkipReal() override;
};
