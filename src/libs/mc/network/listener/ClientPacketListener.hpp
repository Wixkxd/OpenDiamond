#pragma once


#include "ClientGamePacketListener.hpp"

namespace mc
{

class Minecraft;
class MultiplayerLocalPlayer;
class Socket;

class ClientPacketListener : public ClientGamePacketListener
{
public:
    class DeferredEntityLinkPacket
    {
    public:
        static DeferredEntityLinkPacket *__ct(DeferredEntityLinkPacket *ptr, mc_boost::shared_ptr<ClientboundSetEntityLinkPacket> arg2)
        {
            return ((DeferredEntityLinkPacket*(*)(DeferredEntityLinkPacket*,mc_boost::shared_ptr<ClientboundSetEntityLinkPacket>))0x030617C4)(ptr, arg2);
        }
        DeferredEntityLinkPacket(mc_boost::shared_ptr<ClientboundSetEntityLinkPacket> arg1)
        {
            ((void(*)(DeferredEntityLinkPacket*,mc_boost::shared_ptr<ClientboundSetEntityLinkPacket>))0x030617C4)(this, arg1);
        }
    };

    unsigned int field_0x8;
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
    unsigned int field_0x68;
    unsigned int field_0x6C;
    unsigned int field_0x70;
    unsigned int field_0x74;
    unsigned int field_0x78;
    unsigned int field_0x7C;
    unsigned int field_0x80;
    unsigned int field_0x84;
    unsigned int field_0x88;
    unsigned int field_0x8C;
    unsigned int field_0x90;
    unsigned int field_0x94;

