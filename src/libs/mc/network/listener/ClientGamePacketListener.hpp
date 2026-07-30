#pragma once

#include "PacketListener.hpp"

namespace mc
{

class ClientGamePacketListener : public PacketListener
{
public:
    void handleAddEntity(mc_boost::shared_ptr<ClientboundAddEntityPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundAddEntityPacket>))0x02211ADC)(this, arg1);
    }
    void handleAddExperienceOrb(mc_boost::shared_ptr<ClientboundAddExperienceOrbPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundAddExperienceOrbPacket>))0x02211BC8)(this, arg1);
    }
    void handleAddGlobalEntity(mc_boost::shared_ptr<ClientboundAddGlobalEntityPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundAddGlobalEntityPacket>))0x02211CB4)(this, arg1);
    }
    void handleAddMob(mc_boost::shared_ptr<ClientboundAddMobPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundAddMobPacket>))0x02211DA0)(this, arg1);
    }
    void handleAddPainting(mc_boost::shared_ptr<ClientboundAddPaintingPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundAddPaintingPacket>))0x02211E8C)(this, arg1);
    }
    void handleAddPlayer(mc_boost::shared_ptr<ClientboundAddPlayerPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundAddPlayerPacket>))0x02211F78)(this, arg1);
    }
    void handleAnimate(mc_boost::shared_ptr<ClientboundAnimatePacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundAnimatePacket>))0x02212064)(this, arg1);
    }
    void handleBlockDestruction(mc_boost::shared_ptr<ClientboundBlockDestructionPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundBlockDestructionPacket>))0x02212150)(this, arg1);
    }
    void handleOpenSignEditor(mc_boost::shared_ptr<ClientboundOpenSignEditorPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundOpenSignEditorPacket>))0x0221223C)(this, arg1);
    }
    void handleBlockEntityData(mc_boost::shared_ptr<ClientboundBlockEntityDataPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundBlockEntityDataPacket>))0x02212328)(this, arg1);
    }
    void handleBlockEvent(mc_boost::shared_ptr<ClientboundBlockEventPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundBlockEventPacket>))0x02212414)(this, arg1);
    }
    void handleBlockUpdate(mc_boost::shared_ptr<ClientboundBlockUpdatePacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundBlockUpdatePacket>))0x02212500)(this, arg1);
    }
    void handleBlockRegionUpdate(mc_boost::shared_ptr<BlockRegionUpdatePacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<BlockRegionUpdatePacket>))0x022125EC)(this, arg1);
    }
    void handleChat(mc_boost::shared_ptr<ClientboundChatPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundChatPacket>))0x022126D8)(this, arg1);
    }
    void handleChatAutoComplete(mc_boost::shared_ptr<ClientboundChatAutoCompletePacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundChatAutoCompletePacket>))0x022127C4)(this, arg1);
    }
    void handleChunkBlocksUpdate(mc_boost::shared_ptr<ClientboundChunkBlocksUpdatePacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundChunkBlocksUpdatePacket>))0x022128B0)(this, arg1);
    }
    void handleMapItemData(mc_boost::shared_ptr<ClientboundMapItemDataPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundMapItemDataPacket>))0x0221299C)(this, arg1);
    }
    void handleContainerAck(mc_boost::shared_ptr<ClientboundContainerAckPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundContainerAckPacket>))0x02212A88)(this, arg1);
    }
    void handleContainerClose(mc_boost::shared_ptr<ClientboundContainerClosePacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundContainerClosePacket>))0x02212B74)(this, arg1);
    }
    void handleContainerContent(mc_boost::shared_ptr<ClientboundContainerSetContentPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundContainerSetContentPacket>))0x02212C60)(this, arg1);
    }
    void handleContainerOpen(mc_boost::shared_ptr<ClientboundContainerOpenPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundContainerOpenPacket>))0x02212D4C)(this, arg1);
    }
    void handleContainerSetData(mc_boost::shared_ptr<ClientboundContainerSetDataPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundContainerSetDataPacket>))0x02212E38)(this, arg1);
    }
    void handleContainerSetSlot(mc_boost::shared_ptr<ClientboundContainerSetSlotPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundContainerSetSlotPacket>))0x02212F24)(this, arg1);
    }
    void handleCustomPayload(mc_boost::shared_ptr<ClientboundCustomPayloadPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundCustomPayloadPacket>))0x02213010)(this, arg1);
    }
    void handleDisconnect(mc_boost::shared_ptr<DisconnectPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<DisconnectPacket>))0x022130FC)(this, arg1);
    }
    void handleEntityActionAtPosition(mc_boost::shared_ptr<ClientboundPlayerSleepPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundPlayerSleepPacket>))0x022131E8)(this, arg1);
    }
    void handleEntityEvent(mc_boost::shared_ptr<ClientboundEntityEventPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundEntityEventPacket>))0x022132D4)(this, arg1);
    }
    void handleEntityLinkPacket(mc_boost::shared_ptr<ClientboundSetEntityLinkPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetEntityLinkPacket>))0x022133C0)(this, arg1);
    }
    void handleExplosion(mc_boost::shared_ptr<ClientboundExplodePacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundExplodePacket>))0x022134AC)(this, arg1);
    }
    void handleGameEvent(mc_boost::shared_ptr<ClientboundGameEventPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundGameEventPacket>))0x02213598)(this, arg1);
    }
    void handleKeepAlive(mc_boost::shared_ptr<ClientboundKeepAlivePacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundKeepAlivePacket>))0x02213684)(this, arg1);
    }
    void handleLevelEvent(mc_boost::shared_ptr<ClientboundLevelEventPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundLevelEventPacket>))0x02213770)(this, arg1);
    }
    void handleLogin(mc_boost::shared_ptr<ClientboundLoginPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundLoginPacket>))0x0221385C)(this, arg1);
    }
    void handleMoveEntity(mc_boost::shared_ptr<ClientboundMoveEntityPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundMoveEntityPacket>))0x02213948)(this, arg1);
    }
    void handleMovePlayer(mc_boost::shared_ptr<ClientboundPlayerPositionPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundPlayerPositionPacket>))0x02213A34)(this, arg1);
    }
    void handleParticleEvent(mc_boost::shared_ptr<ClientboundLevelParticlesPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundLevelParticlesPacket>))0x02213B20)(this, arg1);
    }
    void handlePlayerAbilities(mc_boost::shared_ptr<ClientboundPlayerAbilitiesPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundPlayerAbilitiesPacket>))0x02213C0C)(this, arg1);
    }
    void handlePlayerInfo(mc_boost::shared_ptr<PlayerInfoPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<PlayerInfoPacket>))0x02213CF8)(this, arg1);
    }
    void handleRemoveEntity(mc_boost::shared_ptr<ClientboundRemoveEntitiesPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundRemoveEntitiesPacket>))0x02213DE4)(this, arg1);
    }
    void handleRemoveMobEffect(mc_boost::shared_ptr<ClientboundRemoveMobEffectPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundRemoveMobEffectPacket>))0x02213ED0)(this, arg1);
    }
    void handleRespawn(mc_boost::shared_ptr<ClientboundRespawnPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundRespawnPacket>))0x02213FBC)(this, arg1);
    }
    void handleRotateMob(mc_boost::shared_ptr<ClientboundRotateHeadPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundRotateHeadPacket>))0x022140A8)(this, arg1);
    }
    void handleSetCarriedItem(mc_boost::shared_ptr<ClientboundSetCarriedItemPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetCarriedItemPacket>))0x02214194)(this, arg1);
    }
    void handleSetEntityData(mc_boost::shared_ptr<ClientboundSetEntityDataPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetEntityDataPacket>))0x02214280)(this, arg1);
    }
    void handleSetEntityMotion(mc_boost::shared_ptr<ClientboundSetEntityMotionPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetEntityMotionPacket>))0x0221436C)(this, arg1);
    }
    void handleSetEquippedItem(mc_boost::shared_ptr<ClientboundSetEquippedItemPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetEquippedItemPacket>))0x02214458)(this, arg1);
    }
    void handleSetExperience(mc_boost::shared_ptr<ClientboundSetExperiencePacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetExperiencePacket>))0x02214544)(this, arg1);
    }
    void handleSetHealth(mc_boost::shared_ptr<ClientboundSetHealthPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetHealthPacket>))0x02214630)(this, arg1);
    }
    void handleSetPlayerTeamPacket(mc_boost::shared_ptr<ClientboundSetPlayerTeamPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetPlayerTeamPacket>))0x0221471C)(this, arg1);
    }
    void handleSetSpawn(mc_boost::shared_ptr<ClientboundSetSpawnPositionPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetSpawnPositionPacket>))0x02214808)(this, arg1);
    }
    void handleSetTime(mc_boost::shared_ptr<ClientboundSetTimePacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetTimePacket>))0x022148F4)(this, arg1);
    }
    void handleSoundEvent(mc_boost::shared_ptr<ClientboundSoundPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSoundPacket>))0x022149E0)(this, arg1);
    }
    void handleTakeItemEntity(mc_boost::shared_ptr<ClientboundTakeItemEntityPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundTakeItemEntityPacket>))0x02214ACC)(this, arg1);
    }
    void handleTeleportEntity(mc_boost::shared_ptr<ClientboundTeleportEntityPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundTeleportEntityPacket>))0x02214BB8)(this, arg1);
    }
    void handleUpdateAttributes(mc_boost::shared_ptr<ClientboundUpdateAttributesPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundUpdateAttributesPacket>))0x02214CA4)(this, arg1);
    }
    void handleUpdateMobEffect(mc_boost::shared_ptr<ClientboundUpdateMobEffectPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundUpdateMobEffectPacket>))0x02214D90)(this, arg1);
    }
    void handlePlayerCombat(mc_boost::shared_ptr<ClientboundPlayerCombatPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundPlayerCombatPacket>))0x02214E7C)(this, arg1);
    }
    void handleChangeDifficulty(mc_boost::shared_ptr<ClientboundChangeDifficultyPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundChangeDifficultyPacket>))0x02214F68)(this, arg1);
    }
    void handleSetCamera(mc_boost::shared_ptr<ClientboundSetCameraPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetCameraPacket>))0x02215054)(this, arg1);
    }
    void handleSetBorder(mc_boost::shared_ptr<ClientboundSetBorderPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetBorderPacket>))0x02215140)(this, arg1);
    }
    void handleSetTitles(mc_boost::shared_ptr<ClientboundSetTitlesPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundSetTitlesPacket>))0x0221522C)(this, arg1);
    }
    void handleTabListCustomisation(mc_boost::shared_ptr<ClientboundTabListPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundTabListPacket>))0x02215318)(this, arg1);
    }
    void handleResourcePack(mc_boost::shared_ptr<ClientboundResourcePackPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundResourcePackPacket>))0x02215404)(this, arg1);
    }
    void handleBossUpdate(mc_boost::shared_ptr<ClientboundBossEventPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundBossEventPacket>))0x022154F0)(this, arg1);
    }
    void handleDamageIndicator(mc_boost::shared_ptr<ClientboundDamageIndicatorPacket> arg1)
    {
        ((void(*)(ClientGamePacketListener*,mc_boost::shared_ptr<ClientboundDamageIndicatorPacket>))0x022155DC)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ClientGamePacketListener*,bool))0x0228025C)(this, disposing);
    }
};
	
} // namespace mc
