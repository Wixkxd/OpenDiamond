#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/network/packet/DisconnectPacket.hpp>

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc
{

class BlockRegionUpdatePacket;
class ChunkVisibilityAreaPacket;
class ChunkVisibilityPacket;
class ClientboundAddEntityPacket;
class ClientboundAddExperienceOrbPacket;
class ClientboundAddGlobalEntityPacket;
class ClientboundAddMobPacket;
class ClientboundAddPaintingPacket;
class ClientboundAddPlayerPacket;
class ClientboundAnimatePacket;
class ClientboundAwardStatPacket;
class ClientboundBlockCollectionDestructionPacket;
class ClientboundBlockDestructionPacket;
class ClientboundBlockEntityDataPacket;
class ClientboundBlockEventPacket;
class ClientboundBlockUpdatePacket;
class ClientboundBossEventPacket;
class ClientboundChangeDifficultyPacket;
class ClientboundChatAutoCompletePacket;
class ClientboundChatPacket;
class ClientboundChunkBlocksUpdatePacket;
class ClientboundContainerAckPacket;
class ClientboundContainerClosePacket;
class ClientboundContainerOpenPacket;
class ClientboundContainerSetContentPacket;
class ClientboundContainerSetDataPacket;
class ClientboundContainerSetSlotPacket;
class ClientboundCooldownPacket;
class ClientboundCustomPayloadPacket;
class ClientboundDamageIndicatorPacket;
class ClientboundEntityEventPacket;
class ClientboundExplodePacket;
class ClientboundGameEventPacket;
class ClientboundKeepAlivePacket;
class ClientboundLevelEventPacket;
class ClientboundLevelParticlesPacket;
class ClientboundLoginPacket;
class ClientboundLoginPacket;
class ClientboundMapItemDataPacket;
class ClientboundMGPlayerSettingsUpdatePacket;
class ClientboundMoveEntityPacket;
class ClientboundMoveVehiclePacket;
class ClientboundOpenSignEditorPacket;
class ClientboundPlayerAbilitiesPacket;
class ClientboundPlayerCombatPacket;
class ClientboundPlayerPositionPacket;
class ClientboundPlayerSleepPacket;
class ClientboundPowerupPacket;
class ClientboundPreLoginPacket;
class ClientboundRemoveEntitiesPacket;
class ClientboundRemoveMobEffectPacket;
class ClientboundResourcePackPacket;
class ClientboundRespawnPacket;
class ClientboundRotateHeadPacket;
class ClientboundSetBorderPacket;
class ClientboundSetCameraPacket;
class ClientboundSetCarriedItemPacket;
class ClientboundSetEntityDataPacket;
class ClientboundSetEntityLinkPacket;
class ClientboundSetEntityMotionPacket;
class ClientboundSetEquippedItemPacket;
class ClientboundSetExperiencePacket;
class ClientboundSetHealthPacket;
class ClientboundSetPassengersPacket;
class ClientboundSetPlayerTeamPacket;
class ClientboundSetPlayerTeamPacket;
class ClientboundSetSpawnPositionPacket;
class ClientboundSetTimePacket;
class ClientboundSetTitlesPacket;
class ClientboundSoundPacket;
class ClientboundTabListPacket;
class ClientboundTakeItemEntityPacket;
class ClientboundTeleportEntityPacket;
class ClientboundUpdateAttributesPacket;
class ClientboundUpdateMobEffectPacket;
class CraftItemPacket;
class DebugOptionsPacket;
class DisconnectPacket;
class GameCommandPacket;
class GameModePacket;
class GetInfoPacket;
class KickPlayerPacket;
class MapSelectInfoPacket;
class MoveEntityPacketSmall;
class PacketListener;
class PlayerInfoPacket;
class PlayerReadyPacket;
class ScoreboardPacket;
class ServerboundAcceptTeleportationPacket;
class ServerboundChatAutoCompletePacket;
class ServerboundChatPacket;
class ServerboundClientCommandPacket;
class ServerboundClientInformationPacket;
class ServerboundContainerAckPacket;
class ServerboundContainerButtonClickPacket;
class ServerboundContainerClickPacket;
class ServerboundContainerClosePacket;
class ServerboundCustomPayloadPacket;
class ServerboundInteractPacket;
class ServerboundKeepAlivePacket;
class ServerboundMovePlayerPacket;
class ServerboundMoveVehiclePacket;
class ServerboundPaddleBoatPacket;
class ServerboundPlayerAbilitiesPacket;
class ServerboundPlayerActionPacket;
class ServerboundPlayerCommandPacket;
class ServerboundPlayerInputPacket;
class ServerboundPreLoginPacket;
class ServerboundResourcePackPacket;
class ServerboundSetCarriedItemPacket;
class ServerboundSetCreativeModeSlotPacket;
class ServerboundSignUpdatePacket;
class ServerboundSwingPacket;
class ServerboundTeleportToEntityPacket;
class ServerboundUseItemOnPacket;
class ServerboundUseItemPacket;
class ServerSettingsChangedPacket;
class TextureAndGeometryChangePacket;
class TextureAndGeometryPacket;
class TextureChangePacket;
class TexturePacket;
class TradeItemPacket;
class UpdateGameRuleProgressPacket;
class UpdateProgressPacket;
class VotePacket;
class XZPacket;

} // namespace mc