    static void handleBlockEntityDataInternal(mc_boost::shared_ptr<ClientboundBlockEntityDataPacket> arg1, Level *arg2)
    {
        ((void(*)(mc_boost::shared_ptr<ClientboundBlockEntityDataPacket>,Level*))0x030397DC)(arg1, arg2);
    }
    bool isStarted()
    {
        return ((bool(*)(ClientPacketListener*))0x0303DA88)(this);
    }
    bool isClosed()
    {
        return ((bool(*)(ClientPacketListener*))0x0303DA90)(this);
    }
    void getSocket()
    {
        ((void(*)(ClientPacketListener*))0x0303DA98)(this);
    }
    void getAndSetClosed()
    {
        ((void(*)(ClientPacketListener*))0x0303DAA4)(this);
    }
    static ClientPacketListener *__ct(ClientPacketListener *ptr, Minecraft *arg2, Socket *arg3, int arg4)
    {
        return ((ClientPacketListener*(*)(ClientPacketListener*,Minecraft*,Socket*,int))0x0303DB0C)(ptr, arg2, arg3, arg4);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ClientPacketListener*,bool))0x0303DD14)(this, disposing);
    }
    void tick()
    {
        ((void(*)(ClientPacketListener*))0x0303DE10)(this);
    }
    void getNetworkPlayer()
    {
        ((void(*)(ClientPacketListener*))0x0303DE6C)(this);
    }
    bool IsPrimaryPlayer()
    {
        return ((bool(*)(ClientPacketListener*))0x0303DEA0)(this);
    }
    void displayPrivilegeChanges(mc_boost::shared_ptr<MultiplayerLocalPlayer> arg1, unsigned int arg2)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<MultiplayerLocalPlayer>,unsigned int))0x0303E0A0)(this, arg1, arg2);
    }
    void handleLogin(mc_boost::shared_ptr<ClientboundLoginPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundLoginPacket>))0x0303ED74)(this, arg1);
    }
    void getEntity(int arg1)
    {
        ((void(*)(ClientPacketListener*,int))0x030424FC)(this, arg1);
    }
    void checkDeferredEntityLinkPackets(int arg1)
    {
        ((void(*)(ClientPacketListener*,int))0x030428DC)(this, arg1);
    }
    void handleAddEntity(mc_boost::shared_ptr<ClientboundAddEntityPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundAddEntityPacket>))0x03042CC8)(this, arg1);
    }
    void handleAddExperienceOrb(mc_boost::shared_ptr<ClientboundAddExperienceOrbPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundAddExperienceOrbPacket>))0x030485CC)(this, arg1);
    }
    void handleAddGlobalEntity(mc_boost::shared_ptr<ClientboundAddGlobalEntityPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundAddGlobalEntityPacket>))0x03048E20)(this, arg1);
    }
    void handleAddPainting(mc_boost::shared_ptr<ClientboundAddPaintingPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundAddPaintingPacket>))0x0304970C)(this, arg1);
    }
    void handleSetEntityMotion(mc_boost::shared_ptr<ClientboundSetEntityMotionPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetEntityMotionPacket>))0x03049CC0)(this, arg1);
    }
    void handleSetEntityData(mc_boost::shared_ptr<ClientboundSetEntityDataPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetEntityDataPacket>))0x0304A1A0)(this, arg1);
    }
    void send(mc_boost::shared_ptr<Packet> packet)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<Packet>))0x0304A5D8)(this, packet);
    }
    void send(mc_boost::shared_ptr<OB_Packet> packet)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<OB_Packet>))0x0304A5D8)(this, packet);
    }
    void handleAddPlayer(mc_boost::shared_ptr<ClientboundAddPlayerPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundAddPlayerPacket>))0x0304A6D4)(this, arg1);
    }
    void handleTeleportEntity(mc_boost::shared_ptr<ClientboundTeleportEntityPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundTeleportEntityPacket>))0x0304CAB4)(this, arg1);
    }
    void handleSetCarriedItem(mc_boost::shared_ptr<ClientboundSetCarriedItemPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetCarriedItemPacket>))0x0304D464)(this, arg1);
    }
    void handleMoveEntity(mc_boost::shared_ptr<ClientboundMoveEntityPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundMoveEntityPacket>))0x0304D5DC)(this, arg1);
    }
    void handleRotateMob(mc_boost::shared_ptr<ClientboundRotateHeadPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundRotateHeadPacket>))0x0304E270)(this, arg1);
    }
    void handleMoveEntitySmall(mc_boost::shared_ptr<MoveEntityPacketSmall> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<MoveEntityPacketSmall>))0x0304E518)(this, arg1);
    }
    void handleRemoveEntity(mc_boost::shared_ptr<ClientboundRemoveEntitiesPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundRemoveEntitiesPacket>))0x0304F194)(this, arg1);
    }
    void handleMovePlayer(mc_boost::shared_ptr<ClientboundPlayerPositionPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundPlayerPositionPacket>))0x0304F308)(this, arg1);
    }
    void handleChunkVisibilityArea(mc_boost::shared_ptr<ChunkVisibilityAreaPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ChunkVisibilityAreaPacket>))0x0305091C)(this, arg1);
    }
    void handleChunkVisibility(mc_boost::shared_ptr<ChunkVisibilityPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ChunkVisibilityPacket>))0x0305107C)(this, arg1);
    }
    void handleChunkBlocksUpdate(mc_boost::shared_ptr<ClientboundChunkBlocksUpdatePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundChunkBlocksUpdatePacket>))0x030511AC)(this, arg1);
    }
    void handleBlockRegionUpdate(mc_boost::shared_ptr<BlockRegionUpdatePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<BlockRegionUpdatePacket>))0x03051708)(this, arg1);
    }
    void handleBlockUpdate(mc_boost::shared_ptr<ClientboundBlockUpdatePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundBlockUpdatePacket>))0x03052348)(this, arg1);
    }
    void handleDisconnect(mc_boost::shared_ptr<DisconnectPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<DisconnectPacket>))0x03052720)(this, arg1);
    }
    static void ExitGameAndSaveReturned(void *arg1, int arg2, MC_UNDEFINED_TYPE(C4JStorage::EMessageResult) arg3)
    {
        ((void(*)(void*,int,MC_UNDEFINED_TYPE(C4JStorage::EMessageResult)))0x03052858)(arg1, arg2, arg3);
    }
    static void HostDisconnectReturned(void *arg1, int arg2, MC_UNDEFINED_TYPE(C4JStorage::EMessageResult) arg3)
    {
        ((void(*)(void*,int,MC_UNDEFINED_TYPE(C4JStorage::EMessageResult)))0x030528C0)(arg1, arg2, arg3);
    }
    void onDisconnect(DisconnectPacket::eDisconnectReason arg1, void *arg2)
    {
        ((void(*)(ClientPacketListener*,DisconnectPacket::eDisconnectReason,void*))0x03052A90)(this, arg1, arg2);
    }
    void sendAndDisconnect(mc_boost::shared_ptr<Packet> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<Packet>))0x03052C0C)(this, arg1);
    }
    void handleTakeItemEntity(mc_boost::shared_ptr<ClientboundTakeItemEntityPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundTakeItemEntityPacket>))0x03052D34)(this, arg1);
    }
    void GetDisplayNameByGamertag(std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>> arg1)
    {
        ((void(*)(ClientPacketListener*,std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>))0x03054238)(this, arg1);
    }
    void handleChat(mc_boost::shared_ptr<ClientboundChatPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundChatPacket>))0x03054C08)(this, arg1);
    }
    bool isLocalPlayer(int arg1)
    {
        return ((bool(*)(ClientPacketListener*,int))0x0305D4A0)(this, arg1);
    }
    void handleAnimate(mc_boost::shared_ptr<ClientboundAnimatePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundAnimatePacket>))0x0305D7A4)(this, arg1);
    }
    void handleEntityActionAtPosition(mc_boost::shared_ptr<ClientboundPlayerSleepPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundPlayerSleepPacket>))0x0305E18C)(this, arg1);
    }
    void handlePreLogin(mc_boost::shared_ptr<ClientboundPreLoginPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundPreLoginPacket>))0x0305E4DC)(this, arg1);
    }
    void close()
    {
        ((void(*)(ClientPacketListener*))0x0305F170)(this);
    }
    void handleAddMob(mc_boost::shared_ptr<ClientboundAddMobPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundAddMobPacket>))0x0305F1DC)(this, arg1);
    }
    void handleSetTime(mc_boost::shared_ptr<ClientboundSetTimePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetTimePacket>))0x030602D0)(this, arg1);
    }
    void handleSetSpawn(mc_boost::shared_ptr<ClientboundSetSpawnPositionPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetSpawnPositionPacket>))0x030603D8)(this, arg1);
    }
    void handleSetEntityPassengersPacket(mc_boost::shared_ptr<ClientboundSetPassengersPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetPassengersPacket>))0x03060570)(this, arg1);
    }
    void handleEntityLinkPacket(mc_boost::shared_ptr<ClientboundSetEntityLinkPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetEntityLinkPacket>))0x03061934)(this, arg1);
    }
    void handleEntityEvent(mc_boost::shared_ptr<ClientboundEntityEventPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundEntityEventPacket>))0x03062424)(this, arg1);
    }
    void handleDamageIndicator(mc_boost::shared_ptr<ClientboundDamageIndicatorPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundDamageIndicatorPacket>))0x03062D34)(this, arg1);
    }
    void handleMiniGamePlayerSettingsUpdatePacket(mc_boost::shared_ptr<ClientboundMGPlayerSettingsUpdatePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundMGPlayerSettingsUpdatePacket>))0x03062ED0)(this, arg1);
    }
    void handleSetHealth(mc_boost::shared_ptr<ClientboundSetHealthPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetHealthPacket>))0x030640EC)(this, arg1);
    }
    void handleSetExperience(mc_boost::shared_ptr<ClientboundSetExperiencePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetExperiencePacket>))0x03064460)(this, arg1);
    }
    void handleRespawn(mc_boost::shared_ptr<ClientboundRespawnPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundRespawnPacket>))0x030645E8)(this, arg1);
    }
    void handleExplosion(mc_boost::shared_ptr<ClientboundExplodePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundExplodePacket>))0x03065920)(this, arg1);
    }
    void handleContainerOpen(mc_boost::shared_ptr<ClientboundContainerOpenPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundContainerOpenPacket>))0x03066240)(this, arg1);
    }
    void handleContainerSetSlot(mc_boost::shared_ptr<ClientboundContainerSetSlotPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundContainerSetSlotPacket>))0x030680D4)(this, arg1);
    }
    void handleContainerAck(mc_boost::shared_ptr<ClientboundContainerAckPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundContainerAckPacket>))0x03068B9C)(this, arg1);
    }
    void handleContainerContent(mc_boost::shared_ptr<ClientboundContainerSetContentPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundContainerSetContentPacket>))0x030692DC)(this, arg1);
    }
    void handleOpenSignEditor(mc_boost::shared_ptr<ClientboundOpenSignEditorPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundOpenSignEditorPacket>))0x030696D0)(this, arg1);
    }
    void handleBlockEntityData(mc_boost::shared_ptr<ClientboundBlockEntityDataPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundBlockEntityDataPacket>))0x03069E5C)(this, arg1);
    }
    void handleContainerSetData(mc_boost::shared_ptr<ClientboundContainerSetDataPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundContainerSetDataPacket>))0x0306A024)(this, arg1);
    }
    void handleSetEquippedItem(mc_boost::shared_ptr<ClientboundSetEquippedItemPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetEquippedItemPacket>))0x0306A230)(this, arg1);
    }
    void handleContainerClose(mc_boost::shared_ptr<ClientboundContainerClosePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundContainerClosePacket>))0x0306A490)(this, arg1);
    }
    void handleBlockEvent(mc_boost::shared_ptr<ClientboundBlockEventPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundBlockEventPacket>))0x0306A510)(this, arg1);
    }
    void handleBlockDestruction(mc_boost::shared_ptr<ClientboundBlockDestructionPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundBlockDestructionPacket>))0x0306A7A8)(this, arg1);
    }
    void handleBlockCollectionDestruction(mc_boost::shared_ptr<ClientboundBlockCollectionDestructionPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundBlockCollectionDestructionPacket>))0x0306A8D8)(this, arg1);
    }
    bool canHandleAsyncPackets()
    {
        return ((bool(*)(ClientPacketListener*))0x0306AFA4)(this);
    }
    void handleGameEvent(mc_boost::shared_ptr<ClientboundGameEventPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundGameEventPacket>))0x0306AFF0)(this, arg1);
    }
    void handleMapItemData(mc_boost::shared_ptr<ClientboundMapItemDataPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundMapItemDataPacket>))0x0306C118)(this, arg1);
    }
    void handleLevelEvent(mc_boost::shared_ptr<ClientboundLevelEventPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundLevelEventPacket>))0x0306CAFC)(this, arg1);
    }
    void handleAwardStat(mc_boost::shared_ptr<ClientboundAwardStatPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundAwardStatPacket>))0x0306D078)(this, arg1);
    }
    void handleUpdateMobEffect(mc_boost::shared_ptr<ClientboundUpdateMobEffectPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundUpdateMobEffectPacket>))0x0306D1BC)(this, arg1);
    }
    void handlePlayerCombat(mc_boost::shared_ptr<ClientboundPlayerCombatPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundPlayerCombatPacket>))0x0306D7C8)(this, arg1);
    }
    void handleChangeDifficulty(mc_boost::shared_ptr<ClientboundChangeDifficultyPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundChangeDifficultyPacket>))0x0306D7CC)(this, arg1);
    }
    void handleSetCamera(mc_boost::shared_ptr<ClientboundSetCameraPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetCameraPacket>))0x0306D8F4)(this, arg1);
    }
    void handleSetBorder(mc_boost::shared_ptr<ClientboundSetBorderPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetBorderPacket>))0x0306DAE4)(this, arg1);
    }
    void handleSetTitles(mc_boost::shared_ptr<ClientboundSetTitlesPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetTitlesPacket>))0x0306DB8C)(this, arg1);
    }
    void handleTabListCustomisation(mc_boost::shared_ptr<ClientboundTabListPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundTabListPacket>))0x0306DB90)(this, arg1);
    }
    void handleRemoveMobEffect(mc_boost::shared_ptr<ClientboundRemoveMobEffectPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundRemoveMobEffectPacket>))0x0306DB94)(this, arg1);
    }
    bool isServerPacketListener()
    {
        return ((bool(*)(ClientPacketListener*))0x0306DE98)(this);
    }
    void handlePlayerInfo(mc_boost::shared_ptr<PlayerInfoPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<PlayerInfoPacket>))0x0306DEA0)(this, arg1);
    }
    void handleKeepAlive(mc_boost::shared_ptr<ClientboundKeepAlivePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundKeepAlivePacket>))0x0306E5B0)(this, arg1);
    }
    void handlePlayerAbilities(mc_boost::shared_ptr<ClientboundPlayerAbilitiesPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundPlayerAbilitiesPacket>))0x0306E5B4)(this, arg1);
    }
    void handleSoundEvent(mc_boost::shared_ptr<ClientboundSoundPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSoundPacket>))0x0306EB2C)(this, arg1);
    }
    void handleMoveVehicle(mc_boost::shared_ptr<ClientboundMoveVehiclePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundMoveVehiclePacket>))0x0306F6E4)(this, arg1);
    }
    void handleBossUpdate(mc_boost::shared_ptr<ClientboundBossEventPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundBossEventPacket>))0x0306FF5C)(this, arg1);
    }
    void handleItemCooldown(mc_boost::shared_ptr<ClientboundCooldownPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundCooldownPacket>))0x0307006C)(this, arg1);
    }
    void handleCustomPayload(mc_boost::shared_ptr<ClientboundCustomPayloadPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundCustomPayloadPacket>))0x03070298)(this, arg1);
    }
    void getConnection()
    {
        ((void(*)(ClientPacketListener*))0x03070A14)(this);
    }
    void handleServerSettingsChanged(mc_boost::shared_ptr<ServerSettingsChangedPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ServerSettingsChangedPacket>))0x03070A1C)(this, arg1);
    }
    void handleTexture(mc_boost::shared_ptr<TexturePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<TexturePacket>))0x03070B50)(this, arg1);
    }
    void handleTextureAndGeometry(mc_boost::shared_ptr<TextureAndGeometryPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<TextureAndGeometryPacket>))0x030711AC)(this, arg1);
    }
    void handleUpdateProgress(mc_boost::shared_ptr<UpdateProgressPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<UpdateProgressPacket>))0x03071FA8)(this, arg1);
    }
    void handleTextureChange(mc_boost::shared_ptr<TextureChangePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<TextureChangePacket>))0x0307206C)(this, arg1);
    }
    void handleTextureAndGeometryChange(mc_boost::shared_ptr<TextureAndGeometryChangePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<TextureAndGeometryChangePacket>))0x03072F14)(this, arg1);
    }
    void handleUpdateGameRuleProgressPacket(mc_boost::shared_ptr<UpdateGameRuleProgressPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<UpdateGameRuleProgressPacket>))0x03073DC4)(this, arg1);
    }
    void handleXZ(mc_boost::shared_ptr<XZPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<XZPacket>))0x03074198)(this, arg1);
    }
    void handleScoreboardPacket(mc_boost::shared_ptr<ScoreboardPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ScoreboardPacket>))0x030747C0)(this, arg1);
    }
    void handleClientboundSetPlayerTeamPacket(mc_boost::shared_ptr<ClientboundSetPlayerTeamPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundSetPlayerTeamPacket>))0x03074B44)(this, arg1);
    }
    void handleParticleEvent(mc_boost::shared_ptr<ClientboundLevelParticlesPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundLevelParticlesPacket>))0x030751FC)(this, arg1);
    }
    void handleUpdateAttributes(mc_boost::shared_ptr<ClientboundUpdateAttributesPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundUpdateAttributesPacket>))0x03075D20)(this, arg1);
    }
    void updateTutorialOnGameMode(MC_UNDEFINED_TYPE(eTutorial_GameMode) arg1)
    {
        ((void(*)(ClientPacketListener*,MC_UNDEFINED_TYPE(eTutorial_GameMode)))0x030764E4)(this, arg1);
    }
    void handleGameMode(mc_boost::shared_ptr<GameModePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<GameModePacket>))0x03076574)(this, arg1);
    }
    void handleMapSelectInfo(mc_boost::shared_ptr<MapSelectInfoPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<MapSelectInfoPacket>))0x03078B48)(this, arg1);
    }
    void handlePlayerReady(mc_boost::shared_ptr<PlayerReadyPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<PlayerReadyPacket>))0x030793EC)(this, arg1);
    }
    void handlePowerup(mc_boost::shared_ptr<ClientboundPowerupPacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<ClientboundPowerupPacket>))0x030794C4)(this, arg1);
    }
    void handleVote(mc_boost::shared_ptr<VotePacket> arg1)
    {
        ((void(*)(ClientPacketListener*,mc_boost::shared_ptr<VotePacket>))0x030796C4)(this, arg1);
    }
    static void staticCtor()
    {
        ((void(*)())0x030798E8)();
    }


	// 	mcTable.new_usertype<ClientPacketListener>
	// 	(
	// 		"ClientPacketListener",
	// 		"send", [](ClientPacketListener *this__, Packet *packet){ this__->send(packet); }
	// 	);

};
MC_CHECK_SIZE(ClientPacketListener, 0x98);

} // namespace mc
