#pragma once

#include <cstdint>
#include "../../internal/ghs/VTable.hpp"
#include "../../internal/boost/shared_ptr.hpp"
#include "../../network/listener/ServerGamePacketListener.hpp"
#include "../../network/packet/Packet.hpp"

namespace mc
{

class ServerPlayer;
class MinecraftServer;
class ServerGamePacketListenerImpl;
class Connection;

class ServerGamePacketListenerImpl : public ServerGamePacketListener
{
public:
	unsigned int connection;
	unsigned int field_0xC;
	unsigned int field_0x10;
	unsigned int field_0x14;
	unsigned int field_0x18;
	unsigned int field_0x1C;
	unsigned int field_0x20;
	unsigned int field_0x24;
	unsigned int field_0x28;
	unsigned int field_0x2C;
	unsigned int field_0x30;
	unsigned int field_0x34;
	unsigned int field_0x38;
	unsigned int field_0x3C;
	unsigned int field_0x40;
	unsigned int field_0x44;
	unsigned int field_0x48;
	unsigned int field_0x4C;
	unsigned int field_0x50;
	unsigned int field_0x54;
	unsigned int field_0x58;
	unsigned int field_0x5C;
	unsigned int field_0x60;
	unsigned int field_0x64;
	MinecraftServer *server;
	mc_boost::shared_ptr<ServerPlayer> player;
	unsigned int field_0x74;
	unsigned int field_0x78;
	unsigned int field_0x7C;
	unsigned int field_0x80;
	unsigned int field_0x84;
	unsigned int field_0x88;
	unsigned int field_0x8C;
	unsigned int field_0x90;
	unsigned int field_0x94;
	unsigned int field_0x98;
	unsigned int field_0x9C;
	unsigned int field_0xA0;
	unsigned int field_0xA4;
	unsigned int field_0xA8;
	unsigned int field_0xAC;
	unsigned int field_0xB0;
	unsigned int field_0xB4;
	unsigned int field_0xB8;
	unsigned int field_0xBC;
	unsigned int field_0xC0;
	unsigned int field_0xC4;
	unsigned int field_0xC8;
	unsigned int field_0xCC;
	unsigned int field_0xD0;
	unsigned int field_0xD4;
	unsigned int field_0xD8;
	unsigned int field_0xDC;
	unsigned int field_0xE0;
	unsigned int field_0xE4;
	unsigned int field_0xE8;
	unsigned int field_0xEC;
	unsigned int field_0xF0;
	unsigned int field_0xF4;
	unsigned int field_0xF8;
	unsigned int field_0xFC;
	unsigned int field_0x100;
	unsigned int field_0x104;
	unsigned int field_0x108;
	unsigned int field_0x10C;
	unsigned int field_0x110;
	unsigned int field_0x114;
	unsigned int field_0x118;
	unsigned int field_0x11C;
	unsigned int field_0x120;
	unsigned int field_0x124;
	unsigned int field_0x128;
	unsigned int field_0x12C;
	unsigned int field_0x130;
	unsigned int field_0x134;
	unsigned int field_0x138;
	unsigned int field_0x13C;
	unsigned int field_0x140;
	unsigned int field_0x144;
	unsigned int field_0x148;
	unsigned int field_0x14C;
	unsigned int field_0x150;
	unsigned int field_0x154;

