#pragma once

#include "EntityTickCache.hpp"
#include <libs/mc/world/level/material/PushReaction.hpp>
#include <libs/mc/util/not_null_ptr.hpp>
#include <libs/mc/util/Vec3.hpp>
#include <libs/mc/internal/common.h>
#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/std/string.hpp>


#include <algorithm>

namespace mstd { template <typename T> class vector; }

namespace mc
{

class AABB;
class EntityPos;
class Direction;
class Entity;
class Random;
class CompoundTag;
class Player;
class ServerPlayer;
class Rotation;
class Level;
class LightningBolt;
class LivingEntity;
class Explosion;
class Block;
class SoundEvent;
class BlockState;
class Material;
class DataFixerUpper;
class Item;
class ItemInstance;
class Team;
class Mirror;
class EGameCommand;
class EntityDataAccessor_Base;
class EntityTooltipDataHolder;
class EquipmentSlot;
class DamageSource;

} // namespace mc

namespace mc_vtbl
{

struct VTable_Entity_Functions
{
    MC_VFUNC(unsigned long long, mc::Entity, GetType__Fv);
    MC_VFUNC(void, mc::Entity, __dt__Fv, bool);
    MC_VFUNC(void, mc::Entity, fjDerivedCtorCalls__Fv);
    MC_VFUNC(void, mc::Entity, kill__Fv);
    MC_VFUNC(void, mc::Entity, defineSynchedData__Fv);
    MC_VFUNC(void, mc::Entity, resetPos__Fv);
    MC_VFUNC(void, mc::Entity, remove__Fv);
    MC_VFUNC(void, mc::Entity, setDropContainerContent__Fb, bool);
    MC_VFUNC(void, mc::Entity, setSize__FfT1);
    MC_VFUNC(void, mc::Entity, setPos__FdN21);
    MC_VFUNC(void, mc::Entity, tick__Fv);
    MC_VFUNC(void, mc::Entity, baseTick__Fv);
    MC_VFUNC(void, mc::Entity, processDimensionDelay__Fv);
    MC_VFUNC(void, mc::Entity, getPortalWaitTime__Fv);
    MC_VFUNC(void, mc::Entity, setSecondsOnFire__Fi);
    MC_VFUNC(void, mc::Entity, clearFire__Fv);
    MC_VFUNC(void, mc::Entity, outOfWorld__Fv);
    MC_VFUNC(void, mc::Entity, move__F9MoverTypedN22b);
    MC_VFUNC(void, mc::Entity, updateDeltaAfterMove__FP5BlockdN22RdN25);
    MC_VFUNC(void, mc::Entity, setLocationFromBoundingbox__Fv);
    MC_VFUNC(void, mc::Entity, getSwimSound__Fv);
    MC_VFUNC(void, mc::Entity, getSwimSplashSound__Fv);
    MC_VFUNC(void, mc::Entity, getHeavySplashSound__Fv);
    MC_VFUNC(void, mc::Entity, checkInsideBlocks__Fv);
    MC_VFUNC(void, mc::Entity, onInsideBlock__FPC10BlockState);
    MC_VFUNC(void, mc::Entity, playStepSound__FRC8BlockPosP5Block);
    MC_VFUNC(void, mc::Entity, playUnderwaterSound__FRC8BlockPosP5Block);
    MC_VFUNC(void, mc::Entity, playFlySound__Ff);
    MC_VFUNC(void, mc::Entity, makeFlySound__Fv);
    MC_VFUNC(void, mc::Entity, playSound__FPC10SoundEventfT2);
    MC_VFUNC(bool, mc::Entity, isSilent__Fv);
    MC_VFUNC(void, mc::Entity, setSilent__Fb, bool);
    MC_VFUNC(bool, mc::Entity, isNoGravity__Fv);
    MC_VFUNC(void, mc::Entity, setNoGravity__Fb, bool);
    MC_VFUNC(bool, mc::Entity, isMoving__Fv);
    MC_VFUNC(void, mc::Entity, setMoving__Fb, bool);
    MC_VFUNC(void, mc::Entity, makeStepSound__Fv);
    MC_VFUNC(void, mc::Entity, checkFallDamage__FdbP5BlockRC8BlockPos);
    MC_VFUNC(void, mc::Entity, getCollideBox__Fv);
    MC_VFUNC(void, mc::Entity, burn__Fi);
    MC_VFUNC(void, mc::Entity, causeFallDamage__FfT1);
    MC_VFUNC(bool, mc::Entity, isInWater__Fv);
    MC_VFUNC(void, mc::Entity, headInWater__Fv);
    MC_VFUNC(bool, mc::Entity, isOverWater__Fv);
    MC_VFUNC(void, mc::Entity, updateInWaterState__Fv);
    MC_VFUNC(void, mc::Entity, doWaterSplashEffect__Fv);
    MC_VFUNC(void, mc::Entity, updateSprintingState__Fv);
    MC_VFUNC(void, mc::Entity, doSprintParticleEffect__Fv);
    MC_VFUNC(bool, mc::Entity, isUnderLiquid__FP8Material);
    MC_VFUNC(bool, mc::Entity, isInLiquid__FP8MaterialP4Vec3);
    MC_VFUNC(void, mc::Entity, getLightColor__Fv);
    MC_VFUNC(void, mc::Entity, getBrightness__Fv);
    MC_VFUNC(void, mc::Entity, setLevel__FP5Level);
    MC_VFUNC(void, mc::Entity, moveTo__FdN21fT4);
    MC_VFUNC(void, mc::Entity, playerTouch__FQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::Entity, push__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, push__FdN21);
    MC_VFUNC(void, mc::Entity, markHurt__Fv);
    MC_VFUNC(void, mc::Entity, hurt__FPC12DamageSourcef);
    MC_VFUNC(void, mc::Entity, getViewVector__Ff);
    MC_VFUNC(bool, mc::Entity, isPickable__Fv);
    MC_VFUNC(bool, mc::Entity, isPushable__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, awardKillScore__FQ2_5boost25shared_ptr__tm__8_6EntityiPC12DamageSource);
    MC_VFUNC(void, mc::Entity, shouldRender__FdN21);
    MC_VFUNC(void, mc::Entity, shouldRender__Fd);
    MC_VFUNC(void, mc::Entity, shouldRenderAtSqrDistance__Fd);
    MC_VFUNC(void, mc::Entity, save__FP11CompoundTag);
    MC_VFUNC(void, mc::Entity, load__FP11CompoundTag);
    MC_VFUNC(bool, mc::Entity, shouldTick__Fv);
    MC_VFUNC(void, mc::Entity, repositionEntityAfterLoad__Fv);
    MC_VFUNC(void, mc::Entity, readAdditionalSaveData__FP11CompoundTag);
    MC_VFUNC(void, mc::Entity, addAdditonalSaveData__FP11CompoundTag);
    MC_VFUNC(void, mc::Entity, readAdditionContructionTag__FP11CompoundTag);
    MC_VFUNC(void, mc::Entity, getAdditionContructionTag__Fv);
    MC_VFUNC(void, mc::Entity, spawnAtLocation__FP4Itemi);
    MC_VFUNC(void, mc::Entity, spawnAtLocation__FP4Itemif);
    MC_VFUNC(void, mc::Entity, spawnAtLocation__F35not_null_ptr__tm__15_12ItemInstancef);
    MC_VFUNC(void, mc::Entity, isAlive__Fv);
    MC_VFUNC(void, mc::Entity, isInWall__Fv);
    MC_VFUNC(void, mc::Entity, interact__FRCQ2_5boost25shared_ptr__tm__8_6PlayerQ2_15InteractionHand16EInteractionHand);
    MC_VFUNC(void, mc::Entity, getCollideAgainstBox__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, rideTick__Fv);
    MC_VFUNC(void, mc::Entity, positionRider__FRCQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, onPassengerTurned__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, getRidingHeight__Fv);
    MC_VFUNC(void, mc::Entity, getRideHeight__Fv);
    MC_VFUNC(void, mc::Entity, showVehicleHealth__Fv);
    MC_VFUNC(void, mc::Entity, startRiding__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, startRiding__FQ2_5boost25shared_ptr__tm__8_6Entityb);
    MC_VFUNC(void, mc::Entity, GetInteractTooltip__FRC23EntityTooltipDataHolder);
    MC_VFUNC(void, mc::Entity, GetHitTooltip__FRC23EntityTooltipDataHolder);
    MC_VFUNC(void, mc::Entity, HideUseTooltips__Fv);
    MC_VFUNC(void, mc::Entity, canRide__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, ejectPassengers__Fv);
    MC_VFUNC(void, mc::Entity, stopRiding__Fv);
    MC_VFUNC(void, mc::Entity, stopRidingBeforeTeleport__Fv);
    MC_VFUNC(void, mc::Entity, addPassenger__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, removePassenger__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, canAddPassenger__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, lerpTo__FdN21fT4ib);
    MC_VFUNC(float, mc::Entity, getPickRadius__Fv);
    MC_VFUNC(void, mc::Entity, getLookAngle__Fv);
    MC_VFUNC(void, mc::Entity, getRotationVector__Fv);
    MC_VFUNC(void, mc::Entity, getForward__Fv);
    MC_VFUNC(void, mc::Entity, handleInsidePortal__FRC8BlockPos);
    MC_VFUNC(void, mc::Entity, getDimensionChangingDelay__Fv);
    MC_VFUNC(void, mc::Entity, lerpMotion__FdN21);
    MC_VFUNC(void, mc::Entity, handleEntityEvent__FUci);
    MC_VFUNC(void, mc::Entity, animateHurt__Fv);
    MC_VFUNC(void, mc::Entity, getHandSlots__Fv);
    MC_VFUNC(void, mc::Entity, getArmorSlots__Fv);
    MC_VFUNC(void, mc::Entity, getAllSlots__Fv);
    MC_VFUNC(void, mc::Entity, setItemSlot__FPC13EquipmentSlot35not_null_ptr__tm__15_12ItemInstance, mc::EquipmentSlot const*, mc::not_null_ptr<mc::ItemInstance>);
    MC_VFUNC(bool, mc::Entity, isOnFire__Fv);
    MC_VFUNC(bool, mc::Entity, isPassenger__Fv);
    MC_VFUNC(bool, mc::Entity, isVehicle__Fv);
    MC_VFUNC(bool, mc::Entity, isSneaking__Fv);
    MC_VFUNC(void, mc::Entity, setSneaking__Fb, bool);
    MC_VFUNC(bool, mc::Entity, isIdle__Fv);
    MC_VFUNC(void, mc::Entity, setIsIdle__Fb, bool);
    MC_VFUNC(bool, mc::Entity, isSprinting__Fv);
    MC_VFUNC(void, mc::Entity, setSprinting__Fb, bool);
    MC_VFUNC(bool, mc::Entity, isSwimming__Fv);
    MC_VFUNC(bool, mc::Entity, isSwimmer__Fv);
    MC_VFUNC(void, mc::Entity, startSwimming__Fv);
    MC_VFUNC(void, mc::Entity, stopSwimming__Fv);
    MC_VFUNC(void, mc::Entity, setSwimmer__Fb, bool);
    MC_VFUNC(void, mc::Entity, setDamageNearbyMobs__Fb, bool);
    MC_VFUNC(void, mc::Entity, getDamageNearbyMobs__Fv);
    MC_VFUNC(bool, mc::Entity, isGlowing__Fv);
    MC_VFUNC(void, mc::Entity, setGlowing__Fb, bool);
    MC_VFUNC(bool, mc::Entity, isInvisible__Fv);
    MC_VFUNC(bool, mc::Entity, isInvisibleTo__FQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::Entity, getTeam__Fv);
    MC_VFUNC(bool, mc::Entity, isAlliedTo__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(bool, mc::Entity, isAlliedTo__FP4Team);
    MC_VFUNC(void, mc::Entity, setInvisible__Fb, bool);
    MC_VFUNC(bool, mc::Entity, ShouldRenderShadow__Fv);
    MC_VFUNC(bool, mc::Entity, canFly__Fv);
    MC_VFUNC(void, mc::Entity, getAttachPos__FQ2_6Entity15EEntityLocationf);
    MC_VFUNC(void, mc::Entity, getMaxAirSupply__Fv);
    MC_VFUNC(void, mc::Entity, setAirSupply__Fi);
    MC_VFUNC(void, mc::Entity, thunderHit__FPC13LightningBolt);
    MC_VFUNC(void, mc::Entity, onAboveBubbleCol__Fb, bool);
    MC_VFUNC(void, mc::Entity, killed__FQ2_5boost33shared_ptr__tm__15_12LivingEntity);
    MC_VFUNC(void, mc::Entity, checkInBlock__FdN21);
    MC_VFUNC(void, mc::Entity, spawnEatParticles__FRC12ItemInstancei);
    MC_VFUNC(void, mc::Entity, makeStuckInWeb__Fv);
    MC_VFUNC(void, mc::Entity, getName__Fv, const mstd::wstring&);
    MC_VFUNC(bool, mc::Entity, isInvulnerableTo__FPC12DamageSource);
    MC_VFUNC(bool, mc::Entity, isInvulnerable__Fv);
    MC_VFUNC(void, mc::Entity, setInvulnerable__Fb, bool);
    MC_VFUNC(void, mc::Entity, getSubEntities__Fv);
    MC_VFUNC(bool, mc::Entity, is__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, getYHeadRot__Fv);
    MC_VFUNC(void, mc::Entity, setYHeadRot__Ff);
    MC_VFUNC(void, mc::Entity, setYBodyRot__Ff);
    MC_VFUNC(bool, mc::Entity, isAttackable__Fv);
    MC_VFUNC(void, mc::Entity, skipAttackInteraction__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, copyPosition__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, changeDimension__Fi);
    MC_VFUNC(void, mc::Entity, canChangeDimensions__Fv);
    MC_VFUNC(void, mc::Entity, getBlockExplosionResistance__FP9ExplosionP5LevelRC8BlockPos);
    MC_VFUNC(bool, mc::Entity, shouldBlockExplode__FP9ExplosionP5LevelRC8BlockPosf);
    MC_VFUNC(void, mc::Entity, getMaxFallDistance__Fv);
    MC_VFUNC(void, mc::Entity, getPortalEntranceBlock__Fv);
    MC_VFUNC(void, mc::Entity, getPortalEntranceOffset__Fv);
    MC_VFUNC(void, mc::Entity, getPortalEntranceForwards__Fv);
    MC_VFUNC(bool, mc::Entity, isIgnoringBlockTriggers__Fv);
    MC_VFUNC(void, mc::Entity, displayFireAnimation__Fv);
    MC_VFUNC(void, mc::Entity, setUUID__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w);
    MC_VFUNC(void, mc::Entity, getUUID__Fv, const mstd::wstring&);
    MC_VFUNC(void, mc::Entity, getStringUUID__Fv, const mstd::wstring&);
    MC_VFUNC(bool, mc::Entity, isPushedByWater__Fv);
    MC_VFUNC(void, mc::Entity, getViewScale__Fv);
    MC_VFUNC(void, mc::Entity, setViewScale__Fd);
    MC_VFUNC(void, mc::Entity, getDisplayName__Fv, const mstd::wstring&);
    MC_VFUNC(void, mc::Entity, getNetworkName__Fv, const mstd::wstring&);
    MC_VFUNC(void, mc::Entity, setCustomName__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wT1b);
    MC_VFUNC(void, mc::Entity, getCustomName__Fv, const mstd::wstring&);
    MC_VFUNC(bool, mc::Entity, hasCustomName__Fv);
    MC_VFUNC(void, mc::Entity, setCustomNameVisible__Fb);
    MC_VFUNC(void, mc::Entity, isCustomNameVisible__Fv);
    MC_VFUNC(void, mc::Entity, teleportTo__FdN21);
    MC_VFUNC(bool, mc::Entity, shouldShowName__Fv);
    MC_VFUNC(void, mc::Entity, onSyncedDataUpdated__FPC23EntityDataAccessor_Base);
    MC_VFUNC(mc::Direction*, mc::Entity, getDirection__Fv);
    MC_VFUNC(void, mc::Entity, getMotionDirection__Fv);
    MC_VFUNC(void, mc::Entity, broadcastToPlayer__FQ2_5boost33shared_ptr__tm__15_12ServerPlayer);
    MC_VFUNC(void, mc::Entity, getBoundingBoxForCulling__Fv);
    MC_VFUNC(void, mc::Entity, setBoundingBox__FP4AABB);
    MC_VFUNC(float, mc::Entity, getEyeHeight__Fv);
    MC_VFUNC(void, mc::Entity, setSlot__FiRC35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Entity, sendMessage__FQ2_21ClientboundChatPacket18EChatPacketMessagePiUiPQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wT3);
    MC_VFUNC(bool, mc::Entity, hasPermission__F12EGameCommand);
    MC_VFUNC(void, mc::Entity, getCommandSenderBlockPosition__Fv);
    MC_VFUNC(void, mc::Entity, getCommandSenderWorldPosition__Fv);
    MC_VFUNC(void, mc::Entity, getCommandSenderWorld__Fv);
    MC_VFUNC(void, mc::Entity, getCommandSenderEntity__Fv);
    MC_VFUNC(void, mc::Entity, isSendMessageEnabled__Fv);
    MC_VFUNC(void, mc::Entity, setCommandStats__FQ2_12CommandStats15CommandStatTypei);
    MC_VFUNC(void, mc::Entity, getServer__Fv);
    MC_VFUNC(void, mc::Entity, interactAt__FRCQ2_5boost25shared_ptr__tm__8_6PlayerP4Vec3Q2_15InteractionHand16EInteractionHand);
    MC_VFUNC(void, mc::Entity, ignoreExplosion__Fv);
    MC_VFUNC(void, mc::Entity, startSeenByPlayer__FQ2_5boost33shared_ptr__tm__15_12ServerPlayer);
    MC_VFUNC(void, mc::Entity, stopSeenByPlayer__FQ2_5boost33shared_ptr__tm__15_12ServerPlayer);
    MC_VFUNC(void, mc::Entity, rotate__FP8Rotation);
    MC_VFUNC(void, mc::Entity, mirror__FP6Mirror);
    MC_VFUNC(void, mc::Entity, onlyOpCanSetNbt__Fv);
    MC_VFUNC(void, mc::Entity, checkAndResetTeleportedFlag__Fv);
    MC_VFUNC(void, mc::Entity, getControllingPassenger__Fv);
    MC_VFUNC(void, mc::Entity, getPassengers__Fv);
    MC_VFUNC(bool, mc::Entity, hasPassenger__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(bool, mc::Entity, hasPassenger__FUL);
    MC_VFUNC(void, mc::Entity, __CPR215__fillIndirectPassengers__FULPQ2_3std170set__tm__158_Q2_5boost25shared_ptr__tm__8_J24JQ2_3std49less__tm__37_Q2_J61JJ67JQ2_3std54allocator__tm__J113J);
    MC_VFUNC(void, mc::Entity, getIndirectPassengers__FUL);
    MC_VFUNC(void, mc::Entity, getIndirectPassengers__Fv);
    MC_VFUNC(void, mc::Entity, getRootVehicle__Fv);
    MC_VFUNC(bool, mc::Entity, isPassengerOfSameVehicle__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(bool, mc::Entity, hasIndirectPassenger__FQ2_5boost25shared_ptr__tm__8_6Entity, mc_boost::shared_ptr<mc::Entity>);
    MC_VFUNC(bool, mc::Entity, hasIndirectPassenger__FUL, unsigned long long);
    MC_VFUNC(bool, mc::Entity, isControlledByLocalInstance__Fv);
    MC_VFUNC(void, mc::Entity, getVehicle__Fv);
    MC_VFUNC(mc::PushReaction, mc::Entity, getPistonPushReaction__Fv);
    MC_VFUNC(void, mc::Entity, getSoundSource__Fv);
    MC_VFUNC(bool, mc::Entity, isCreative__Fv);
    MC_VFUNC(bool, mc::Entity, isDespawnProtected__Fv);
    MC_VFUNC(void, mc::Entity, setDespawnProtected__Fv);
    MC_VFUNC(bool, mc::Entity, couldWander__Fv);
    MC_VFUNC(bool, mc::Entity, canCreateParticles__Fv);
    MC_VFUNC(void, mc::Entity, stopCurrentLerp__Fv);
    MC_VFUNC(void, mc::Entity, PositionLocked__Fv);
    MC_VFUNC(void, mc::Entity, SetPositionLocked__Fb, bool);
    MC_VFUNC(void, mc::Entity, TakeGlideCollisionDamage__Fv);
    MC_VFUNC(void, mc::Entity, SetGlideCollisionDamage__Fb);
    MC_VFUNC(void, mc::Entity, GetLiftForceModifier__Fv);
    MC_VFUNC(void, mc::Entity, SetLiftForceModifier__Fd);
    MC_VFUNC(void, mc::Entity, onLoadedFromSave__Fv);
    MC_VFUNC(bool, mc::Entity, isUsingItemFlag__Fv);
    MC_VFUNC(void, mc::Entity, setUsingItemFlag__Fb, bool);
    MC_VFUNC(void, mc::Entity, DoAutoAttackOnTouch__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Entity, startSpinAttack__Fv);
    MC_VFUNC(void, mc::Entity, stopSpinAttack__Fv);
    MC_VFUNC(void, mc::Entity, tickLeash__Fv);
    MC_VFUNC(void, mc::Entity, dropLeash__FbT1);
    MC_VFUNC(void, mc::Entity, canBeLeashed__FRCQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(bool, mc::Entity, isLeashed__Fv);
    MC_VFUNC(void, mc::Entity, getLeashHolder__Fv);
    MC_VFUNC(bool, mc::Entity, isLeashedToPlayer__FRCQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::Entity, setLeashedTo__FQ2_5boost25shared_ptr__tm__8_6Entityb);
    MC_VFUNC(void, mc::Entity, restoreLeashFromSave__Fv);
};

struct VTable_Entity : public mc_ghs::VTable, public VTable_Entity_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class Entity : public UseInternalAllocator
{
public:
    enum class EEntityLocation
    {
    };

	mc_boost::shared_ptr<Entity> entity;
    mc_ghs::VTable *vtableGhs;
    unsigned int entity_id;
    bool preventEntitySpawning;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    EntityTickCache tickCache;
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
    mc_boost::shared_ptr<Entity> vehicle;
    unsigned int field_0xF4;
    Level *level;
    unsigned int field_0xFC;
    Vec3 prevPos;
    Vec3 position;
    Vec3 motion;
    float yaw;
	float pitch;
    float yaw_old;
    float pitch_old;
    AABB *boundingBox;
	bool onGround;
    bool collidedHorizontally;
    bool collidedVertically;
    bool collided;
    bool hurting;
    unsigned int field_0x164;
    unsigned int field_0x168;
    unsigned int field_0x16C;
    unsigned int field_0x170;
    unsigned int field_0x174;
    unsigned int field_0x178;
    unsigned int field_0x17C;
    unsigned int field_0x180;
    unsigned int field_0x184;
    unsigned int field_0x188;
    unsigned int field_0x18C;
    unsigned int field_0x190;
    bool VelocityChanged;
    bool isInWeb;
    bool isOutsideBorder;
    // float eyeHeight;
    bool m_isAlive;
    float width;
    float height;
    float prevDistanceWalkedModified;
    float distanceWalkedModified;
    float distanceWalkedOnStepModified;
    float fallDistance;
    unsigned int field_0x1B0;
    unsigned int nextStepDistance;
    float nextFlap;
    unsigned int field_0x1BC;
    double lastTickPosX;
    double lastTickPosY;
    double lastTickPosZ;
    float stepHeight;
    bool noClip;
    float entityCollisionReduction;
    unsigned int rand; // Random
    unsigned int ticksExisted;
    bool inWater;
	bool m_headInWater;
    unsigned int field_0x1F0;
    unsigned int field_0x1F4;
    unsigned int field_0x1F8;
    unsigned int field_0x1FC;
    unsigned int field_0x200;
    unsigned int chunkCoordX;
    unsigned int chunkCoordY;
    unsigned int chunkCoordZ;
    unsigned int field_0x210;
    unsigned int field_0x214;
    unsigned int field_0x218;
    unsigned int field_0x21C;
    unsigned int field_0x220;
    unsigned int field_0x224;
    unsigned int field_0x228;
    unsigned int field_0x22C;
    unsigned int field_0x230;
    unsigned int field_0x234;
    unsigned int field_0x238;
    unsigned int field_0x23C;
    unsigned int field_0x240;
    unsigned int field_0x244;
	unsigned int field_0x248;
	unsigned int field_0x24C;
    unsigned int field_0x250;
    unsigned int field_0x254;
    unsigned int field_0x258;
    unsigned int field_0x25C;
    unsigned int field_0x260;
    unsigned int field_0x264;
    unsigned int field_0x268;
    unsigned int nnidWchar;
    unsigned int field_0x270;
    unsigned int field_0x274;
    unsigned int field_0x278;
    unsigned int field_0x27C;
    unsigned int field_0x280;
    unsigned int field_0x284;
    unsigned int field_0x288;
    unsigned int field_0x28C;
    unsigned int field_0x290;
    unsigned int field_0x294;
    unsigned int field_0x298;
    unsigned int field_0x29C;
    unsigned int field_0x2A0;
    unsigned int field_0x2A4;
    unsigned int field_0x2A8;
    unsigned int field_0x2AC;
    unsigned int field_0x2B0;
    unsigned int field_0x2B4;
    unsigned int field_0x2B8;
    unsigned int field_0x2BC;
    unsigned int field_0x2C0;
    unsigned int field_0x2C4;
    unsigned int field_0x2C8;
    unsigned int field_0x2CC;
    unsigned int field_0x2D0;
    unsigned int field_0x2D4;
    unsigned int field_0x2D8;
    unsigned int field_0x2DC;
    unsigned int field_0x2E0;
    unsigned int field_0x2E4;
    unsigned int field_0x2E8;
    unsigned int field_0x2EC;
    unsigned int field_0x2F0;
    unsigned int field_0x2F4;
    unsigned int field_0x2F8;
    unsigned int field_0x2FC;
    unsigned int field_0x300;
    unsigned int field_0x304;
    unsigned int field_0x308;
    unsigned int field_0x30C;
    unsigned int field_0x310;
    unsigned int field_0x314;
    unsigned int field_0x318;
    unsigned int field_0x31C;
    unsigned int field_0x320;
    unsigned int field_0x324;
    unsigned int field_0x328;
    unsigned int field_0x32C;
    unsigned int field_0x330;
    unsigned int field_0x334;
    unsigned int field_0x338;
    unsigned int field_0x33C;
    unsigned int field_0x340;
    unsigned int field_0x344;
    mc_ghs::VTable *vtable;
    unsigned int field_0x34C;

    template<class T> mc_boost::shared_ptr<T> getClosestEntity(mstd::vector<mc_boost::shared_ptr<T>>& entities, float maxRange, float maxAngle = 3.14159265358979323846f, float heightOffset = 0.0f, bool prioritizeAngle = false);
    void lookAt(const Vec3& targetPosition, float speed = 1.0f, float heightOffset = 0.0f, double g = 0.0, double v_0 = 1.0);

    mstd::wstring *createDisplayName();
    std::string getDisplayName();
    
    BlockPos getBlockPos() const
    {
        return tickCache.currentBlockPosition;
    }

    mc_vtbl::VTable_Entity *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_Entity*>(vtable);
    }

    static bool instanceof(mc_boost::shared_ptr<Entity> const &arg1, unsigned long long arg2)
    {
        return ((bool(*)(mc_boost::shared_ptr<Entity> const&,unsigned long long))0x0200FBB0)(arg1, arg2);
    }
    void readAdditionContructionTag(CompoundTag *arg1)
    {
        ((void(*)(Entity*,CompoundTag*))0x020B13F8)(this, arg1);
    }
    bool PositionLocked()
    {
        return ((bool(*)(Entity*))0x020B13FC)(this);
    }
    void SetPositionLocked(bool arg1)
    {
        ((void(*)(Entity*,bool))0x020B1404)(this, arg1);
    }
    void TakeGlideCollisionDamage()
    {
        ((void(*)(Entity*))0x020B1408)(this);
    }
    void SetGlideCollisionDamage(bool arg1)
    {
        ((void(*)(Entity*,bool))0x020B1410)(this, arg1);
    }
    void GetLiftForceModifier()
    {
        ((void(*)(Entity*))0x020B1414)(this);
    }
    void SetLiftForceModifier(double arg1)
    {
        ((void(*)(Entity*,double))0x020B1420)(this, arg1);
    }
    void onLoadedFromSave()
    {
        ((void(*)(Entity*))0x020B1424)(this);
    }
    bool isUsingItemFlag()
    {
        return ((bool(*)(Entity*))0x020B1428)(this);
    }
    void setUsingItemFlag(bool arg1)
    {
        ((void(*)(Entity*,bool))0x020B1430)(this, arg1);
    }
    void startSpinAttack()
    {
        ((void(*)(Entity*))0x020B1434)(this);
    }
    void stopSpinAttack()
    {
        ((void(*)(Entity*))0x020B1440)(this);
    }
    void freeSmallId(int arg1)
    {
        ((void(*)(Entity*,int))0x02316BD8)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Entity*,bool))0x02317F34)(this, disposing);
    }
    void sendMessage(MC_UNDEFINED_TYPE(ClientboundChatPacket::EChatPacketMessage) arg1, int *arg2, unsigned int arg3, std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>> *arg4, unsigned int arg5)
    {
        ((void(*)(Entity*,MC_UNDEFINED_TYPE(ClientboundChatPacket::EChatPacketMessage),int*,unsigned int,std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>*,unsigned int))0x023183F0)(this, arg1, arg2, arg3, arg4, arg5);
    }
    bool hasPermission(MC_UNDEFINED_TYPE(EGameCommand) arg1)
    {
        return ((bool(*)(Entity*,MC_UNDEFINED_TYPE(EGameCommand)))0x02318408)(this, arg1);
    }
    //void getDisplayName(const mstd::wstring &name)
    //{
    //    ((void(*)(Entity*,const mstd::wstring&))0x02318424)(this, name);
    //}
    void getCommandSenderBlockPosition()
    {
        ((void(*)(Entity*))0x02318448)(this);
    }
    void getCommandSenderWorldPosition()
    {
        ((void(*)(Entity*))0x023184C8)(this);
    }
    void getCommandSenderWorld()
    {
        ((void(*)(Entity*))0x023184F8)(this);
    }
    void getCommandSenderEntity()
    {
        ((void(*)(Entity*))0x023185E4)(this);
    }
    bool isSendMessageEnabled()
    {
        return ((bool(*)(Entity*))0x02318778)(this);
    }
    void setCommandStats(MC_UNDEFINED_TYPE(CommandStats::CommandStatType) arg1, int arg2)
    {
        ((void(*)(Entity*,MC_UNDEFINED_TYPE(CommandStats::CommandStatType),int))0x02318794)(this, arg1, arg2);
    }
    void getServer()
    {
        ((void(*)(Entity*))0x02318A50)(this);
    }
    void distanceToSqr(double arg1, double arg2, double arg3)
    {
        ((void(*)(Entity*,double,double,double))0x0231DA48)(this, arg1, arg2, arg3);
    }
    bool hasCategory(MC_UNDEFINED_TYPE(EntityCategory::E_EntityCategory) arg1)
    {
        return ((bool(*)(Entity*,MC_UNDEFINED_TYPE(EntityCategory::E_EntityCategory)))0x023283E8)(this, arg1);
    }
    static void staticCtor()
    {
        ((void(*)())0x02328400)();
    }
    void getSmallId()
    {
        ((void(*)(Entity*))0x02328C5C)(this);
    }
    void _init(bool arg1, Level *arg2)
    {
        ((void(*)(Entity*,bool,Level*))0x02328D94)(this, arg1, arg2);
    }
    void setPos(double arg1, double arg2, double arg3)
    {
        ((void(*)(Entity*,double,double,double))0x023298E0)(this, arg1, arg2, arg3);
    }
    void getMaxAirSupply()
    {
        ((void(*)(Entity*))0x02329C04)(this);
    }
    static Entity *__ct(Entity *ptr, Level *arg2, bool arg3)
    {
        return ((Entity*(*)(Entity*,Level*,bool))0x02329E64)(ptr, arg2, arg3);
    }
    void fjDerivedCtorCalls()
    {
        ((void(*)(Entity*))0x0232A9B8)(this);
    }
    void fjCheckDerivedConstruction()
    {
        ((void(*)(Entity*))0x0232AA0C)(this);
    }
    void getId()
    {
        ((void(*)(Entity*))0x0232AA10)(this);
    }
    void setId(int arg1)
    {
        ((void(*)(Entity*,int))0x0232AA18)(this, arg1);
    }
    void kill()
    {
        ((void(*)(Entity*))0x0232B0D4)(this);
    }
    void getEntityData()
    {
        ((void(*)(Entity*))0x0232B0E4)(this);
    }
    void resetPos()
    {
        ((void(*)(Entity*))0x0232B180)(this);
    }
    void remove()
    {
        ((void(*)(Entity*))0x0232B538)(this);
    }
    void setDropContainerContent(bool arg1)
    {
        ((void(*)(Entity*,bool))0x0232B550)(this, arg1);
    }
    void setSize(float arg1, float arg2)
    {
        ((void(*)(Entity*,float,float))0x0232B554)(this, arg1, arg2);
    }
    void setRot(float arg1, float arg2)
    {
        ((void(*)(Entity*,float,float))0x0232B6E4)(this, arg1, arg2);
    }
    void setPos(EntityPos *arg1)
    {
        ((void(*)(Entity*,EntityPos*))0x0232B76C)(this, arg1);
    }
    void turn(float arg1, float arg2)
    {
        ((void(*)(Entity*,float,float))0x0232B82C)(this, arg1, arg2);
    }
    void interpolateTurn(float arg1, float arg2)
    {
        ((void(*)(Entity*,float,float))0x0232BAAC)(this, arg1, arg2);
    }
    void setSharedFlag(int arg1, bool arg2)
    {
        ((void(*)(Entity*,int,bool))0x0232BB18)(this, arg1, arg2);
    }
    void DamageNearbyMobs()
    {
        ((void(*)(Entity*))0x0232BB88)(this);
    }
    void tick()
    {
        ((void(*)(Entity*))0x0232BFA4)(this);
    }
    bool isInWaterOrRain()
    {
        return ((bool(*)(Entity*))0x0232C13C)(this);
    }
    bool isInWaterRainOrBubble()
    {
        return ((bool(*)(Entity*))0x0232C230)(this);
    }
    bool isInLava()
    {
        return ((bool(*)(Entity*))0x0232C2C8)(this);
    }
    void lavaHurt()
    {
        ((void(*)(Entity*))0x0232C334)(this);
    }
    void baseTick()
    {
        ((void(*)(Entity*))0x0232C3A4)(this);
    }
    void processDimensionDelay()
    {
        ((void(*)(Entity*))0x0232CD38)(this);
    }
    void getPortalWaitTime()
    {
        ((void(*)(Entity*))0x0232CD50)(this);
    }
    void setSecondsOnFire(int arg1)
    {
        ((void(*)(Entity*,int))0x0232CD58)(this, arg1);
    }
    void clearFire()
    {
        ((void(*)(Entity*))0x0232D008)(this);
    }
    void outOfWorld()
    {
        ((void(*)(Entity*))0x0232D014)(this);
    }
    bool isFree(AABB *arg1)
    {
        return ((bool(*)(Entity*,AABB*))0x0232D024)(this, arg1);
    }
    bool isFree(double arg1, double arg2, double arg3)
    {
        return ((bool(*)(Entity*,double,double,double))0x0232D264)(this, arg1, arg2, arg3);
    }
    void getPassengers()
    {
        ((void(*)(Entity*))0x0232D2B8)(this);
    }
    void move(MC_UNDEFINED_TYPE(MoverType) arg1, double arg2, double arg3, double arg4, bool arg5)
    {
        ((void(*)(Entity*,MC_UNDEFINED_TYPE(MoverType),double,double,double,bool))0x0232D4E0)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void updateDeltaAfterMove(Block *arg1, double arg2, double arg3, double arg4, double &arg5, double &arg6, double &arg7)
    {
        ((void(*)(Entity*,Block*,double,double,double,double&,double&,double&))0x0232FF4C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void setLocationFromBoundingbox()
    {
        ((void(*)(Entity*))0x023301A0)(this);
    }
    void getSwimSound()
    {
        ((void(*)(Entity*))0x023301E0)(this);
    }
    void getSwimSplashSound()
    {
        ((void(*)(Entity*))0x023301EC)(this);
    }
    void getHeavySplashSound()
    {
        ((void(*)(Entity*))0x023301F8)(this);
    }
    void checkInsideBlocks()
    {
        ((void(*)(Entity*))0x02330208)(this);
    }
    void onInsideBlock(BlockState const *arg1)
    {
        ((void(*)(Entity*,BlockState const*))0x023305C0)(this, arg1);
    }
    void getSkinAdjustments()
    {
        ((void(*)(Entity*))0x023305C4)(this);
    }
    void playStepSound(BlockPos const &arg1, Block *arg2)
    {
        ((void(*)(Entity*,BlockPos const&,Block*))0x023306BC)(this, arg1, arg2);
    }
    void playUnderwaterSound(BlockPos const &arg1, Block *arg2)
    {
        ((void(*)(Entity*,BlockPos const&,Block*))0x02330938)(this, arg1, arg2);
    }
    void playFlySound(float arg1)
    {
        ((void(*)(Entity*,float))0x02330FD4)(this, arg1);
    }
    void makeFlySound()
    {
        ((void(*)(Entity*))0x02330FE0)(this);
    }
    void playSoundToAllPlayers(SoundEvent const *arg1, float arg2, float arg3)
    {
        ((void(*)(Entity*,SoundEvent const*,float,float))0x02330FE8)(this, arg1, arg2, arg3);
    }
    void playSound(SoundEvent const *arg1, float arg2, float arg3)
    {
        ((void(*)(Entity*,SoundEvent const*,float,float))0x023310E0)(this, arg1, arg2, arg3);
    }
    bool isSilent()
    {
        return ((bool(*)(Entity*))0x02331258)(this);
    }
    void setSilent(bool arg1)
    {
        ((void(*)(Entity*,bool))0x02331394)(this, arg1);
    }
    bool isNoGravity()
    {
        return ((bool(*)(Entity*))0x02331424)(this);
    }
    void setNoGravity(bool arg1)
    {
        ((void(*)(Entity*,bool))0x023314A4)(this, arg1);
    }
    bool isMoving()
    {
        return ((bool(*)(Entity*))0x02331534)(this);
    }
    void setMoving(bool arg1)
    {
        ((void(*)(Entity*,bool))0x023315B4)(this, arg1);
    }
    void makeStepSound()
    {
        ((void(*)(Entity*))0x02331644)(this);
    }
    void checkFallDamage(double arg1, bool arg2, Block *arg3, BlockPos const &arg4)
    {
        ((void(*)(Entity*,double,bool,Block*,BlockPos const&))0x0233164C)(this, arg1, arg2, arg3, arg4);
    }
    void getCollideBox()
    {
        ((void(*)(Entity*))0x023318C4)(this);
    }
    void burn(int arg1)
    {
        ((void(*)(Entity*,int))0x023318CC)(this, arg1);
    }
    bool isFireImmune()
    {
        return ((bool(*)(Entity*))0x02331930)(this);
    }
    void causeFallDamage(float arg1, float arg2)
    {
        ((void(*)(Entity*,float,float))0x02331938)(this, arg1, arg2);
    }
    bool isInWaterOrBubble()
    {
        return ((bool(*)(Entity*))0x02331B0C)(this);
    }
    bool isInWater()
    {
        return ((bool(*)(Entity*))0x02331BA8)(this);
    }
    bool headInWater()
    {
        return ((bool(*)(Entity*))0x02331BB0)(this);
    }
    bool isOverWater()
    {
        return ((bool(*)(Entity*))0x02331BB8)(this);
    }
    void getEyePosition(float arg1)
    {
        ((void(*)(Entity*,float))0x02331DDC)(this, arg1);
    }
    void updateInWaterState()
    {
        ((void(*)(Entity*))0x02331F0C)(this);
    }
    void doWaterSplashEffect()
    {
        ((void(*)(Entity*))0x02332A34)(this);
    }
    void updateSprintingState()
    {
        ((void(*)(Entity*))0x02333544)(this);
    }
    void doSprintParticleEffect()
    {
        ((void(*)(Entity*))0x023335B4)(this);
    }
    bool isUnderLiquid(Material *arg1)
    {
        return ((bool(*)(Entity*,Material*))0x023338BC)(this, arg1);
    }
    bool isInLiquid(Material *arg1, Vec3 *arg2)
    {
        return ((bool(*)(Entity*,Material*,Vec3*))0x02333C98)(this, arg1, arg2);
    }
    void moveRelative(float arg1, float arg2, float arg3, float arg4)
    {
        ((void(*)(Entity*,float,float,float,float))0x0233401C)(this, arg1, arg2, arg3, arg4);
    }
    static void GetLightColor(Entity *arg1)
    {
        ((void(*)(Entity*))0x02334184)(arg1);
    }
    void getLightColor()
    {
        ((void(*)(Entity*))0x02334318)(this);
    }
    void getBrightness()
    {
        ((void(*)(Entity*))0x02334328)(this);
    }
    void setLevel(Level *arg1)
    {
        ((void(*)(Entity*,Level*))0x023344A8)(this, arg1);
    }
    void absMoveTo(double arg1, double arg2, double arg3, float arg4, float arg5)
    {
        ((void(*)(Entity*,double,double,double,float,float))0x023344B0)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void absMoveTo(double arg1, double arg2, double arg3)
    {
        ((void(*)(Entity*,double,double,double))0x02334618)(this, arg1, arg2, arg3);
    }
    void moveTo(BlockPos const &arg1, float arg2, float arg3)
    {
        ((void(*)(Entity*,BlockPos const&,float,float))0x023346C0)(this, arg1, arg2, arg3);
    }
    void moveTo(double arg1, double arg2, double arg3, float arg4, float arg5)
    {
        ((void(*)(Entity*,double,double,double,float,float))0x0233474C)(this, arg1, arg2, arg3, arg4, arg5);
    }
    double distanceTo(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((double(*)(Entity*,mc_boost::shared_ptr<Entity>))0x02334788)(this, arg1);
    }
    double distanceToSqr(BlockPos const &arg1)
    {
        return ((double(*)(Entity*,BlockPos const&))0x023348C8)(this, arg1);
    }
    void distanceAsIfHitscanned(BlockPos const &arg1, AABB const &arg2)
    {
        ((void(*)(Entity*,BlockPos const&,AABB const&))0x023348E8)(this, arg1, arg2);
    }
    void distanceSqrToBlockPosCenter(BlockPos const &arg1)
    {
        ((void(*)(Entity*,BlockPos const&))0x023349FC)(this, arg1);
    }
    double distanceTo(double arg1, double arg2, double arg3)
    {
        return ((double(*)(Entity*,double,double,double))0x02334A1C)(this, arg1, arg2, arg3);
    }
    double distanceToSqr(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((double(*)(Entity*,mc_boost::shared_ptr<Entity>))0x02334A50)(this, arg1);
    }
    void playerTouch(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Player>))0x02334B74)(this, arg1);
    }
    void push(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>))0x02334B78)(this, arg1);
    }
    void push(double arg1, double arg2, double arg3)
    {
        ((void(*)(Entity*,double,double,double))0x02334EF4)(this, arg1, arg2, arg3);
    }
    void getFireTransitionStartTick()
    {
        ((void(*)(Entity*))0x02334F24)(this);
    }
    void markHurt()
    {
        ((void(*)(Entity*))0x02334F2C)(this);
    }
    void hurt(DamageSource const *arg1, float arg2)
    {
        ((void(*)(Entity*,DamageSource const*,float))0x02334F38)(this, arg1, arg2);
    }
    void calculateViewVector(float arg1, float arg2)
    {
        ((void(*)(Entity*,float,float))0x02334FB8)(this, arg1, arg2);
    }
    void getViewVector(float arg1)
    {
        ((void(*)(Entity*,float))0x023350D0)(this, arg1);
    }
    void pick(double arg1, float arg2)
    {
        ((void(*)(Entity*,double,float))0x02335FB0)(this, arg1, arg2);
    }
    bool isPickable()
    {
        return ((bool(*)(Entity*))0x023361B0)(this);
    }
    bool isPushable(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Entity*,mc_boost::shared_ptr<Entity>))0x023361B8)(this, arg1);
    }
    void awardKillScore(mc_boost::shared_ptr<Entity> arg1, int arg2, DamageSource const *arg3)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>,int,DamageSource const*))0x023361C0)(this, arg1, arg2, arg3);
    }
    bool shouldRender(double arg1, double arg2, double arg3)
    {
        return ((bool(*)(Entity*,double,double,double))0x023361C4)(this, arg1, arg2, arg3);
    }
    bool shouldRender(double arg1)
    {
        return ((bool(*)(Entity*,double))0x023361F8)(this, arg1);
    }
    bool shouldRenderAtSqrDistance(double arg1)
    {
        return ((bool(*)(Entity*,double))0x02336208)(this, arg1);
    }
    void getEncodeId()
    {
        ((void(*)(Entity*))0x02336370)(this);
    }
    // 0x023364A4 : Entity::newDoubleList(unsigned int, double, ...)
    void newFloatList(unsigned int arg1, float arg2, float arg3)
    {
        ((void(*)(Entity*,unsigned int,float,float))0x02336860)(this, arg1, arg2, arg3);
    }
    void getAirSupply()
    {
        ((void(*)(Entity*))0x02336938)(this);
    }
    void getSharedFlag(int arg1)
    {
        ((void(*)(Entity*,int))0x023369B8)(this, arg1);
    }
    void saveWithoutId(CompoundTag *arg1)
    {
        ((void(*)(Entity*,CompoundTag*))0x023369F4)(this, arg1);
    }
    void saveAsPassenger(CompoundTag *arg1)
    {
        ((void(*)(Entity*,CompoundTag*))0x02337B64)(this, arg1);
    }
    void save(CompoundTag *arg1)
    {
        ((void(*)(Entity*,CompoundTag*))0x0233874C)(this, arg1);
    }
    static void addDataWalkers(DataFixerUpper *arg1)
    {
        ((void(*)(DataFixerUpper*))0x02338954)(arg1);
    }
    void load(CompoundTag *arg1)
    {
        ((void(*)(Entity*,CompoundTag*))0x023389BC)(this, arg1);
    }
    bool shouldTick()
    {
        return ((bool(*)(Entity*))0x02339E80)(this);
    }
    void repositionEntityAfterLoad()
    {
        ((void(*)(Entity*))0x0233A3E0)(this);
    }
    void getAdditionContructionTag()
    {
        ((void(*)(Entity*))0x0233A3E8)(this);
    }
    void spawnAtLocation(Item *arg1, int arg2)
    {
        ((void(*)(Entity*,Item*,int))0x0233A3F0)(this, arg1, arg2);
    }
    void spawnAtLocation(Item *arg1, int arg2, float arg3)
    {
        ((void(*)(Entity*,Item*,int,float))0x0233A408)(this, arg1, arg2, arg3);
    }
    void spawnAtLocation(not_null_ptr<ItemInstance> arg1, float arg2)
    {
        ((void(*)(Entity*,not_null_ptr<ItemInstance>,float))0x0233A7C4)(this, arg1, arg2);
    }
    bool isAlive()
    {
        return ((bool(*)(Entity*))0x0233AE54)(this);
    }
    bool isInWall()
    {
        return ((bool(*)(Entity*))0x0233AE64)(this);
    }
    void interact(mc_boost::shared_ptr<Player> const &arg1, MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand) arg2)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Player> const&,MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand)))0x0233B310)(this, arg1, arg2);
    }
    void getCollideAgainstBox(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>))0x0233B318)(this, arg1);
    }
    void rideTick()
    {
        ((void(*)(Entity*))0x0233B320)(this);
    }
    void positionRider(mc_boost::shared_ptr<Entity> const &arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity> const&))0x0233B9AC)(this, arg1);
    }
    void onPassengerTurned(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>))0x0233BD40)(this, arg1);
    }
    void getRidingHeight()
    {
        ((void(*)(Entity*))0x0233BD44)(this);
    }
    void getRideHeight()
    {
        ((void(*)(Entity*))0x0233BD50)(this);
    }
    void showVehicleHealth()
    {
        ((void(*)(Entity*))0x0233BD64)(this);
    }
    void startRiding(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>))0x0233BDA0)(this, arg1);
    }
    void startRiding(mc_boost::shared_ptr<Entity> arg1, bool arg2)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>,bool))0x0233BEA0)(this, arg1, arg2);
    }
    void GetInteractTooltip(EntityTooltipDataHolder const &arg1)
    {
        ((void(*)(Entity*,EntityTooltipDataHolder const&))0x0233C9E0)(this, arg1);
    }
    void GetHitTooltip(EntityTooltipDataHolder const &arg1)
    {
        ((void(*)(Entity*,EntityTooltipDataHolder const&))0x0233CC08)(this, arg1);
    }
    void HideUseTooltips()
    {
        ((void(*)(Entity*))0x0233CC24)(this);
    }
    bool canRide(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Entity*,mc_boost::shared_ptr<Entity>))0x0233CC2C)(this, arg1);
    }
    void ejectPassengers()
    {
        ((void(*)(Entity*))0x0233CDBC)(this);
    }
    void stopRiding()
    {
        ((void(*)(Entity*))0x0233D1D0)(this);
    }
    void fjImmediateBroadcastPassengerPacket(mc_boost::shared_ptr<Entity> const &arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity> const&))0x0233D5C0)(this, arg1);
    }
    void stopRidingBeforeTeleport()
    {
        ((void(*)(Entity*))0x0233DC60)(this);
    }
    void addPassenger(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>))0x0233E70C)(this, arg1);
    }
    void removePassenger(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>))0x0233EC84)(this, arg1);
    }
    bool canAddPassenger(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Entity*,mc_boost::shared_ptr<Entity>))0x0233F534)(this, arg1);
    }
    void lerpTo(double arg1, double arg2, double arg3, float arg4, float arg5, int arg6, bool arg7)
    {
        ((void(*)(Entity*,double,double,double,float,float,int,bool))0x0233F580)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void getPickRadius()
    {
        ((void(*)(Entity*))0x0233F608)(this);
    }
    void getLookAngle()
    {
        ((void(*)(Entity*))0x0233F614)(this);
    }
    void getRotationVector()
    {
        ((void(*)(Entity*))0x0233F62C)(this);
    }
    void getForward()
    {
        ((void(*)(Entity*))0x0233F644)(this);
    }
    void handleInsidePortal(BlockPos const &arg1)
    {
        ((void(*)(Entity*,BlockPos const&))0x0233F680)(this, arg1);
    }
    void getDimensionChangingDelay()
    {
        ((void(*)(Entity*))0x0233FB18)(this);
    }
    void lerpMotion(double arg1, double arg2, double arg3)
    {
        ((void(*)(Entity*,double,double,double))0x0233FB20)(this, arg1, arg2, arg3);
    }
    void handleEntityEvent(unsigned char arg1, int arg2)
    {
        ((void(*)(Entity*,unsigned char,int))0x0233FB30)(this, arg1, arg2);
    }
    void animateHurt()
    {
        ((void(*)(Entity*))0x0233FBD0)(this);
    }
    void getHandSlots()
    {
        ((void(*)(Entity*))0x0233FBD4)(this);
    }
    void getArmorSlots()
    {
        ((void(*)(Entity*))0x0233FC54)(this);
    }
    void getAllSlots()
    {
        ((void(*)(Entity*))0x0233FCD4)(this);
    }
    void setItemSlot(EquipmentSlot const *arg1, not_null_ptr<ItemInstance> arg2)
    {
        ((void(*)(Entity*,EquipmentSlot const*,not_null_ptr<ItemInstance>))0x02340478)(this, arg1, arg2);
    }
    bool isOnFire()
    {
        return ((bool(*)(Entity*))0x0234047C)(this);
    }
    bool isPassenger()
    {
        return ((bool(*)(Entity*))0x0234050C)(this);
    }
    bool isVehicle()
    {
        return ((bool(*)(Entity*))0x0234051C)(this);
    }
    bool isSneaking()
    {
        return ((bool(*)(Entity*))0x02340568)(this);
    }
    void setSneaking(bool arg1)
    {
        ((void(*)(Entity*,bool))0x0234057C)(this, arg1);
    }
    bool isIdle()
    {
        return ((bool(*)(Entity*))0x02340594)(this);
    }
    void setIsIdle(bool arg1)
    {
        ((void(*)(Entity*,bool))0x023405A8)(this, arg1);
    }
    bool isSprinting()
    {
        return ((bool(*)(Entity*))0x023405C0)(this);
    }
    void setSprinting(bool arg1)
    {
        ((void(*)(Entity*,bool))0x023405D4)(this, arg1);
    }
    bool isSwimming()
    {
        return ((bool(*)(Entity*))0x023405EC)(this);
    }
    bool isSwimmer()
    {
        return ((bool(*)(Entity*))0x02340600)(this);
    }
    void startSwimming()
    {
        ((void(*)(Entity*))0x02340614)(this);
    }
    void stopSwimming()
    {
        ((void(*)(Entity*))0x0234062C)(this);
    }
    void setSwimmer(bool arg1)
    {
        ((void(*)(Entity*,bool))0x02340644)(this, arg1);
    }
    void getSwimAmount(float arg1)
    {
        ((void(*)(Entity*,float))0x0234065C)(this, arg1);
    }
    void setDamageNearbyMobs(bool arg1)
    {
        ((void(*)(Entity*,bool))0x02340678)(this, arg1);
    }
    void getDamageNearbyMobs()
    {
        ((void(*)(Entity*))0x02340698)(this);
    }
    bool isGlowing()
    {
        return ((bool(*)(Entity*))0x023406AC)(this);
    }
    void setGlowing(bool arg1)
    {
        ((void(*)(Entity*,bool))0x02340714)(this, arg1);
    }
    bool isInvisible()
    {
        return ((bool(*)(Entity*))0x02340740)(this);
    }
    bool isInvisibleTo(mc_boost::shared_ptr<Player> arg1)
    {
        return ((bool(*)(Entity*,mc_boost::shared_ptr<Player>))0x02340754)(this, arg1);
    }
    void getTeam()
    {
        ((void(*)(Entity*))0x0234080C)(this);
    }
    bool isAlliedTo(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Entity*,mc_boost::shared_ptr<Entity>))0x02340B40)(this, arg1);
    }
    bool isAlliedTo(Team *arg1)
    {
        return ((bool(*)(Entity*,Team*))0x02340BE4)(this, arg1);
    }
    void setInvisible(bool arg1)
    {
        ((void(*)(Entity*,bool))0x02340C74)(this, arg1);
    }
    bool ShouldRenderShadow()
    {
        return ((bool(*)(Entity*))0x02340C8C)(this);
    }
    bool canFly()
    {
        return ((bool(*)(Entity*))0x02340C94)(this);
    }
    Vec3 *getPos(float partialTicks)
    {
        return ((Vec3*(*)(Entity*,float))0x02340C9C)(this, partialTicks);
    }
    void getAttachPos(Entity::EEntityLocation arg1, float arg2)
    {
        ((void(*)(Entity*,Entity::EEntityLocation,float))0x02340D0C)(this, arg1, arg2);
    }
    bool isWeakened()
    {
        return ((bool(*)(Entity*))0x02341078)(this);
    }
    void setWeakened(bool arg1)
    {
        ((void(*)(Entity*,bool))0x0234108C)(this, arg1);
    }
    void setAirSupply(int arg1)
    {
        ((void(*)(Entity*,int))0x023410A4)(this, arg1);
    }
    void thunderHit(LightningBolt const *arg1)
    {
        ((void(*)(Entity*,LightningBolt const*))0x02341134)(this, arg1);
    }
    void onAboveBubbleCol(bool arg1)
    {
        ((void(*)(Entity*,bool))0x023411A4)(this, arg1);
    }
    void killed(mc_boost::shared_ptr<LivingEntity> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<LivingEntity>))0x023411F8)(this, arg1);
    }
    void checkInBlock(double arg1, double arg2, double arg3)
    {
        ((void(*)(Entity*,double,double,double))0x023411FC)(this, arg1, arg2, arg3);
    }
    void spawnEatParticles(ItemInstance const &arg1, int arg2)
    {
        ((void(*)(Entity*,ItemInstance const&,int))0x023416B0)(this, arg1, arg2);
    }
    void makeStuckInWeb()
    {
        ((void(*)(Entity*))0x023416B4)(this);
    }
    void onInsideBubbleColumn(bool arg1)
    {
        ((void(*)(Entity*,bool))0x023416E0)(this, arg1);
    }
    void getName(const mstd::wstring &name)
    {
        ((void(*)(Entity*,const mstd::wstring&))0x0234174C)(this, name);
    }
    bool isInvulnerableTo(DamageSource const *arg1)
    {
        return ((bool(*)(Entity*,DamageSource const*))0x02341834)(this, arg1);
    }
    bool isInvulnerable()
    {
        return ((bool(*)(Entity*))0x023418C8)(this);
    }
    void setInvulnerable(bool arg1)
    {
        ((void(*)(Entity*,bool))0x023418DC)(this, arg1);
    }
    static void fjDebugCheckSmallIdLeaks()
    {
        ((void(*)())0x023418F4)();
    }
    static void tickExtraWandering()
    {
        ((void(*)())0x02341904)();
    }
    static void useSmallIds()
    {
        ((void(*)())0x02341A04)();
    }
    void considerForExtraWandering(bool arg1)
    {
        ((void(*)(Entity*,bool))0x02341A20)(this, arg1);
    }
    bool isExtraWanderingEnabled()
    {
        return ((bool(*)(Entity*))0x02341AF8)(this);
    }
    void getWanderingQuadrant()
    {
        ((void(*)(Entity*))0x02341BDC)(this);
    }
    void getSubEntities()
    {
        ((void(*)(Entity*))0x02341C30)(this);
    }
    bool is(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Entity*,mc_boost::shared_ptr<Entity>))0x02341C38)(this, arg1);
    }
    void getYHeadRot()
    {
        ((void(*)(Entity*))0x02341E0C)(this);
    }
    void setYHeadRot(float arg1)
    {
        ((void(*)(Entity*,float))0x02341E18)(this, arg1);
    }
    void setYBodyRot(float arg1)
    {
        ((void(*)(Entity*,float))0x02341E1C)(this, arg1);
    }
    bool isAttackable()
    {
        return ((bool(*)(Entity*))0x02341E20)(this);
    }
    void skipAttackInteraction(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>))0x02341E28)(this, arg1);
    }
    void copyPosition(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>))0x02341E30)(this, arg1);
    }
    void restoreFrom(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>))0x02341F90)(this, arg1);
    }
    void changeDimension(int arg1)
    {
        ((void(*)(Entity*,int))0x02344CA0)(this, arg1);
    }
    bool canChangeDimensions()
    {
        return ((bool(*)(Entity*))0x02346170)(this);
    }
    void getBlockExplosionResistance(Explosion *arg1, Level *arg2, BlockPos const &arg3)
    {
        ((void(*)(Entity*,Explosion*,Level*,BlockPos const&))0x02346178)(this, arg1, arg2, arg3);
    }
    bool shouldBlockExplode(Explosion *arg1, Level *arg2, BlockPos const &arg3, float arg4)
    {
        return ((bool(*)(Entity*,Explosion*,Level*,BlockPos const&,float))0x02346390)(this, arg1, arg2, arg3, arg4);
    }
    void getMaxFallDistance()
    {
        ((void(*)(Entity*))0x02346398)(this);
    }
    void getPortalEntranceBlock()
    {
        ((void(*)(Entity*))0x023463A0)(this);
    }
    void getPortalEntranceOffset()
    {
        ((void(*)(Entity*))0x023463BC)(this);
    }
    void getPortalEntranceForwards()
    {
        ((void(*)(Entity*))0x023463C4)(this);
    }
    bool isIgnoringBlockTriggers()
    {
        return ((bool(*)(Entity*))0x023463CC)(this);
    }
    void displayFireAnimation()
    {
        ((void(*)(Entity*))0x023463D4)(this);
    }
    void setUUID(const mstd::wstring &arg1)
    {
        ((void(*)(Entity*,const mstd::wstring&))0x023463E4)(this, arg1);
    }
    void getUUID()
    {
        ((void(*)(Entity*))0x023464A4)(this);
    }
    void getStringUUID(const mstd::wstring &str)
    {
        return ((void(*)(Entity*,const mstd::wstring&))0x0234651C)(this, str);
    }
    bool isPushedByWater()
    {
        return ((bool(*)(Entity*))0x02346594)(this);
    }
    void getViewScale()
    {
        ((void(*)(Entity*))0x0234659C)(this);
    }
    void setViewScale(double arg1)
    {
        ((void(*)(Entity*,double))0x023465A8)(this, arg1);
    }
    void getNetworkName(const mstd::wstring &name)
    {
        ((void(*)(Entity*,const mstd::wstring&))0x023465B4)(this, name);
    }
    void setCustomName(const mstd::wstring &arg1, const mstd::wstring &arg2, bool arg3)
    {
        ((void(*)(Entity*,const mstd::wstring&,const mstd::wstring&,bool))0x023467E4)(this, arg1, arg2, arg3);
    }
    void getCustomName(const mstd::wstring &name)
    {
        ((void(*)(Entity*,const mstd::wstring&))0x02346AD4)(this, name);
    }
    void getOwnerUUID()
    {
        ((void(*)(Entity*))0x02346C04)(this);
    }
    void wasNamedByRestrictedPlayer()
    {
        ((void(*)(Entity*))0x02346D34)(this);
    }
    void wasNamedOnHost()
    {
        ((void(*)(Entity*))0x02346DB4)(this);
    }
    bool hasCustomName()
    {
        return ((bool(*)(Entity*))0x02346E34)(this);
    }
    void setCustomNameVisible(bool arg1)
    {
        ((void(*)(Entity*,bool))0x02347228)(this, arg1);
    }
    bool isCustomNameVisible()
    {
        return ((bool(*)(Entity*))0x023472B8)(this);
    }
    void teleportTo(double arg1, double arg2, double arg3)
    {
        ((void(*)(Entity*,double,double,double))0x02347338)(this, arg1, arg2, arg3);
    }
    bool shouldShowName()
    {
        return ((bool(*)(Entity*))0x0234753C)(this);
    }
    void onSyncedDataUpdated(EntityDataAccessor_Base const *arg1)
    {
        ((void(*)(Entity*,EntityDataAccessor_Base const*))0x0234754C)(this, arg1);
    }
    Direction *getDirection()
    {
        return ((Direction*(*)(Entity*))0x02347550)(this);
    }
    void getMotionDirection()
    {
        ((void(*)(Entity*))0x023475E4)(this);
    }
    void broadcastToPlayer(mc_boost::shared_ptr<ServerPlayer> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<ServerPlayer>))0x023475F4)(this, arg1);
    }
    void getBoundingBoxForCulling()
    {
        ((void(*)(Entity*))0x023475FC)(this);
    }
    void setBoundingBox(AABB *arg1)
    {
        ((void(*)(Entity*,AABB*))0x02347604)(this, arg1);
    }
    float getEyeHeight()
    {
        return ((float(*)(Entity*))0x02347618)(this);
    }
    void setOutsideWorldBorder(bool arg1)
    {
        ((void(*)(Entity*,bool))0x0234762C)(this, arg1);
    }
    void setSlot(int arg1, not_null_ptr<ItemInstance> const &arg2)
    {
        ((void(*)(Entity*,int,not_null_ptr<ItemInstance> const&))0x02347634)(this, arg1, arg2);
    }
    void interactAt(mc_boost::shared_ptr<Player> const &arg1, Vec3 *arg2, MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand) arg3)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Player> const&,Vec3*,MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand)))0x0234763C)(this, arg1, arg2, arg3);
    }
    void ignoreExplosion()
    {
        ((void(*)(Entity*))0x02347644)(this);
    }
    void doEnchantDamageEffects(mc_boost::shared_ptr<LivingEntity> arg1, mc_boost::shared_ptr<Entity> arg2)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<LivingEntity>,mc_boost::shared_ptr<Entity>))0x0234764C)(this, arg1, arg2);
    }
    void startSeenByPlayer(mc_boost::shared_ptr<ServerPlayer> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<ServerPlayer>))0x02347864)(this, arg1);
    }
    void stopSeenByPlayer(mc_boost::shared_ptr<ServerPlayer> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<ServerPlayer>))0x02347868)(this, arg1);
    }
    void rotate(Rotation *arg1)
    {
        ((void(*)(Entity*,Rotation*))0x0234786C)(this, arg1);
    }
    void mirror(Mirror *arg1)
    {
        ((void(*)(Entity*,Mirror*))0x02347928)(this, arg1);
    }
    void onlyOpCanSetNbt()
    {
        ((void(*)(Entity*))0x023479A0)(this);
    }
    void checkAndResetTeleportedFlag()
    {
        ((void(*)(Entity*))0x023479A8)(this);
    }
    void getControllingPassenger()
    {
        ((void(*)(Entity*))0x023479BC)(this);
    }
    bool hasPassenger(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Entity*,mc_boost::shared_ptr<Entity>))0x02347AD8)(this, arg1);
    }
    bool hasPassenger(unsigned long long arg1)
    {
        return ((bool(*)(Entity*,unsigned long long))0x02347CB0)(this, arg1);
    }
    // void fillIndirectPassengers(unsigned long long arg1, std::set<mc_boost::shared_ptr<Entity>, std::less<mc_boost::shared_ptr<Entity>>, std::allocator<mc_boost::shared_ptr<Entity>>> *arg2)
    // {
    //     ((void(*)(Entity*,unsigned long long,std::set<mc_boost::shared_ptr<Entity>, std::less<mc_boost::shared_ptr<Entity>>, std::allocator<mc_boost::shared_ptr<Entity>>>*))0x02348510)(this, arg1, arg2);
    // }
    void getIndirectPassengers(unsigned long long arg1)
    {
        ((void(*)(Entity*,unsigned long long))0x023487F8)(this, arg1);
    }
    void getIndirectPassengers()
    {
        ((void(*)(Entity*))0x023488B0)(this);
    }
    void getRootVehicle()
    {
        ((void(*)(Entity*))0x02348950)(this);
    }
    bool isPassengerOfSameVehicle(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Entity*,mc_boost::shared_ptr<Entity>))0x02348D80)(this, arg1);
    }
    bool hasIndirectPassenger(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Entity*,mc_boost::shared_ptr<Entity>))0x02348F34)(this, arg1);
    }
    bool hasIndirectPassenger(unsigned long long arg1)
    {
        return ((bool(*)(Entity*,unsigned long long))0x02349298)(this, arg1);
    }
    bool isControlledByLocalInstance()
    {
        return ((bool(*)(Entity*))0x023494F4)(this);
    }
    void getVehicle()
    {
        ((void(*)(Entity*))0x02349780)(this);
    }
    PushReaction getPistonPushReaction()
    {
        return ((PushReaction(*)(Entity*))0x0234981C)(this);
    }
    void getSoundSource()
    {
        ((void(*)(Entity*))0x02349824)(this);
    }
    bool isCreative()
    {
        return ((bool(*)(Entity*))0x0234982C)(this);
    }
    void setSkinAdjustments(MC_UNDEFINED_TYPE(_SkinAdjustments) arg1)
    {
        ((void(*)(Entity*,MC_UNDEFINED_TYPE(_SkinAdjustments)))0x02349834)(this, arg1);
    }
    bool isDespawnProtected()
    {
        return ((bool(*)(Entity*))0x0234986C)(this);
    }
    void setDespawnProtected()
    {
        ((void(*)(Entity*))0x02349874)(this);
    }
    void couldWander()
    {
        ((void(*)(Entity*))0x02349878)(this);
    }
    bool canCreateParticles()
    {
        return ((bool(*)(Entity*))0x02349880)(this);
    }
    void stopCurrentLerp()
    {
        ((void(*)(Entity*))0x02349888)(this);
    }
    void controllingPassengerIsA(unsigned long long arg1)
    {
        ((void(*)(Entity*,unsigned long long))0x023498C0)(this, arg1);
    }
    void DoAutoAttackOnTouch(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>))0x02349A28)(this, arg1);
    }
    bool isImmersedInWater()
    {
        return ((bool(*)(Entity*))0x02349A2C)(this);
    }
    void tickLeash()
    {
        ((void(*)(Entity*))0x02349C48)(this);
    }
    void dropLeash(bool arg1, bool arg2)
    {
        ((void(*)(Entity*,bool,bool))0x02349E3C)(this, arg1, arg2);
    }
    bool canBeLeashed(mc_boost::shared_ptr<Player> const &arg1)
    {
        return ((bool(*)(Entity*,mc_boost::shared_ptr<Player> const&))0x0234A7B8)(this, arg1);
    }
    bool isLeashed()
    {
        return ((bool(*)(Entity*))0x0234A7C0)(this);
    }
    void getLeashHolder()
    {
        ((void(*)(Entity*))0x0234A7C8)(this);
    }
    bool isLeashedToPlayer(mc_boost::shared_ptr<Player> const &arg1)
    {
        return ((bool(*)(Entity*,mc_boost::shared_ptr<Player> const&))0x0234A85C)(this, arg1);
    }
    void setLeashedTo(mc_boost::shared_ptr<Entity> arg1, bool arg2)
    {
        ((void(*)(Entity*,mc_boost::shared_ptr<Entity>,bool))0x0234AAD8)(this, arg1, arg2);
    }
    void restoreLeashFromSave()
    {
        ((void(*)(Entity*))0x0234B41C)(this);
    }

    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    void invoke_fjDerivedCtorCalls() { getVTable()->fjDerivedCtorCalls__Fv(this); }
    void invoke_kill() { getVTable()->kill__Fv(this); }
    void invoke_resetPos() { getVTable()->resetPos__Fv(this); }
    void invoke_remove() { getVTable()->remove__Fv(this); }
    void invoke_setDropContainerContent(bool arg1) { getVTable()->setDropContainerContent__Fb(this, arg1); }
    void invoke_setSize() { getVTable()->setSize__FfT1(this); }
    void invoke_setPos() { getVTable()->setPos__FdN21(this); }
    void invoke_tick() { getVTable()->tick__Fv(this); }
    void invoke_baseTick() { getVTable()->baseTick__Fv(this); }
    void invoke_processDimensionDelay() { getVTable()->processDimensionDelay__Fv(this); }
    void invoke_getPortalWaitTime() { getVTable()->getPortalWaitTime__Fv(this); }
    void invoke_setSecondsOnFire() { getVTable()->setSecondsOnFire__Fi(this); }
    void invoke_clearFire() { getVTable()->clearFire__Fv(this); }
    void invoke_outOfWorld() { getVTable()->outOfWorld__Fv(this); }
    void invoke_move() { getVTable()->move__F9MoverTypedN22b(this); }
    void invoke_updateDeltaAfterMove() { getVTable()->updateDeltaAfterMove__FP5BlockdN22RdN25(this); }
    void invoke_setLocationFromBoundingbox() { getVTable()->setLocationFromBoundingbox__Fv(this); }
    void invoke_getSwimSound() { getVTable()->getSwimSound__Fv(this); }
    void invoke_getSwimSplashSound() { getVTable()->getSwimSplashSound__Fv(this); }
    void invoke_getHeavySplashSound() { getVTable()->getHeavySplashSound__Fv(this); }
    void invoke_checkInsideBlocks() { getVTable()->checkInsideBlocks__Fv(this); }
    void invoke_onInsideBlock() { getVTable()->onInsideBlock__FPC10BlockState(this); }
    void invoke_playStepSound() { getVTable()->playStepSound__FRC8BlockPosP5Block(this); }
    void invoke_playUnderwaterSound() { getVTable()->playUnderwaterSound__FRC8BlockPosP5Block(this); }
    void invoke_playFlySound() { getVTable()->playFlySound__Ff(this); }
    void invoke_makeFlySound() { getVTable()->makeFlySound__Fv(this); }
    void invoke_playSound() { getVTable()->playSound__FPC10SoundEventfT2(this); }
    bool invoke_isSilent() { return getVTable()->isSilent__Fv(this); }
    void invoke_setSilent(bool arg1) { getVTable()->setSilent__Fb(this, arg1); }
    bool invoke_isNoGravity() { return getVTable()->isNoGravity__Fv(this); }
    void invoke_setNoGravity(bool arg1) { getVTable()->setNoGravity__Fb(this, arg1); }
    bool invoke_isMoving() { return getVTable()->isMoving__Fv(this); }
    void invoke_setMoving(bool arg1) { getVTable()->setMoving__Fb(this, arg1); }
    void invoke_makeStepSound() { getVTable()->makeStepSound__Fv(this); }
    void invoke_checkFallDamage() { getVTable()->checkFallDamage__FdbP5BlockRC8BlockPos(this); }
    void invoke_getCollideBox() { getVTable()->getCollideBox__Fv(this); }
    void invoke_burn() { getVTable()->burn__Fi(this); }
    void invoke_causeFallDamage() { getVTable()->causeFallDamage__FfT1(this); }
    bool invoke_isInWater() { return getVTable()->isInWater__Fv(this); }
    void invoke_headInWater() { getVTable()->headInWater__Fv(this); }
    bool invoke_isOverWater() { return getVTable()->isOverWater__Fv(this); }
    void invoke_updateInWaterState() { getVTable()->updateInWaterState__Fv(this); }
    void invoke_doWaterSplashEffect() { getVTable()->doWaterSplashEffect__Fv(this); }
    void invoke_updateSprintingState() { getVTable()->updateSprintingState__Fv(this); }
    void invoke_doSprintParticleEffect() { getVTable()->doSprintParticleEffect__Fv(this); }
    bool invoke_isUnderLiquid() { return getVTable()->isUnderLiquid__FP8Material(this); }
    bool invoke_isInLiquid() { return getVTable()->isInLiquid__FP8MaterialP4Vec3(this); }
    void invoke_getLightColor() { getVTable()->getLightColor__Fv(this); }
    void invoke_getBrightness() { getVTable()->getBrightness__Fv(this); }
    void invoke_setLevel() { getVTable()->setLevel__FP5Level(this); }
    void invoke_moveTo() { getVTable()->moveTo__FdN21fT4(this); }
    void invoke_playerTouch() { getVTable()->playerTouch__FQ2_5boost25shared_ptr__tm__8_6Player(this); }
    // void invoke_push() { getVTable()->push__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    // void invoke_push() { getVTable()->push__FdN21(this); }
    void invoke_markHurt() { getVTable()->markHurt__Fv(this); }
    void invoke_hurt() { getVTable()->hurt__FPC12DamageSourcef(this); }
    void invoke_getViewVector() { getVTable()->getViewVector__Ff(this); }
    bool invoke_isPickable() { return getVTable()->isPickable__Fv(this); }
    bool invoke_isPushable() { return getVTable()->isPushable__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_awardKillScore() { getVTable()->awardKillScore__FQ2_5boost25shared_ptr__tm__8_6EntityiPC12DamageSource(this); }
    // void invoke_shouldRender() { getVTable()->shouldRender__FdN21(this); }
    // void invoke_shouldRender() { getVTable()->shouldRender__Fd(this); }
    void invoke_shouldRenderAtSqrDistance() { getVTable()->shouldRenderAtSqrDistance__Fd(this); }
    void invoke_save() { getVTable()->save__FP11CompoundTag(this); }
    void invoke_load() { getVTable()->load__FP11CompoundTag(this); }
    bool invoke_shouldTick() { return getVTable()->shouldTick__Fv(this); }
    void invoke_repositionEntityAfterLoad() { getVTable()->repositionEntityAfterLoad__Fv(this); }
    void invoke_readAdditionContructionTag() { getVTable()->readAdditionContructionTag__FP11CompoundTag(this); }
    void invoke_getAdditionContructionTag() { getVTable()->getAdditionContructionTag__Fv(this); }
    // void invoke_spawnAtLocation() { getVTable()->spawnAtLocation__FP4Itemi(this); }
    // void invoke_spawnAtLocation() { getVTable()->spawnAtLocation__FP4Itemif(this); }
    // void invoke_spawnAtLocation() { getVTable()->spawnAtLocation__F35not_null_ptr__tm__15_12ItemInstancef(this); }
    void invoke_isAlive() { getVTable()->isAlive__Fv(this); }
    void invoke_isInWall() { getVTable()->isInWall__Fv(this); }
    void invoke_interact() { getVTable()->interact__FRCQ2_5boost25shared_ptr__tm__8_6PlayerQ2_15InteractionHand16EInteractionHand(this); }
    void invoke_getCollideAgainstBox() { getVTable()->getCollideAgainstBox__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_rideTick() { getVTable()->rideTick__Fv(this); }
    void invoke_positionRider() { getVTable()->positionRider__FRCQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_onPassengerTurned() { getVTable()->onPassengerTurned__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_getRidingHeight() { getVTable()->getRidingHeight__Fv(this); }
    void invoke_getRideHeight() { getVTable()->getRideHeight__Fv(this); }
    void invoke_showVehicleHealth() { getVTable()->showVehicleHealth__Fv(this); }
    // void invoke_startRiding() { getVTable()->startRiding__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    // void invoke_startRiding() { getVTable()->startRiding__FQ2_5boost25shared_ptr__tm__8_6Entityb(this); }
    void invoke_GetInteractTooltip() { getVTable()->GetInteractTooltip__FRC23EntityTooltipDataHolder(this); }
    void invoke_GetHitTooltip() { getVTable()->GetHitTooltip__FRC23EntityTooltipDataHolder(this); }
    void invoke_HideUseTooltips() { getVTable()->HideUseTooltips__Fv(this); }
    void invoke_canRide() { getVTable()->canRide__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_ejectPassengers() { getVTable()->ejectPassengers__Fv(this); }
    void invoke_stopRiding() { getVTable()->stopRiding__Fv(this); }
    void invoke_stopRidingBeforeTeleport() { getVTable()->stopRidingBeforeTeleport__Fv(this); }
    void invoke_addPassenger() { getVTable()->addPassenger__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_removePassenger() { getVTable()->removePassenger__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_canAddPassenger() { getVTable()->canAddPassenger__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_lerpTo() { getVTable()->lerpTo__FdN21fT4ib(this); }
    float invoke_getPickRadius() { return getVTable()->getPickRadius__Fv(this); }
    void invoke_getLookAngle() { getVTable()->getLookAngle__Fv(this); }
    void invoke_getRotationVector() { getVTable()->getRotationVector__Fv(this); }
    void invoke_getForward() { getVTable()->getForward__Fv(this); }
    void invoke_handleInsidePortal() { getVTable()->handleInsidePortal__FRC8BlockPos(this); }
    void invoke_getDimensionChangingDelay() { getVTable()->getDimensionChangingDelay__Fv(this); }
    void invoke_lerpMotion() { getVTable()->lerpMotion__FdN21(this); }
    void invoke_handleEntityEvent() { getVTable()->handleEntityEvent__FUci(this); }
    void invoke_animateHurt() { getVTable()->animateHurt__Fv(this); }
    void invoke_getHandSlots() { getVTable()->getHandSlots__Fv(this); }
    void invoke_getArmorSlots() { getVTable()->getArmorSlots__Fv(this); }
    void invoke_getAllSlots() { getVTable()->getAllSlots__Fv(this); }
    void invoke_setItemSlot(EquipmentSlot const *arg1, not_null_ptr<ItemInstance> arg2) { getVTable()->setItemSlot__FPC13EquipmentSlot35not_null_ptr__tm__15_12ItemInstance(this, arg1, arg2); }
    bool invoke_isOnFire() { return getVTable()->isOnFire__Fv(this); }
    bool invoke_isPassenger() { return getVTable()->isPassenger__Fv(this); }
    bool invoke_isVehicle() { return getVTable()->isVehicle__Fv(this); }
    bool invoke_isSneaking() { return getVTable()->isSneaking__Fv(this); }
    void invoke_setSneaking(bool arg1) { getVTable()->setSneaking__Fb(this, arg1); }
    bool invoke_isIdle() { return getVTable()->isIdle__Fv(this); }
    void invoke_setIsIdle(bool arg1) { getVTable()->setIsIdle__Fb(this, arg1); }
    bool invoke_isSprinting() { return getVTable()->isSprinting__Fv(this); }
    void invoke_setSprinting(bool arg1) { getVTable()->setSprinting__Fb(this, arg1); }
    bool invoke_isSwimming() { return getVTable()->isSwimming__Fv(this); }
    bool invoke_isSwimmer() { return getVTable()->isSwimmer__Fv(this); }
    void invoke_startSwimming() { getVTable()->startSwimming__Fv(this); }
    void invoke_stopSwimming() { getVTable()->stopSwimming__Fv(this); }
    void invoke_setSwimmer(bool arg1) { getVTable()->setSwimmer__Fb(this, arg1); }
    void invoke_setDamageNearbyMobs(bool arg1) { getVTable()->setDamageNearbyMobs__Fb(this, arg1); }
    void invoke_getDamageNearbyMobs() { getVTable()->getDamageNearbyMobs__Fv(this); }
    bool invoke_isGlowing() { return getVTable()->isGlowing__Fv(this); }
    void invoke_setGlowing(bool arg1) { getVTable()->setGlowing__Fb(this, arg1); }
    bool invoke_isInvisible() { return getVTable()->isInvisible__Fv(this); }
    bool invoke_isInvisibleTo() { return getVTable()->isInvisibleTo__FQ2_5boost25shared_ptr__tm__8_6Player(this); }
    void invoke_getTeam() { getVTable()->getTeam__Fv(this); }
    // bool invoke_isAlliedTo() { return getVTable()->isAlliedTo__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    // bool invoke_isAlliedTo() { return getVTable()->isAlliedTo__FP4Team(this); }
    void invoke_setInvisible(bool arg1) { getVTable()->setInvisible__Fb(this, arg1); }
    bool invoke_ShouldRenderShadow() { return getVTable()->ShouldRenderShadow__Fv(this); }
    bool invoke_canFly() { return getVTable()->canFly__Fv(this); }
    void invoke_getAttachPos() { getVTable()->getAttachPos__FQ2_6Entity15EEntityLocationf(this); }
    void invoke_getMaxAirSupply() { getVTable()->getMaxAirSupply__Fv(this); }
    void invoke_setAirSupply() { getVTable()->setAirSupply__Fi(this); }
    void invoke_thunderHit() { getVTable()->thunderHit__FPC13LightningBolt(this); }
    void invoke_onAboveBubbleCol(bool arg1) { getVTable()->onAboveBubbleCol__Fb(this, arg1); }
    void invoke_killed() { getVTable()->killed__FQ2_5boost33shared_ptr__tm__15_12LivingEntity(this); }
    void invoke_checkInBlock() { getVTable()->checkInBlock__FdN21(this); }
    void invoke_spawnEatParticles() { getVTable()->spawnEatParticles__FRC12ItemInstancei(this); }
    void invoke_makeStuckInWeb() { getVTable()->makeStuckInWeb__Fv(this); }
    void invoke_getName(const mstd::wstring &arg1) { getVTable()->getName__Fv(this, arg1); }
    bool invoke_isInvulnerableTo() { return getVTable()->isInvulnerableTo__FPC12DamageSource(this); }
    bool invoke_isInvulnerable() { return getVTable()->isInvulnerable__Fv(this); }
    void invoke_setInvulnerable(bool arg1) { getVTable()->setInvulnerable__Fb(this, arg1); }
    void invoke_getSubEntities() { getVTable()->getSubEntities__Fv(this); }
    bool invoke_is() { return getVTable()->is__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_getYHeadRot() { getVTable()->getYHeadRot__Fv(this); }
    void invoke_setYHeadRot() { getVTable()->setYHeadRot__Ff(this); }
    void invoke_setYBodyRot() { getVTable()->setYBodyRot__Ff(this); }
    bool invoke_isAttackable() { return getVTable()->isAttackable__Fv(this); }
    void invoke_skipAttackInteraction() { getVTable()->skipAttackInteraction__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_copyPosition() { getVTable()->copyPosition__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_changeDimension() { getVTable()->changeDimension__Fi(this); }
    void invoke_canChangeDimensions() { getVTable()->canChangeDimensions__Fv(this); }
    void invoke_getBlockExplosionResistance() { getVTable()->getBlockExplosionResistance__FP9ExplosionP5LevelRC8BlockPos(this); }
    bool invoke_shouldBlockExplode() { return getVTable()->shouldBlockExplode__FP9ExplosionP5LevelRC8BlockPosf(this); }
    void invoke_getMaxFallDistance() { getVTable()->getMaxFallDistance__Fv(this); }
    void invoke_getPortalEntranceBlock() { getVTable()->getPortalEntranceBlock__Fv(this); }
    void invoke_getPortalEntranceOffset() { getVTable()->getPortalEntranceOffset__Fv(this); }
    void invoke_getPortalEntranceForwards() { getVTable()->getPortalEntranceForwards__Fv(this); }
    bool invoke_isIgnoringBlockTriggers() { return getVTable()->isIgnoringBlockTriggers__Fv(this); }
    void invoke_displayFireAnimation() { getVTable()->displayFireAnimation__Fv(this); }
    void invoke_setUUID() { getVTable()->setUUID__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w(this); }
    void invoke_getUUID(const mstd::wstring &arg1) { getVTable()->getUUID__Fv(this, arg1); }
    void invoke_getStringUUID(const mstd::wstring &arg1) { getVTable()->getStringUUID__Fv(this, arg1); }
    bool invoke_isPushedByWater() { return getVTable()->isPushedByWater__Fv(this); }
    void invoke_getViewScale() { getVTable()->getViewScale__Fv(this); }
    void invoke_setViewScale() { getVTable()->setViewScale__Fd(this); }
    void invoke_getDisplayName(const mstd::wstring &arg1) { getVTable()->getDisplayName__Fv(this, arg1); }
    void invoke_getNetworkName(const mstd::wstring &arg1) { getVTable()->getNetworkName__Fv(this, arg1); }
    void invoke_setCustomName() { getVTable()->setCustomName__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wT1b(this); }
    void invoke_getCustomName(const mstd::wstring &arg1) { getVTable()->getCustomName__Fv(this, arg1); }
    bool invoke_hasCustomName() { return getVTable()->hasCustomName__Fv(this); }
    void invoke_setCustomNameVisible() { getVTable()->setCustomNameVisible__Fb(this); }
    void invoke_isCustomNameVisible() { getVTable()->isCustomNameVisible__Fv(this); }
    void invoke_teleportTo() { getVTable()->teleportTo__FdN21(this); }
    bool invoke_shouldShowName() { return getVTable()->shouldShowName__Fv(this); }
    void invoke_onSyncedDataUpdated() { getVTable()->onSyncedDataUpdated__FPC23EntityDataAccessor_Base(this); }
    Direction *invoke_getDirection() { return getVTable()->getDirection__Fv(this); }
    void invoke_getMotionDirection() { getVTable()->getMotionDirection__Fv(this); }
    void invoke_broadcastToPlayer() { getVTable()->broadcastToPlayer__FQ2_5boost33shared_ptr__tm__15_12ServerPlayer(this); }
    void invoke_getBoundingBoxForCulling() { getVTable()->getBoundingBoxForCulling__Fv(this); }
    void invoke_setBoundingBox() { getVTable()->setBoundingBox__FP4AABB(this); }
    float invoke_getEyeHeight() { return getVTable()->getEyeHeight__Fv(this); }
    void invoke_setSlot() { getVTable()->setSlot__FiRC35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_sendMessage() { getVTable()->sendMessage__FQ2_21ClientboundChatPacket18EChatPacketMessagePiUiPQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wT3(this); }
    bool invoke_hasPermission() { return getVTable()->hasPermission__F12EGameCommand(this); }
    void invoke_getCommandSenderBlockPosition() { getVTable()->getCommandSenderBlockPosition__Fv(this); }
    void invoke_getCommandSenderWorldPosition() { getVTable()->getCommandSenderWorldPosition__Fv(this); }
    void invoke_getCommandSenderWorld() { getVTable()->getCommandSenderWorld__Fv(this); }
    void invoke_getCommandSenderEntity() { getVTable()->getCommandSenderEntity__Fv(this); }
    void invoke_isSendMessageEnabled() { getVTable()->isSendMessageEnabled__Fv(this); }
    void invoke_setCommandStats() { getVTable()->setCommandStats__FQ2_12CommandStats15CommandStatTypei(this); }
    void invoke_getServer() { getVTable()->getServer__Fv(this); }
    void invoke_interactAt() { getVTable()->interactAt__FRCQ2_5boost25shared_ptr__tm__8_6PlayerP4Vec3Q2_15InteractionHand16EInteractionHand(this); }
    void invoke_ignoreExplosion() { getVTable()->ignoreExplosion__Fv(this); }
    void invoke_startSeenByPlayer() { getVTable()->startSeenByPlayer__FQ2_5boost33shared_ptr__tm__15_12ServerPlayer(this); }
    void invoke_stopSeenByPlayer() { getVTable()->stopSeenByPlayer__FQ2_5boost33shared_ptr__tm__15_12ServerPlayer(this); }
    void invoke_rotate() { getVTable()->rotate__FP8Rotation(this); }
    void invoke_mirror() { getVTable()->mirror__FP6Mirror(this); }
    void invoke_onlyOpCanSetNbt() { getVTable()->onlyOpCanSetNbt__Fv(this); }
    void invoke_checkAndResetTeleportedFlag() { getVTable()->checkAndResetTeleportedFlag__Fv(this); }
    void invoke_getControllingPassenger() { getVTable()->getControllingPassenger__Fv(this); }
    void invoke_getPassengers() { getVTable()->getPassengers__Fv(this); }
    // bool invoke_hasPassenger() { return getVTable()->hasPassenger__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    // bool invoke_hasPassenger() { return getVTable()->hasPassenger__FUL(this); }
    void invoke_fillIndirectPassengers() { getVTable()->__CPR215__fillIndirectPassengers__FULPQ2_3std170set__tm__158_Q2_5boost25shared_ptr__tm__8_J24JQ2_3std49less__tm__37_Q2_J61JJ67JQ2_3std54allocator__tm__J113J(this); }
    // void invoke_getIndirectPassengers() { getVTable()->getIndirectPassengers__FUL(this); }
    // void invoke_getIndirectPassengers() { getVTable()->getIndirectPassengers__Fv(this); }
    void invoke_getRootVehicle() { getVTable()->getRootVehicle__Fv(this); }
    bool invoke_isPassengerOfSameVehicle() { return getVTable()->isPassengerOfSameVehicle__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    bool invoke_hasIndirectPassenger(mc_boost::shared_ptr<Entity> arg1) { return getVTable()->hasIndirectPassenger__FQ2_5boost25shared_ptr__tm__8_6Entity(this, arg1); }
    bool invoke_hasIndirectPassenger(unsigned long long arg1) { return getVTable()->hasIndirectPassenger__FUL(this, arg1); }
    bool invoke_isControlledByLocalInstance() { return getVTable()->isControlledByLocalInstance__Fv(this); }
    void invoke_getVehicle() { getVTable()->getVehicle__Fv(this); }
    PushReaction invoke_getPistonPushReaction() { return getVTable()->getPistonPushReaction__Fv(this); }
    void invoke_getSoundSource() { getVTable()->getSoundSource__Fv(this); }
    bool invoke_isCreative() { return getVTable()->isCreative__Fv(this); }
    bool invoke_isDespawnProtected() { return getVTable()->isDespawnProtected__Fv(this); }
    void invoke_setDespawnProtected() { getVTable()->setDespawnProtected__Fv(this); }
    bool invoke_couldWander() { return getVTable()->couldWander__Fv(this); }
    bool invoke_canCreateParticles() { return getVTable()->canCreateParticles__Fv(this); }
    void invoke_stopCurrentLerp() { getVTable()->stopCurrentLerp__Fv(this); }
    void invoke_PositionLocked() { getVTable()->PositionLocked__Fv(this); }
    void invoke_SetPositionLocked(bool arg1) { getVTable()->SetPositionLocked__Fb(this, arg1); }
    void invoke_TakeGlideCollisionDamage() { getVTable()->TakeGlideCollisionDamage__Fv(this); }
    void invoke_SetGlideCollisionDamage() { getVTable()->SetGlideCollisionDamage__Fb(this); }
    void invoke_GetLiftForceModifier() { getVTable()->GetLiftForceModifier__Fv(this); }
    void invoke_SetLiftForceModifier() { getVTable()->SetLiftForceModifier__Fd(this); }
    void invoke_onLoadedFromSave() { getVTable()->onLoadedFromSave__Fv(this); }
    bool invoke_isUsingItemFlag() { return getVTable()->isUsingItemFlag__Fv(this); }
    void invoke_setUsingItemFlag(bool arg1) { getVTable()->setUsingItemFlag__Fb(this, arg1); }
    void invoke_DoAutoAttackOnTouch() { getVTable()->DoAutoAttackOnTouch__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_startSpinAttack() { getVTable()->startSpinAttack__Fv(this); }
    void invoke_stopSpinAttack() { getVTable()->stopSpinAttack__Fv(this); }
    void invoke_tickLeash() { getVTable()->tickLeash__Fv(this); }
    void invoke_dropLeash() { getVTable()->dropLeash__FbT1(this); }
    void invoke_canBeLeashed() { getVTable()->canBeLeashed__FRCQ2_5boost25shared_ptr__tm__8_6Player(this); }
    bool invoke_isLeashed() { return getVTable()->isLeashed__Fv(this); }
    void invoke_getLeashHolder() { getVTable()->getLeashHolder__Fv(this); }
    bool invoke_isLeashedToPlayer() { return getVTable()->isLeashedToPlayer__FRCQ2_5boost25shared_ptr__tm__8_6Player(this); }
    void invoke_setLeashedTo() { getVTable()->setLeashedTo__FQ2_5boost25shared_ptr__tm__8_6Entityb(this); }
    void invoke_restoreLeashFromSave() { getVTable()->restoreLeashFromSave__Fv(this); }


    //     mcTable.new_usertype<Entity>
    //     (
    //         "Entity",
    //         "absMoveTo", [](Entity *this__, double x, double y, double z, float yaw, float pitch){ this__->absMoveTo(x, y, z, yaw, pitch); },
    //         "clearFire", &Entity::clearFire,
    //         "distanceTo", [](Entity *this__, Vec3 *pos){ return this__->distanceTo(pos->x, pos->y, pos->z); },
    //         "distanceToSqr", [](Entity *this__, Vec3 *pos){ return this__->distanceToSqr(pos->x, pos->y, pos->z); },
    //         "getEyeHeight", &Entity::getEyeHeight,
    //         "getId", &Entity::getId,
    //         "getPos", &Entity::getPos,
    //         "headInWater", &Entity::headInWater,
    //         "isAlive", &Entity::isAlive,
    //         "isOnFire", &Entity::isOnFire,
    //         "isSneaking", &Entity::isSneaking,
    //         "isSprinting", &Entity::isSprinting,
    //         "isSwimming", &Entity::isSwimming,
    //         "kill", &Entity::kill,
    //         "moveTo", &Entity::moveTo,
    //         "setId", &Entity::setId,
    //         "setPos", [](Entity *this__, Vec3 *pos){ this__->setPos(pos->x, pos->y, pos->z); },
    //         "setSecondsOnFire", &Entity::setSecondsOnFire,
    //         "setSneaking", &Entity::setSneaking,
    //         "setSprinting", &Entity::setSprinting,
    //         "level", &Entity::level,
    //         "position", &Entity::position,
    //         "motion", &Entity::motion,
    //         "yaw", &Entity::yaw,
    //         "pitch", &Entity::pitch,
    //         "onGround", &Entity::onGround,
    //         "collidedHorizontally", &Entity::collidedHorizontally,
    //         "collidedVertically", &Entity::collidedVertically,
    //         "collided", &Entity::collided,
    //         "hurting", &Entity::hurting,
    //         "VelocityChanged", &Entity::VelocityChanged,
    //         "isInWeb", &Entity::isInWeb,
    //         "isOutsideBorder", &Entity::isOutsideBorder,
    //         "prevDistanceWalkedModified", &Entity::prevDistanceWalkedModified,
    //         "distanceWalkedModified", &Entity::distanceWalkedModified,
    //         "distanceWalkedOnStepModified", &Entity::distanceWalkedOnStepModified,
    //         "fallDistance", &Entity::fallDistance,
    //         "noClip", &Entity::noClip,
    //         "inWater", &Entity::inWater
    //     );

};
MC_CHECK_SIZE(Entity, 0x350);

} // namespace mc

#include "Entity.inl"