namespace mc
{

class PacketListener
{
public:
	unsigned int field_0x0;
	mc_ghs::VTable *vtable;

    bool isServerPacketListener()
    {
        return ((bool(*)(PacketListener*))0x02280254)(this);
    }
    void onUnhandledPacket(mc_boost::shared_ptr<Packet> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<Packet>))0x0277EDF4)(this, arg1);
    }
    void onDisconnect(DisconnectPacket::eDisconnectReason arg1, void *arg2)
    {
        ((void(*)(PacketListener*,DisconnectPacket::eDisconnectReason,void*))0x0277EDF8)(this, arg1, arg2);
    }
    bool canHandleAsyncPackets()
    {
        return ((bool(*)(PacketListener*))0x0277EDFC)(this);
    }
    void handleAcceptedLogin(mc_boost::shared_ptr<ClientboundLoginPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundLoginPacket>))0x0277EE04)(this, arg1);
    }
    void handleGetInfo(mc_boost::shared_ptr<GetInfoPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<GetInfoPacket>))0x0277EEF0)(this, arg1);
    }
    void handleAddEntity(mc_boost::shared_ptr<ClientboundAddEntityPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundAddEntityPacket>))0x0277EFDC)(this, arg1);
    }
    void handleAddExperienceOrb(mc_boost::shared_ptr<ClientboundAddExperienceOrbPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundAddExperienceOrbPacket>))0x0277F0C8)(this, arg1);
    }
    void handleAddGlobalEntity(mc_boost::shared_ptr<ClientboundAddGlobalEntityPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundAddGlobalEntityPacket>))0x0277F1B4)(this, arg1);
    }
    void handleAddMob(mc_boost::shared_ptr<ClientboundAddMobPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundAddMobPacket>))0x0277F2A0)(this, arg1);
    }
    void handleAddPainting(mc_boost::shared_ptr<ClientboundAddPaintingPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundAddPaintingPacket>))0x0277F38C)(this, arg1);
    }
    void handleAddPlayer(mc_boost::shared_ptr<ClientboundAddPlayerPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundAddPlayerPacket>))0x0277F478)(this, arg1);
    }
    void handleAnimate(mc_boost::shared_ptr<ClientboundAnimatePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundAnimatePacket>))0x0277F564)(this, arg1);
    }
    void handleAwardStat(mc_boost::shared_ptr<ClientboundAwardStatPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundAwardStatPacket>))0x0277F650)(this, arg1);
    }
    void handleBlockDestruction(mc_boost::shared_ptr<ClientboundBlockDestructionPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundBlockDestructionPacket>))0x0277F73C)(this, arg1);
    }
    void handleBlockCollectionDestruction(mc_boost::shared_ptr<ClientboundBlockCollectionDestructionPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundBlockCollectionDestructionPacket>))0x0277F828)(this, arg1);
    }
    void handleOpenSignEditor(mc_boost::shared_ptr<ClientboundOpenSignEditorPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundOpenSignEditorPacket>))0x0277F914)(this, arg1);
    }
    void handleBlockEntityData(mc_boost::shared_ptr<ClientboundBlockEntityDataPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundBlockEntityDataPacket>))0x0277FA00)(this, arg1);
    }
    void handleBlockEvent(mc_boost::shared_ptr<ClientboundBlockEventPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundBlockEventPacket>))0x0277FAEC)(this, arg1);
    }
    void handleBlockUpdate(mc_boost::shared_ptr<ClientboundBlockUpdatePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundBlockUpdatePacket>))0x0277FBD8)(this, arg1);
    }
    void handleBlockRegionUpdate(mc_boost::shared_ptr<BlockRegionUpdatePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<BlockRegionUpdatePacket>))0x0277FCC4)(this, arg1);
    }
    void handleChat(mc_boost::shared_ptr<ClientboundChatPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundChatPacket>))0x0277FCC8)(this, arg1);
    }
    void handleChatAutoComplete(mc_boost::shared_ptr<ClientboundChatAutoCompletePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundChatAutoCompletePacket>))0x0277FDB4)(this, arg1);
    }
    void handleChunkBlocksUpdate(mc_boost::shared_ptr<ClientboundChunkBlocksUpdatePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundChunkBlocksUpdatePacket>))0x0277FEA0)(this, arg1);
    }
    void handleChunkVisibility(mc_boost::shared_ptr<ChunkVisibilityPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ChunkVisibilityPacket>))0x0277FF8C)(this, arg1);
    }
    void handleChunkVisibilityArea(mc_boost::shared_ptr<ChunkVisibilityAreaPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ChunkVisibilityAreaPacket>))0x02780078)(this, arg1);
    }
    void handleMapItemData(mc_boost::shared_ptr<ClientboundMapItemDataPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundMapItemDataPacket>))0x02780164)(this, arg1);
    }
    void handleContainerAck(mc_boost::shared_ptr<ClientboundContainerAckPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundContainerAckPacket>))0x02780250)(this, arg1);
    }
    void handleContainerClose(mc_boost::shared_ptr<ClientboundContainerClosePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundContainerClosePacket>))0x0278033C)(this, arg1);
    }
    void handleContainerContent(mc_boost::shared_ptr<ClientboundContainerSetContentPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundContainerSetContentPacket>))0x02780428)(this, arg1);
    }
    void handleContainerOpen(mc_boost::shared_ptr<ClientboundContainerOpenPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundContainerOpenPacket>))0x02780514)(this, arg1);
    }
    void handleContainerSetData(mc_boost::shared_ptr<ClientboundContainerSetDataPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundContainerSetDataPacket>))0x02780600)(this, arg1);
    }
    void handleContainerSetSlot(mc_boost::shared_ptr<ClientboundContainerSetSlotPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundContainerSetSlotPacket>))0x027806EC)(this, arg1);
    }
    void handleCustomPayload(mc_boost::shared_ptr<ClientboundCustomPayloadPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundCustomPayloadPacket>))0x027807D8)(this, arg1);
    }
    void handleDisconnect(mc_boost::shared_ptr<DisconnectPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<DisconnectPacket>))0x027808C4)(this, arg1);
    }
    void handleEntityActionAtPosition(mc_boost::shared_ptr<ClientboundPlayerSleepPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundPlayerSleepPacket>))0x027809B0)(this, arg1);
    }
    void handleEntityEvent(mc_boost::shared_ptr<ClientboundEntityEventPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundEntityEventPacket>))0x02780A9C)(this, arg1);
    }
    void handleEntityLinkPacket(mc_boost::shared_ptr<ClientboundSetEntityLinkPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetEntityLinkPacket>))0x02780B88)(this, arg1);
    }
    void handleSetEntityPassengersPacket(mc_boost::shared_ptr<ClientboundSetPassengersPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetPassengersPacket>))0x02780C74)(this, arg1);
    }
    void handleExplosion(mc_boost::shared_ptr<ClientboundExplodePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundExplodePacket>))0x02780D60)(this, arg1);
    }
    void handleGameEvent(mc_boost::shared_ptr<ClientboundGameEventPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundGameEventPacket>))0x02780E4C)(this, arg1);
    }
    void handleKeepAlive(mc_boost::shared_ptr<ClientboundKeepAlivePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundKeepAlivePacket>))0x02780F38)(this, arg1);
    }
    void handleLevelEvent(mc_boost::shared_ptr<ClientboundLevelEventPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundLevelEventPacket>))0x02781024)(this, arg1);
    }
    void handleLogin(mc_boost::shared_ptr<ClientboundLoginPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundLoginPacket>))0x02781110)(this, arg1);
    }
    void handleMoveEntity(mc_boost::shared_ptr<ClientboundMoveEntityPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundMoveEntityPacket>))0x027811FC)(this, arg1);
    }
    void handleMoveEntitySmall(mc_boost::shared_ptr<MoveEntityPacketSmall> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<MoveEntityPacketSmall>))0x027812E8)(this, arg1);
    }
    void handleMovePlayer(mc_boost::shared_ptr<ClientboundPlayerPositionPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundPlayerPositionPacket>))0x027813D4)(this, arg1);
    }
    void handleParticleEvent(mc_boost::shared_ptr<ClientboundLevelParticlesPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundLevelParticlesPacket>))0x027814C0)(this, arg1);
    }
    void handlePlayerAbilities(mc_boost::shared_ptr<ClientboundPlayerAbilitiesPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundPlayerAbilitiesPacket>))0x027815AC)(this, arg1);
    }
    void handlePlayerInfo(mc_boost::shared_ptr<PlayerInfoPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<PlayerInfoPacket>))0x02781698)(this, arg1);
    }
    void handlePreLogin(mc_boost::shared_ptr<ClientboundPreLoginPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundPreLoginPacket>))0x02781784)(this, arg1);
    }
    void handleRemoveEntity(mc_boost::shared_ptr<ClientboundRemoveEntitiesPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundRemoveEntitiesPacket>))0x02781870)(this, arg1);
    }
    void handleRemoveMobEffect(mc_boost::shared_ptr<ClientboundRemoveMobEffectPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundRemoveMobEffectPacket>))0x0278195C)(this, arg1);
    }
    void handleRespawn(mc_boost::shared_ptr<ClientboundRespawnPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundRespawnPacket>))0x02781A48)(this, arg1);
    }
    void handleRotateMob(mc_boost::shared_ptr<ClientboundRotateHeadPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundRotateHeadPacket>))0x02781B34)(this, arg1);
    }
    void handleSetCarriedItem(mc_boost::shared_ptr<ClientboundSetCarriedItemPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetCarriedItemPacket>))0x02781C20)(this, arg1);
    }
    void handleSetEntityData(mc_boost::shared_ptr<ClientboundSetEntityDataPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetEntityDataPacket>))0x02781D0C)(this, arg1);
    }
    void handleSetEntityMotion(mc_boost::shared_ptr<ClientboundSetEntityMotionPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetEntityMotionPacket>))0x02781DF8)(this, arg1);
    }
    void handleSetEquippedItem(mc_boost::shared_ptr<ClientboundSetEquippedItemPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetEquippedItemPacket>))0x02781EE4)(this, arg1);
    }
    void handleSetExperience(mc_boost::shared_ptr<ClientboundSetExperiencePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetExperiencePacket>))0x02781FD0)(this, arg1);
    }
    void handleSetHealth(mc_boost::shared_ptr<ClientboundSetHealthPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetHealthPacket>))0x027820BC)(this, arg1);
    }
    void handleSetPlayerTeamPacket(mc_boost::shared_ptr<ClientboundSetPlayerTeamPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetPlayerTeamPacket>))0x027821A8)(this, arg1);
    }
    void handleSetSpawn(mc_boost::shared_ptr<ClientboundSetSpawnPositionPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetSpawnPositionPacket>))0x02782294)(this, arg1);
    }
    void handleSetTime(mc_boost::shared_ptr<ClientboundSetTimePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetTimePacket>))0x02782380)(this, arg1);
    }
    void handleSoundEvent(mc_boost::shared_ptr<ClientboundSoundPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSoundPacket>))0x0278246C)(this, arg1);
    }
    void handleTakeItemEntity(mc_boost::shared_ptr<ClientboundTakeItemEntityPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundTakeItemEntityPacket>))0x02782558)(this, arg1);
    }
    void handleTeleportEntity(mc_boost::shared_ptr<ClientboundTeleportEntityPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundTeleportEntityPacket>))0x02782644)(this, arg1);
    }
    void handleUpdateAttributes(mc_boost::shared_ptr<ClientboundUpdateAttributesPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundUpdateAttributesPacket>))0x02782730)(this, arg1);
    }
    void handleUpdateMobEffect(mc_boost::shared_ptr<ClientboundUpdateMobEffectPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundUpdateMobEffectPacket>))0x0278281C)(this, arg1);
    }
    void handlePlayerCombat(mc_boost::shared_ptr<ClientboundPlayerCombatPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundPlayerCombatPacket>))0x02782908)(this, arg1);
    }
    void handleChangeDifficulty(mc_boost::shared_ptr<ClientboundChangeDifficultyPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundChangeDifficultyPacket>))0x027829F4)(this, arg1);
    }
    void handleSetCamera(mc_boost::shared_ptr<ClientboundSetCameraPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetCameraPacket>))0x02782AE0)(this, arg1);
    }
    void handleSetBorder(mc_boost::shared_ptr<ClientboundSetBorderPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetBorderPacket>))0x02782BCC)(this, arg1);
    }
    void handleSetTitles(mc_boost::shared_ptr<ClientboundSetTitlesPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetTitlesPacket>))0x02782CB8)(this, arg1);
    }
    void handleTabListCustomisation(mc_boost::shared_ptr<ClientboundTabListPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundTabListPacket>))0x02782DA4)(this, arg1);
    }
    void handleResourcePack(mc_boost::shared_ptr<ClientboundResourcePackPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundResourcePackPacket>))0x02782E90)(this, arg1);
    }
    void handleBossUpdate(mc_boost::shared_ptr<ClientboundBossEventPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundBossEventPacket>))0x02782F7C)(this, arg1);
    }
    void handleItemCooldown(mc_boost::shared_ptr<ClientboundCooldownPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundCooldownPacket>))0x02783068)(this, arg1);
    }
    void handleMoveVehicle(mc_boost::shared_ptr<ClientboundMoveVehiclePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundMoveVehiclePacket>))0x02783154)(this, arg1);
    }
    void handleServerSettingsChanged(mc_boost::shared_ptr<ServerSettingsChangedPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerSettingsChangedPacket>))0x02783240)(this, arg1);
    }
    void handleTexture(mc_boost::shared_ptr<TexturePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<TexturePacket>))0x0278332C)(this, arg1);
    }
    void handleTextureAndGeometry(mc_boost::shared_ptr<TextureAndGeometryPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<TextureAndGeometryPacket>))0x02783418)(this, arg1);
    }
    void handleUpdateProgress(mc_boost::shared_ptr<UpdateProgressPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<UpdateProgressPacket>))0x02783504)(this, arg1);
    }
    void handleTextureChange(mc_boost::shared_ptr<TextureChangePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<TextureChangePacket>))0x027835F0)(this, arg1);
    }
    void handleTextureAndGeometryChange(mc_boost::shared_ptr<TextureAndGeometryChangePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<TextureAndGeometryChangePacket>))0x027836DC)(this, arg1);
    }
    void handleUpdateGameRuleProgressPacket(mc_boost::shared_ptr<UpdateGameRuleProgressPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<UpdateGameRuleProgressPacket>))0x027837C8)(this, arg1);
    }
    void handleXZ(mc_boost::shared_ptr<XZPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<XZPacket>))0x027838B4)(this, arg1);
    }
    void handleScoreboardPacket(mc_boost::shared_ptr<ScoreboardPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ScoreboardPacket>))0x027839A0)(this, arg1);
    }
    void handleGameMode(mc_boost::shared_ptr<GameModePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<GameModePacket>))0x02783A8C)(this, arg1);
    }
    void handleMapSelectInfo(mc_boost::shared_ptr<MapSelectInfoPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<MapSelectInfoPacket>))0x02783B78)(this, arg1);
    }
    void handlePlayerReady(mc_boost::shared_ptr<PlayerReadyPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<PlayerReadyPacket>))0x02783C64)(this, arg1);
    }
    void handlePowerup(mc_boost::shared_ptr<ClientboundPowerupPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundPowerupPacket>))0x02783D50)(this, arg1);
    }
    void handleDamageIndicator(mc_boost::shared_ptr<ClientboundDamageIndicatorPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundDamageIndicatorPacket>))0x02783E3C)(this, arg1);
    }
    void handleMiniGamePlayerSettingsUpdatePacket(mc_boost::shared_ptr<ClientboundMGPlayerSettingsUpdatePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundMGPlayerSettingsUpdatePacket>))0x02783F28)(this, arg1);
    }
    void handleAnimate(mc_boost::shared_ptr<ServerboundSwingPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundSwingPacket>))0x02784014)(this, arg1);
    }
    void handleChat(mc_boost::shared_ptr<ServerboundChatPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundChatPacket>))0x02784100)(this, arg1);
    }
    void handleChatAutoComplete(mc_boost::shared_ptr<ServerboundChatAutoCompletePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundChatAutoCompletePacket>))0x027841EC)(this, arg1);
    }
    void handleClientCommand(mc_boost::shared_ptr<ServerboundClientCommandPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundClientCommandPacket>))0x027842D8)(this, arg1);
    }
    void handleClientInformation(mc_boost::shared_ptr<ServerboundClientInformationPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundClientInformationPacket>))0x027842DC)(this, arg1);
    }
    void handleContainerAck(mc_boost::shared_ptr<ServerboundContainerAckPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundContainerAckPacket>))0x027843C8)(this, arg1);
    }
    void handleContainerButtonClick(mc_boost::shared_ptr<ServerboundContainerButtonClickPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundContainerButtonClickPacket>))0x027844B4)(this, arg1);
    }
    void handleContainerClick(mc_boost::shared_ptr<ServerboundContainerClickPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundContainerClickPacket>))0x027845A0)(this, arg1);
    }
    void handleContainerClose(mc_boost::shared_ptr<ServerboundContainerClosePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundContainerClosePacket>))0x0278468C)(this, arg1);
    }
    void handleCustomPayload(mc_boost::shared_ptr<ServerboundCustomPayloadPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundCustomPayloadPacket>))0x02784778)(this, arg1);
    }
    void handleInteract(mc_boost::shared_ptr<ServerboundInteractPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundInteractPacket>))0x02784864)(this, arg1);
    }
    void handleKeepAlive(mc_boost::shared_ptr<ServerboundKeepAlivePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundKeepAlivePacket>))0x02784950)(this, arg1);
    }
    void handleMovePlayer(mc_boost::shared_ptr<ServerboundMovePlayerPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundMovePlayerPacket>))0x02784A3C)(this, arg1);
    }
    void handlePlayerAbilities(mc_boost::shared_ptr<ServerboundPlayerAbilitiesPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundPlayerAbilitiesPacket>))0x02784B28)(this, arg1);
    }
    void handlePlayerAction(mc_boost::shared_ptr<ServerboundPlayerActionPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundPlayerActionPacket>))0x02784C14)(this, arg1);
    }
    void handlePlayerCommand(mc_boost::shared_ptr<ServerboundPlayerCommandPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundPlayerCommandPacket>))0x02784D00)(this, arg1);
    }
    void handlePlayerInput(mc_boost::shared_ptr<ServerboundPlayerInputPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundPlayerInputPacket>))0x02784DEC)(this, arg1);
    }
    void handlePreLogin(mc_boost::shared_ptr<ServerboundPreLoginPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundPreLoginPacket>))0x02784ED8)(this, arg1);
    }
    void handleSetCarriedItem(mc_boost::shared_ptr<ServerboundSetCarriedItemPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundSetCarriedItemPacket>))0x02784FC4)(this, arg1);
    }
    void handleSetCreativeModeSlot(mc_boost::shared_ptr<ServerboundSetCreativeModeSlotPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundSetCreativeModeSlotPacket>))0x027850B0)(this, arg1);
    }
    void handleSignUpdate(mc_boost::shared_ptr<ServerboundSignUpdatePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundSignUpdatePacket>))0x0278519C)(this, arg1);
    }
    void handleUseItemOn(mc_boost::shared_ptr<ServerboundUseItemOnPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundUseItemOnPacket>))0x02785288)(this, arg1);
    }
    void handleUseItem(mc_boost::shared_ptr<ServerboundUseItemPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundUseItemPacket>))0x02785374)(this, arg1);
    }
    void handleTeleportToEntityPacket(mc_boost::shared_ptr<ServerboundTeleportToEntityPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundTeleportToEntityPacket>))0x02785460)(this, arg1);
    }
    void handleResourcePackResponse(mc_boost::shared_ptr<ServerboundResourcePackPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundResourcePackPacket>))0x0278554C)(this, arg1);
    }
    void handlePaddleBoat(mc_boost::shared_ptr<ServerboundPaddleBoatPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundPaddleBoatPacket>))0x02785638)(this, arg1);
    }
    void handleMoveVehicle(mc_boost::shared_ptr<ServerboundMoveVehiclePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundMoveVehiclePacket>))0x02785724)(this, arg1);
    }
    void handleAcceptTeleportPacket(mc_boost::shared_ptr<ServerboundAcceptTeleportationPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ServerboundAcceptTeleportationPacket>))0x02785810)(this, arg1);
    }
    void handleCraftItem(mc_boost::shared_ptr<CraftItemPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<CraftItemPacket>))0x027858FC)(this, arg1);
    }
    void handleTradeItem(mc_boost::shared_ptr<TradeItemPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<TradeItemPacket>))0x027859E8)(this, arg1);
    }
    void handleDebugOptions(mc_boost::shared_ptr<DebugOptionsPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<DebugOptionsPacket>))0x02785AD4)(this, arg1);
    }
    void handleKickPlayer(mc_boost::shared_ptr<KickPlayerPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<KickPlayerPacket>))0x02785BC0)(this, arg1);
    }
    void handleGameCommand(mc_boost::shared_ptr<GameCommandPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<GameCommandPacket>))0x02785CAC)(this, arg1);
    }
    void handleVote(mc_boost::shared_ptr<VotePacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<VotePacket>))0x02785D98)(this, arg1);
    }
    void handleClientboundSetPlayerTeamPacket(mc_boost::shared_ptr<ClientboundSetPlayerTeamPacket> arg1)
    {
        ((void(*)(PacketListener*,mc_boost::shared_ptr<ClientboundSetPlayerTeamPacket>))0x02785E84)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(PacketListener*,bool))0x027CFA80)(this, disposing);
    }
};
MC_CHECK_SIZE(PacketListener, 0x8);

} // namespace mc