    void send(mc_boost::shared_ptr<Packet> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<Packet>))0x03249FB4)(this, arg1);
    }
    void send(mc_boost::shared_ptr<OB_Packet> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<OB_Packet>))0x03249FB4)(this, arg1);
    }
    void getNetworkPlayer()
    {
        ((void(*)(ServerGamePacketListenerImpl*))0x0324A68C)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ServerGamePacketListenerImpl*,bool))0x0324C4CC)(this, disposing);
    }
    void info(const mstd::wstring &arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,const mstd::wstring&))0x0324C708)(this, arg1);
    }
    void warn(const mstd::wstring &arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,const mstd::wstring&))0x0324C720)(this, arg1);
    }
    void getConsoleName()
    {
        ((void(*)(ServerGamePacketListenerImpl*))0x0324C738)(this);
    }
    void disconnect(DisconnectPacket::eDisconnectReason arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,DisconnectPacket::eDisconnectReason))0x03288878)(this, arg1);
    }
    void setShowOnMaps(bool arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,bool))0x0328C444)(this, arg1);
    }
    static ServerGamePacketListenerImpl *__ct(ServerGamePacketListenerImpl *ptr, MinecraftServer *arg2, Connection *arg3, mc_boost::shared_ptr<ServerPlayer> arg4)
    {
        return ((ServerGamePacketListenerImpl*(*)(ServerGamePacketListenerImpl*,MinecraftServer*,Connection*,mc_boost::shared_ptr<ServerPlayer>))0x0328C4B8)(ptr, arg2, arg3, arg4);
    }
    bool isLocal()
    {
        return ((bool(*)(ServerGamePacketListenerImpl*))0x03290A74)(this);
    }
    void countDelayedPackets()
    {
        ((void(*)(ServerGamePacketListenerImpl*))0x03290A98)(this);
    }
    void queueSend(mc_boost::shared_ptr<Packet> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<Packet>))0x03290AAC)(this, arg1);
    }
    void resetPosition()
    {
        ((void(*)(ServerGamePacketListenerImpl*))0x03293154)(this);
    }
    // void teleport(double arg1, double arg2, double arg3, float arg4, float arg5, boost::unordered::unordered_set<ClientboundPlayerPositionPacket::RelativeArgument const*, boost::hash<ClientboundPlayerPositionPacket::RelativeArgument const*>, std::equal_to<ClientboundPlayerPositionPacket::RelativeArgument const*>, std::allocator<ClientboundPlayerPositionPacket::RelativeArgument const*>> const &arg6, bool arg7, bool arg8)
    // {
    //     ((void(*)(ServerGamePacketListenerImpl*,double,double,double,float,float,boost::unordered::unordered_set<ClientboundPlayerPositionPacket::RelativeArgument const*, boost::hash<ClientboundPlayerPositionPacket::RelativeArgument const*>, std::equal_to<ClientboundPlayerPositionPacket::RelativeArgument const*>, std::allocator<ClientboundPlayerPositionPacket::RelativeArgument const*>> const&,bool,bool))0x032932DC)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    // }
    void teleport(double arg1, double arg2, double arg3, float arg4, float arg5, bool arg6, bool arg7)
    {
        ((void(*)(ServerGamePacketListenerImpl*,double,double,double,float,float,bool,bool))0x03293E88)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void tick()
    {
        ((void(*)(ServerGamePacketListenerImpl*))0x032D9BF0)(this);
    }
    void handlePlayerInput(mc_boost::shared_ptr<ServerboundPlayerInputPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundPlayerInputPacket>))0x032DA6AC)(this, arg1);
    }
    bool containsInvalidValues(mc_boost::shared_ptr<ServerboundMoveVehiclePacket> arg1)
    {
        return ((bool(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundMoveVehiclePacket>))0x032DA88C)(this, arg1);
    }
    void handleMoveVehicle(mc_boost::shared_ptr<ServerboundMoveVehiclePacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundMoveVehiclePacket>))0x032DAA1C)(this, arg1);
    }
    void handleAcceptTeleportPacket(mc_boost::shared_ptr<ServerboundAcceptTeleportationPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundAcceptTeleportationPacket>))0x032DC704)(this, arg1);
    }
    void handleMovePlayer(mc_boost::shared_ptr<ServerboundMovePlayerPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundMovePlayerPacket>))0x032DC90C)(this, arg1);
    }
    void handlePlayerAction(mc_boost::shared_ptr<ServerboundPlayerActionPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundPlayerActionPacket>))0x032DFF9C)(this, arg1);
    }
    void handleUseItemOn(mc_boost::shared_ptr<ServerboundUseItemOnPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundUseItemOnPacket>))0x032E2C64)(this, arg1);
    }
    void handleUseItem(mc_boost::shared_ptr<ServerboundUseItemPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundUseItemPacket>))0x032E3D58)(this, arg1);
    }
    void handleTeleportToEntityPacket(mc_boost::shared_ptr<ServerboundTeleportToEntityPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundTeleportToEntityPacket>))0x032E412C)(this, arg1);
    }
    void handlePaddleBoat(mc_boost::shared_ptr<ServerboundPaddleBoatPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundPaddleBoatPacket>))0x032E58D0)(this, arg1);
    }
    void onDisconnect(DisconnectPacket::eDisconnectReason arg1, void *arg2)
    {
        ((void(*)(ServerGamePacketListenerImpl*,DisconnectPacket::eDisconnectReason,void*))0x032E5BA0)(this, arg1, arg2);
    }
    void handleSetCarriedItem(mc_boost::shared_ptr<ServerboundSetCarriedItemPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundSetCarriedItemPacket>))0x032E66D4)(this, arg1);
    }
    void handleChat(mc_boost::shared_ptr<ClientboundChatPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ClientboundChatPacket>))0x032E68A4)(this, arg1);
    }
    void handleAnimate(mc_boost::shared_ptr<ServerboundSwingPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundSwingPacket>))0x032E68A8)(this, arg1);
    }
    void handlePlayerCommand(mc_boost::shared_ptr<ServerboundPlayerCommandPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundPlayerCommandPacket>))0x032E69B4)(this, arg1);
    }
    void handleInteract(mc_boost::shared_ptr<ServerboundInteractPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundInteractPacket>))0x032E7B0C)(this, arg1);
    }
    void handleClientCommand(mc_boost::shared_ptr<ServerboundClientCommandPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundClientCommandPacket>))0x032E8574)(this, arg1);
    }
    void handleContainerClose(mc_boost::shared_ptr<ServerboundContainerClosePacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundContainerClosePacket>))0x032E8EC4)(this, arg1);
    }
    void handleContainerClick(mc_boost::shared_ptr<ServerboundContainerClickPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundContainerClickPacket>))0x032E9B10)(this, arg1);
    }
    void handleContainerButtonClick(mc_boost::shared_ptr<ServerboundContainerButtonClickPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundContainerButtonClickPacket>))0x032EBD7C)(this, arg1);
    }
    void handleSetCreativeModeSlot(mc_boost::shared_ptr<ServerboundSetCreativeModeSlotPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundSetCreativeModeSlotPacket>))0x032EC178)(this, arg1);
    }
    void handleContainerAck(mc_boost::shared_ptr<ServerboundContainerAckPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundContainerAckPacket>))0x032ED5B8)(this, arg1);
    }
    void handleSignUpdate(mc_boost::shared_ptr<ServerboundSignUpdatePacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundSignUpdatePacket>))0x032ED984)(this, arg1);
    }
    void getMilliseconds()
    {
        ((void(*)(ServerGamePacketListenerImpl*))0x032EE004)(this);
    }
    void handleKeepAlive(mc_boost::shared_ptr<ServerboundKeepAlivePacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundKeepAlivePacket>))0x032EE014)(this, arg1);
    }
    void handlePlayerInfo(mc_boost::shared_ptr<PlayerInfoPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<PlayerInfoPacket>))0x032EE124)(this, arg1);
    }
    void handlePlayerAbilities(mc_boost::shared_ptr<ServerboundPlayerAbilitiesPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundPlayerAbilitiesPacket>))0x032EF2A4)(this, arg1);
    }
    void NameItemOnAnvil(mc_boost::shared_ptr<ServerboundCustomPayloadPacket> const &arg1, bool arg2)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundCustomPayloadPacket> const&,bool))0x032EF3E8)(this, arg1, arg2);
    }
    void handleCustomPayload(mc_boost::shared_ptr<ServerboundCustomPayloadPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerboundCustomPayloadPacket>))0x032EF71C)(this, arg1);
    }
    bool isDisconnected()
    {
        return ((bool(*)(ServerGamePacketListenerImpl*))0x032F2060)(this);
    }
    void handleCraftItem(mc_boost::shared_ptr<CraftItemPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<CraftItemPacket>))0x032F2068)(this, arg1);
    }
    void handleTradeItem(mc_boost::shared_ptr<TradeItemPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<TradeItemPacket>))0x032F2E94)(this, arg1);
    }
    void handleDebugOptions(mc_boost::shared_ptr<DebugOptionsPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<DebugOptionsPacket>))0x032F4028)(this, arg1);
    }
    void handleTextureReceived(const mstd::wstring &arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,const mstd::wstring&))0x032F40CC)(this, arg1);
    }
    void handleTexture(mc_boost::shared_ptr<TexturePacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<TexturePacket>))0x032F4964)(this, arg1);
    }
    void handleTextureAndGeometryReceived(const mstd::wstring &arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,const mstd::wstring&))0x032F5010)(this, arg1);
    }
    void handleTextureAndGeometry(mc_boost::shared_ptr<TextureAndGeometryPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<TextureAndGeometryPacket>))0x032F5D74)(this, arg1);
    }
    void handleTextureChange(mc_boost::shared_ptr<TextureChangePacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<TextureChangePacket>))0x032F6C40)(this, arg1);
    }
    void handleTextureAndGeometryChange(mc_boost::shared_ptr<TextureAndGeometryChangePacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<TextureAndGeometryChangePacket>))0x032F7ACC)(this, arg1);
    }
    void handleServerSettingsChanged(mc_boost::shared_ptr<ServerSettingsChangedPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ServerSettingsChangedPacket>))0x032F8890)(this, arg1);
    }
    void handleKickPlayer(mc_boost::shared_ptr<KickPlayerPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<KickPlayerPacket>))0x032F9244)(this, arg1);
    }
    void handleGameCommand(mc_boost::shared_ptr<GameCommandPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<GameCommandPacket>))0x032F9368)(this, arg1);
    }
    void handleVote(mc_boost::shared_ptr<VotePacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<VotePacket>))0x032F9510)(this, arg1);
    }
    void handlePlayerReady(mc_boost::shared_ptr<PlayerReadyPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<PlayerReadyPacket>))0x032F985C)(this, arg1);
    }
    void handleDisconnect(mc_boost::shared_ptr<DisconnectPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<DisconnectPacket>))0x032F9918)(this, arg1);
    }
    void handleGameMode(mc_boost::shared_ptr<GameModePacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<GameModePacket>))0x032F9A4C)(this, arg1);
    }
    void handleClientboundSetPlayerTeamPacket(mc_boost::shared_ptr<ClientboundSetPlayerTeamPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ClientboundSetPlayerTeamPacket>))0x032F9D38)(this, arg1);
    }
    void handleSoundEvent(mc_boost::shared_ptr<ClientboundSoundPacket> arg1)
    {
        ((void(*)(ServerGamePacketListenerImpl*,mc_boost::shared_ptr<ClientboundSoundPacket>))0x032F9D3C)(this, arg1);
    }
    bool isGuest()
    {
        return ((bool(*)(ServerGamePacketListenerImpl*))0x032FA068)(this);
    }
};
MC_CHECK_SIZE(ServerGamePacketListenerImpl, 0x158);

} // namespace mc
