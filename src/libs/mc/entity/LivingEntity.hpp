#pragma once

#include <libs/mc/internal/common.h>
#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/util/InteractionHand.hpp>

#include "Entity.hpp"

namespace mstd { template <typename T> class vector; }

namespace mc
{

class Attribute;
class DamageSource;
class EntityDataAccessor_Base;
class HumanoidArm;
class LivingEntity;
class MobEffect;
class MobEffectInstance;

} // namespace mc

namespace mc_vtbl
{

struct VTable_LivingEntity_Functions : public VTable_Entity_Functions
{
    MC_VFUNC(void, mc::LivingEntity, registerAttributes__Fv);
    MC_VFUNC(bool, mc::LivingEntity, isWaterMob__Fv);
    MC_VFUNC(bool, mc::LivingEntity, breathesWater__Fv);
    MC_VFUNC(bool, mc::LivingEntity, breathesAir__Fv);
    MC_VFUNC(bool, mc::LivingEntity, breathesLava__Fv);
    MC_VFUNC(bool, mc::LivingEntity, breathesSolids__Fv);
    MC_VFUNC(void, mc::LivingEntity, GetSuffocateTime__Fv);
    MC_VFUNC(void, mc::LivingEntity, GetInhaleTime__Fv);
    MC_VFUNC(void, mc::LivingEntity, generatesBubbles__Fv);
    MC_VFUNC(void, mc::LivingEntity, onChangedBlock__FRC8BlockPos);
    MC_VFUNC(bool, mc::LivingEntity, isBaby__Fv);
    MC_VFUNC(void, mc::LivingEntity, tickDeath__Fv);
    MC_VFUNC(void, mc::LivingEntity, shouldDropExperience__Fv);
    MC_VFUNC(void, mc::LivingEntity, decreaseAirSupply__Fi);
    MC_VFUNC(void, mc::LivingEntity, getExperienceReward__FQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(bool, mc::LivingEntity, isAlwaysExperienceDropper__Fv);
    MC_VFUNC(mc::Random*, mc::LivingEntity, getRandom__Fv);
    MC_VFUNC(void, mc::LivingEntity, getLastHurtByMob__Fv);
    MC_VFUNC(void, mc::LivingEntity, getLastHurtByMobTimestamp__Fv);
    MC_VFUNC(void, mc::LivingEntity, __CPR77__setLastHurtByMob__FQ2_5boost33shared_ptr__tm__15_J18J);
    MC_VFUNC(void, mc::LivingEntity, getLastHurtMob__Fv);
    MC_VFUNC(void, mc::LivingEntity, getLastHurtMobTimestamp__Fv);
    MC_VFUNC(void, mc::LivingEntity, setLastHurtMob__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::LivingEntity, getNoActionTime__Fv);
    MC_VFUNC(void, mc::LivingEntity, tickEffects__Fv);
    MC_VFUNC(void, mc::LivingEntity, updateInvisibilityStatus__Fv);
    MC_VFUNC(void, mc::LivingEntity, removeEffectParticles__Fv);
    MC_VFUNC(void, mc::LivingEntity, removeAllEffects__Fv);
    MC_VFUNC(void, mc::LivingEntity, getActiveEffects__Fv);
    MC_VFUNC(bool, mc::LivingEntity, hasEffect__FP9MobEffect);
    MC_VFUNC(void, mc::LivingEntity, getEffect__FP9MobEffect);
    MC_VFUNC(void, mc::LivingEntity, addEffect__FP17MobEffectInstanceRCQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::LivingEntity, addEffectNoUpdate__FP17MobEffectInstance);
    MC_VFUNC(void, mc::LivingEntity, canBeAffected__FP17MobEffectInstance);
    MC_VFUNC(bool, mc::LivingEntity, isInvertedHealAndHarm__Fv);
    MC_VFUNC(void, mc::LivingEntity, removeEffectNoUpdate__FP9MobEffect);
    MC_VFUNC(void, mc::LivingEntity, removeEffect__FP9MobEffect);
    MC_VFUNC(void, mc::LivingEntity, onEffectAdded__FP17MobEffectInstance);
    MC_VFUNC(void, mc::LivingEntity, onEffectUpdated__FP17MobEffectInstanceb);
    MC_VFUNC(void, mc::LivingEntity, onEffectRemoved__FP17MobEffectInstance);
    MC_VFUNC(void, mc::LivingEntity, heal__Ff, float);
    MC_VFUNC(float, mc::LivingEntity, getHealth__Fv);
    MC_VFUNC(void, mc::LivingEntity, setHealth__Ff, float);
    MC_VFUNC(void, mc::LivingEntity, getLastDamageSource__Fv);
    MC_VFUNC(void, mc::LivingEntity, blockUsingShield__FRCQ2_5boost33shared_ptr__tm__15_12LivingEntity);
    MC_VFUNC(void, mc::LivingEntity, playHurtSound__FPC12DamageSource);
    MC_VFUNC(void, mc::LivingEntity, checkTotemDeathProtection__FPC12DamageSource);
    MC_VFUNC(bool, mc::LivingEntity, isDamageSourceBlocked__FPC12DamageSource);
    MC_VFUNC(void, mc::LivingEntity, breakItem__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::LivingEntity, die__FPC12DamageSource);
    MC_VFUNC(void, mc::LivingEntity, dropEquipment__Fbi);
    MC_VFUNC(void, mc::LivingEntity, knockback__FQ2_5boost25shared_ptr__tm__8_6EntityfdT3);
    MC_VFUNC(void, mc::LivingEntity, getHurtSound__FPC12DamageSource);
    MC_VFUNC(void, mc::LivingEntity, getDeathSound__Fv);
    MC_VFUNC(void, mc::LivingEntity, getFallDamageSound__Fi);
    MC_VFUNC(void, mc::LivingEntity, dropAllDeathLoot__FbiPC12DamageSource);
    MC_VFUNC(void, mc::LivingEntity, dropDeathLoot__Fbi);
    MC_VFUNC(bool, mc::LivingEntity, onLadder__Fv);
    MC_VFUNC(bool, mc::LivingEntity, isShootable__Fv);
    MC_VFUNC(void, mc::LivingEntity, getArmorValue__Fv);
    MC_VFUNC(void, mc::LivingEntity, hurtArmor__Ff, float);
    MC_VFUNC(void, mc::LivingEntity, hurtCurrentlyUsedShield__Ff, float);
    MC_VFUNC(void, mc::LivingEntity, getDamageAfterArmorAbsorb__FPC12DamageSourcef);
    MC_VFUNC(void, mc::LivingEntity, getDamageAfterMagicAbsorb__FPC12DamageSourcef);
    MC_VFUNC(void, mc::LivingEntity, actuallyHurt__FPC12DamageSourcef);
    MC_VFUNC(void, mc::LivingEntity, getCombatTracker__Fv);
    MC_VFUNC(void, mc::LivingEntity, getKillCredit__Fv);
    MC_VFUNC(float, mc::LivingEntity, getMaxHealth__Fv);
    MC_VFUNC(void, mc::LivingEntity, getArrowCount__Fv);
    MC_VFUNC(void, mc::LivingEntity, setArrowCount__Fi);
    MC_VFUNC(void, mc::LivingEntity, swing__FQ2_15InteractionHand16EInteractionHand);
    MC_VFUNC(void, mc::LivingEntity, updateSwingTime__Fv);
    MC_VFUNC(void, mc::LivingEntity, getAttribute__FP9Attribute);
    MC_VFUNC(void, mc::LivingEntity, getAttributes__Fv);
    MC_VFUNC(void, mc::LivingEntity, getMobType__Fv);
    MC_VFUNC(void, mc::LivingEntity, getMainHandItem__Fv, mc_boost::shared_ptr<mc::ItemInstance>&);
    MC_VFUNC(void, mc::LivingEntity, getOffhandItem__Fv);
    MC_VFUNC(void, mc::LivingEntity, getItemInHand__FQ2_15InteractionHand16EInteractionHand);
    MC_VFUNC(void, mc::LivingEntity, setItemInHand__FQ2_15InteractionHand16EInteractionHand35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(bool, mc::LivingEntity, hasItemInSlot__FPC13EquipmentSlot);
    MC_VFUNC(mc::not_null_ptr<mc::ItemInstance>, mc::LivingEntity, getItemSlot__FPC13EquipmentSlot, mc::EquipmentSlot const *);
    MC_VFUNC(void, mc::LivingEntity, getItemInHandIcon__F35not_null_ptr__tm__15_12ItemInstancei);
    MC_VFUNC(void, mc::LivingEntity, getSoundVolume__Fv);
    MC_VFUNC(void, mc::LivingEntity, getVoicePitch__Fv);
    MC_VFUNC(bool, mc::LivingEntity, isImmobile__Fv);
    MC_VFUNC(void, mc::LivingEntity, findStandUpPosition__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::LivingEntity, getJumpPower__Fv);
    MC_VFUNC(void, mc::LivingEntity, jumpFromGround__Fv);
    MC_VFUNC(void, mc::LivingEntity, jumpInWater__Fv);
    MC_VFUNC(void, mc::LivingEntity, goDownInWater__Fv);
    MC_VFUNC(void, mc::LivingEntity, jumpInLava__Fv);
    MC_VFUNC(void, mc::LivingEntity, getWaterSlowDown__Fv);
    MC_VFUNC(void, mc::LivingEntity, travel__FfN21);
    MC_VFUNC(void, mc::LivingEntity, updateModelAnimation__Fv);
    MC_VFUNC(float, mc::LivingEntity, getSpeed__Fv);
    MC_VFUNC(void, mc::LivingEntity, setSpeed__Ff, bool);
    MC_VFUNC(void, mc::LivingEntity, doHurtTarget__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(bool, mc::LivingEntity, isSleeping__Fv);
    MC_VFUNC(void, mc::LivingEntity, tickHeadTurn__FfT1);
    MC_VFUNC(void, mc::LivingEntity, aiStep__Fv);
    MC_VFUNC(void, mc::LivingEntity, serverAiStep__Fv);
    MC_VFUNC(void, mc::LivingEntity, pushEntities__Fv);
    MC_VFUNC(void, mc::LivingEntity, doPush__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::LivingEntity, setJumping__Fb, bool);
    MC_VFUNC(void, mc::LivingEntity, take__FQ2_5boost25shared_ptr__tm__8_6Entityi);
    MC_VFUNC(void, mc::LivingEntity, canSee__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(float, mc::LivingEntity, getAttackAnim__Ff, float);
    MC_VFUNC(void, mc::LivingEntity, getSweptVolume__Fv);
    MC_VFUNC(bool, mc::LivingEntity, isEffectiveAi__Fv);
    MC_VFUNC(float, mc::LivingEntity, getAbsorptionAmount__Fv);
    MC_VFUNC(void, mc::LivingEntity, setAbsorptionAmount__Ff, float);
    MC_VFUNC(void, mc::LivingEntity, onEnterCombat__Fv);
    MC_VFUNC(void, mc::LivingEntity, onLeaveCombat__Fv);
    MC_VFUNC(void, mc::LivingEntity, updateEffectVisibility__Fv);
    MC_VFUNC(const mc::HumanoidArm*, mc::LivingEntity, getMainArm__Fv);
    MC_VFUNC(bool, mc::LivingEntity, isUsingItem__Fv);
    MC_VFUNC(void, mc::LivingEntity, getUsedItemHand__Fv);
    MC_VFUNC(void, mc::LivingEntity, updatingUsingItem__Fv);
    MC_VFUNC(void, mc::LivingEntity, startUsingItem__FQ2_15InteractionHand16EInteractionHand);
    MC_VFUNC(void, mc::LivingEntity, spawnItemUseParticles__F35not_null_ptr__tm__15_12ItemInstancei);
    MC_VFUNC(void, mc::LivingEntity, completeUsingItem__Fv);
    MC_VFUNC(void, mc::LivingEntity, getTicksUsingItem__Fv);
    MC_VFUNC(void, mc::LivingEntity, releaseUsingItem__Fv);
    MC_VFUNC(void, mc::LivingEntity, releaseUsingItem__Fi);
    MC_VFUNC(void, mc::LivingEntity, stopUsingItem__Fv);
    MC_VFUNC(bool, mc::LivingEntity, isBlocking__Fv);
    MC_VFUNC(bool, mc::LivingEntity, isFallFlying__Fv);
    MC_VFUNC(void, mc::LivingEntity, getFallFlyingTicks__Fv);
    MC_VFUNC(bool, mc::LivingEntity, isAffectedByPotions__Fv);
    MC_VFUNC(bool, mc::LivingEntity, attackable__Fv);
    MC_VFUNC(void, mc::LivingEntity, setRecordPlayingNearby__FRC8BlockPosb);
    MC_VFUNC(bool, mc::LivingEntity, IsCreativeFlying__Fv);
};

struct VTable_LivingEntity : public mc_ghs::VTable, public VTable_LivingEntity_Functions
{
};

} // namespace mc_vtblce mc_vtbl

namespace mc
{

class LivingEntity : public Entity
{
public:
    unsigned int field_0x350;
    unsigned int field_0x354;
    unsigned int field_0x358;
    unsigned int field_0x35C;
    unsigned int field_0x360;
    unsigned int field_0x364;
    unsigned int field_0x368;
    unsigned int field_0x36C;
    unsigned int field_0x370;
    unsigned int field_0x374;
    unsigned int field_0x378;
    unsigned int field_0x37C;
    unsigned int field_0x380;
    unsigned int field_0x384;
    unsigned int field_0x388;
    unsigned int field_0x38C;
    bool handMoveAnimation;
    unsigned int field_0x394;
    int swingProgressTicks;
    unsigned int field_0x39C;
    unsigned int field_0x3A0;
    unsigned int knockbackTime;
    unsigned int field_0x3A8;
    unsigned int field_0x3AC;
    unsigned int field_0x3B0;
    unsigned int field_0x3B4;
    float swingProgress;
    unsigned int field_0x3BC;
    unsigned int field_0x3C0;
    unsigned int field_0x3C4;
    unsigned int field_0x3C8;
    unsigned int field_0x3CC;
    unsigned int field_0x3D0;
    unsigned int field_0x3D4;
    unsigned int field_0x3D8;
    unsigned int field_0x3DC;
    unsigned int field_0x3E0;
    unsigned int field_0x3E4;
    unsigned int field_0x3E8;
    unsigned int field_0x3EC;
    float field_0x3F0;
    unsigned int field_0x3F4;
    unsigned int field_0x3F8;
    unsigned int field_0x3FC;
    unsigned int field_0x400;
    unsigned int field_0x404;
    unsigned int field_0x408;
    unsigned int field_0x40C;
    unsigned int field_0x410;
    unsigned int field_0x414;
    unsigned int field_0x418;
    unsigned int field_0x41C;
    unsigned int field_0x420;
    unsigned int field_0x424;
    unsigned int field_0x428;
    unsigned int field_0x42C;
    unsigned int field_0x430;
    unsigned int field_0x434;
    unsigned int field_0x438;
    unsigned int field_0x43C;
    unsigned int field_0x440;
    unsigned int field_0x444;
    unsigned int field_0x448;
    unsigned int field_0x44C;
    unsigned int field_0x450;
    unsigned int field_0x454;
    unsigned int field_0x458;
    unsigned int field_0x45C;
    unsigned int field_0x460;
    unsigned int field_0x464;
    unsigned int field_0x468;
    unsigned int field_0x46C;
    unsigned int field_0x470;
    unsigned int field_0x474;
    unsigned int field_0x478;
    unsigned int field_0x47C;
    unsigned int field_0x480;
    unsigned int field_0x484;
    unsigned int field_0x488;
    unsigned int field_0x48C;
    unsigned int field_0x490;
    unsigned int field_0x494;
    unsigned int field_0x498;
    unsigned int field_0x49C;
    unsigned int field_0x4A0;
    bool jumping;
    bool field_0x4A5;
    bool field_0x4A6;
    bool field_0x4A7;
    unsigned int field_0x4A8;
    unsigned int field_0x4AC;
    unsigned int field_0x4B0;
    unsigned int field_0x4B4;
    unsigned int field_0x4B8;
    unsigned int field_0x4BC;
    unsigned int field_0x4C0;
    unsigned int field_0x4C4;
    unsigned int field_0x4C8;
    unsigned int field_0x4CC;
    unsigned int field_0x4D0;
    unsigned int field_0x4D4;
    unsigned int field_0x4D8;
    unsigned int field_0x4DC;
    unsigned int field_0x4E0;
    unsigned int field_0x4E4;
    unsigned int field_0x4E8;
    unsigned int field_0x4EC;
    unsigned int field_0x4F0;
    unsigned int field_0x4F4;
    unsigned int field_0x4F8;
    unsigned int field_0x4FC;
    unsigned int field_0x500;
    unsigned int field_0x504;
    unsigned int field_0x508;
    unsigned int field_0x50C;
    unsigned int field_0x510;
    unsigned int field_0x514;
    unsigned int field_0x518;
    unsigned int field_0x51C;
    unsigned int duration;
    unsigned int field_0x524;
    unsigned int field_0x528;
    unsigned int field_0x52C;
    unsigned int field_0x530;
    unsigned int field_0x534;
    unsigned int field_0x538;
    unsigned int field_0x53C;
    unsigned int field_0x540;
    unsigned int field_0x544;
    unsigned int field_0x548;
    unsigned int field_0x54C;
    unsigned int field_0x550;
    unsigned int field_0x554;
    unsigned int field_0x558;
    unsigned int field_0x55C;
    unsigned int field_0x560;
    unsigned int field_0x564;
    unsigned int field_0x568;
    unsigned int field_0x56C;
    unsigned int field_0x570;
    unsigned int field_0x574;
    unsigned int field_0x578;
    unsigned int field_0x57C;
    unsigned int field_0x580;
    unsigned int field_0x584;
    unsigned int field_0x588;
    unsigned int field_0x58C;
    unsigned int field_0x590;
    unsigned int field_0x594;
    unsigned int field_0x598;
    unsigned int field_0x59C;
    unsigned int field_0x5A0;
    unsigned int field_0x5A4;
    unsigned int field_0x5A8;
    unsigned int field_0x5AC;
    unsigned int field_0x5B0;
    unsigned int field_0x5B4;
    unsigned int field_0x5B8;
    unsigned int field_0x5BC;
    unsigned int field_0x5C0;
    unsigned int field_0x5C4;
    unsigned int field_0x5C8;
    unsigned int field_0x5CC;
    unsigned int field_0x5D0;
    unsigned int field_0x5D4;
    unsigned int field_0x5D8;
    unsigned int field_0x5DC;
    unsigned int field_0x5E0;
    unsigned int field_0x5E4;
    unsigned int field_0x5E8;
    unsigned int field_0x5EC;

    mc_vtbl::VTable_LivingEntity *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_LivingEntity*>(vtable);
    }

    void __dt(bool disposing = true)
    {
        ((void(*)(LivingEntity*,bool))0x02537FF8)(this, disposing);
    }
    void ResetThermalVariables()
    {
        ((void(*)(LivingEntity*))0x0256E108)(this);
    }
    bool isInterpolating()
    {
        return ((bool(*)(LivingEntity*))0x0256E1AC)(this);
    }
    void getLerpToYRot()
    {
        ((void(*)(LivingEntity*))0x0256E1C0)(this);
    }
    void getLerpToXRot()
    {
        ((void(*)(LivingEntity*))0x0256E1C8)(this);
    }
    static void staticCtor()
    {
        ((void(*)())0x0256E384)();
    }
    void kill()
    {
        ((void(*)(LivingEntity*))0x0256E7F8)(this);
    }
    void _init()
    {
        ((void(*)(LivingEntity*))0x0256E818)(this);
    }
    static LivingEntity *__ct(LivingEntity *ptr, Level *arg2)
    {
        return ((LivingEntity*(*)(LivingEntity*,Level*))0x0256F0F0)(ptr, arg2);
    }
    void fjDerivedCtorCalls()
    {
        ((void(*)(LivingEntity*))0x0256F41C)(this);
    }
    void defineSynchedData()
    {
        ((void(*)(LivingEntity*))0x0256F86C)(this);
    }
    void registerAttributes()
    {
        ((void(*)(LivingEntity*))0x0256FA38)(this);
    }
    void checkFallDamage(double arg1, bool arg2, Block *arg3, BlockPos const &arg4)
    {
        ((void(*)(LivingEntity*,double,bool,Block*,BlockPos const&))0x0256FB38)(this, arg1, arg2, arg3, arg4);
    }
    void getInsomniaComponent()
    {
        ((void(*)(LivingEntity*))0x0256FD8C)(this);
    }
    bool isWaterMob()
    {
        return ((bool(*)(LivingEntity*))0x0256FD94)(this);
    }
    void breathesWater()
    {
        ((void(*)(LivingEntity*))0x0256FD9C)(this);
    }
    bool breathesAir()
    {
        return ((bool(*)(LivingEntity*))0x0256FDA4)(this);
    }
    void breathesLava()
    {
        ((void(*)(LivingEntity*))0x0256FDAC)(this);
    }
    void breathesSolids()
    {
        ((void(*)(LivingEntity*))0x0256FDB4)(this);
    }
    void GetSuffocateTime()
    {
        ((void(*)(LivingEntity*))0x0256FDBC)(this);
    }
    void GetInhaleTime()
    {
        ((void(*)(LivingEntity*))0x0256FDC4)(this);
    }
    void GetAirRegenPerTick()
    {
        ((void(*)(LivingEntity*))0x0256FDD0)(this);
    }
    bool canBreathe()
    {
        return ((bool(*)(LivingEntity*))0x0256FE90)(this);
    }
    void generatesBubbles()
    {
        ((void(*)(LivingEntity*))0x0257020C)(this);
    }
    void baseTick()
    {
        ((void(*)(LivingEntity*))0x02570214)(this);
    }
    void onChangedBlock(BlockPos const &arg1)
    {
        ((void(*)(LivingEntity*,BlockPos const&))0x02571CF8)(this, arg1);
    }
    bool isBaby()
    {
        return ((bool(*)(LivingEntity*))0x025721B4)(this);
    }
    void tickDeath()
    {
        ((void(*)(LivingEntity*))0x025721BC)(this);
    }
    bool shouldDropExperience()
    {
        return ((bool(*)(LivingEntity*))0x02572A70)(this);
    }
    void decreaseAirSupply(int arg1)
    {
        ((void(*)(LivingEntity*,int))0x02572AA4)(this, arg1);
    }
    void getExperienceReward(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(LivingEntity*,mc_boost::shared_ptr<Player>))0x02572D88)(this, arg1);
    }
    bool isAlwaysExperienceDropper()
    {
        return ((bool(*)(LivingEntity*))0x02572D90)(this);
    }
    void stopRiding()
    {
        ((void(*)(LivingEntity*))0x02572D98)(this);
    }
    Random *getRandom()
    {
        return ((Random*(*)(LivingEntity*))0x025730CC)(this);
    }
    void getLastHurtByMob(mc_boost::shared_ptr<Entity> &result)
    {
        ((void(*)(LivingEntity*,mc_boost::shared_ptr<Entity>&))0x025730D4)(this, result);
    }
    mc_boost::shared_ptr<Entity> getLastHurtByMob()
    {
        mc_boost::shared_ptr<Entity> result;
        getLastHurtByMob(result);
        return result;
    }
    void getLastHurtByMobTimestamp()
    {
        ((void(*)(LivingEntity*))0x02573168)(this);
    }
    void setLastHurtByMob(mc_boost::shared_ptr<LivingEntity> arg1)
    {
        ((void(*)(LivingEntity*,mc_boost::shared_ptr<LivingEntity>))0x02573170)(this, arg1);
    }
    void getLastHurtMob(mc_boost::shared_ptr<Entity> &result)
    {
        ((void(*)(LivingEntity*,mc_boost::shared_ptr<Entity>&))0x02573238)(this, result);
    }
    mc_boost::shared_ptr<Entity> getLastHurtMob()
    {
        mc_boost::shared_ptr<Entity> result;
        getLastHurtMob(result);
        return result;
    }
    void getLastHurtMobTimestamp()
    {
        ((void(*)(LivingEntity*))0x025732CC)(this);
    }
    void setLastHurtMob(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(LivingEntity*,mc_boost::shared_ptr<Entity>))0x025732D4)(this, arg1);
    }
    void getNoActionTime()
    {
        ((void(*)(LivingEntity*))0x025734F8)(this);
    }
    void playEquipSound(not_null_ptr<ItemInstance> arg1)
    {
        ((void(*)(LivingEntity*,not_null_ptr<ItemInstance>))0x02573500)(this, arg1);
    }
    void addAdditonalSaveData(CompoundTag *arg1)
    {
        ((void(*)(LivingEntity*,CompoundTag*))0x0257405C)(this, arg1);
    }
    void readAdditionalSaveData(CompoundTag *arg1)
    {
        ((void(*)(LivingEntity*,CompoundTag*))0x02575B10)(this, arg1);
    }
    void tickEffects()
    {
        ((void(*)(LivingEntity*))0x02576994)(this);
    }
    static void areAllEffectsAmbient(mstd::vector<MobEffectInstance*> *arg1)
    {
        ((void(*)(mstd::vector<MobEffectInstance*>*))0x02577A8C)(arg1);
    }
    void updateInvisibilityStatus()
    {
        ((void(*)(LivingEntity*))0x02577B6C)(this);
    }
    void removeEffectParticles()
    {
        ((void(*)(LivingEntity*))0x02577EA4)(this);
    }
    void removeAllEffects()
    {
        ((void(*)(LivingEntity*))0x02577F90)(this);
    }
    void getActiveEffects()
    {
        ((void(*)(LivingEntity*))0x025780BC)(this);
    }
    bool hasEffect(MobEffect *arg1)
    {
        return ((bool(*)(LivingEntity*,MobEffect*))0x025781EC)(this, arg1);
    }
    void getEffect(MobEffect *arg1)
    {
        ((void(*)(LivingEntity*,MobEffect*))0x0257822C)(this, arg1);
    }
    void addEffect(MobEffectInstance *arg1, mc_boost::shared_ptr<Entity> const &arg2)
    {
        ((void(*)(LivingEntity*,MobEffectInstance*,mc_boost::shared_ptr<Entity> const&))0x0257840C)(this, arg1, arg2);
    }
    void addEffectNoUpdate(MobEffectInstance *arg1)
    {
        ((void(*)(LivingEntity*,MobEffectInstance*))0x02578558)(this, arg1);
    }
    bool canBeAffected(MobEffectInstance *arg1)
    {
        return ((bool(*)(LivingEntity*,MobEffectInstance*))0x02578684)(this, arg1);
    }
    bool isInvertedHealAndHarm()
    {
        return ((bool(*)(LivingEntity*))0x02578714)(this);
    }
    void removeEffectNoUpdate(MobEffect *arg1)
    {
        ((void(*)(LivingEntity*,MobEffect*))0x0257874C)(this, arg1);
    }
    void removeEffect(MobEffect *arg1)
    {
        ((void(*)(LivingEntity*,MobEffect*))0x025787E0)(this, arg1);
    }
    void onEffectAdded(MobEffectInstance *arg1)
    {
        ((void(*)(LivingEntity*,MobEffectInstance*))0x02578890)(this, arg1);
    }
    void onEffectUpdated(MobEffectInstance *arg1, bool arg2)
    {
        ((void(*)(LivingEntity*,MobEffectInstance*,bool))0x02578B60)(this, arg1, arg2);
    }
    void onEffectRemoved(MobEffectInstance *arg1)
    {
        ((void(*)(LivingEntity*,MobEffectInstance*))0x025790AC)(this, arg1);
    }
    void heal(float arg1)
    {
        ((void(*)(LivingEntity*,float))0x0257937C)(this, arg1);
    }
    float getHealth()
    {
        return ((float(*)(LivingEntity*))0x025793F8)(this);
    }
    void setHealth(float health)
    {
        ((void(*)(LivingEntity*,float))0x02579530)(this, health);
    }
    void hurt(DamageSource const *arg1, float arg2)
    {
        ((void(*)(LivingEntity*,DamageSource const*,float))0x025796CC)(this, arg1, arg2);
    }
    DamageSource const *getLastDamageSource()
    {
        return ((DamageSource const *(*)(LivingEntity*))0x0257B350)(this);
    }
    void blockUsingShield(mc_boost::shared_ptr<LivingEntity> const &arg1)
    {
        ((void(*)(LivingEntity*,mc_boost::shared_ptr<LivingEntity> const&))0x0257B3DC)(this, arg1);
    }
    void playHurtSound(DamageSource const *arg1)
    {
        ((void(*)(LivingEntity*,DamageSource const*))0x0257B678)(this, arg1);
    }
    void checkTotemDeathProtection(DamageSource const *arg1)
    {
        ((void(*)(LivingEntity*,DamageSource const*))0x0257B724)(this, arg1);
    }
    bool isDamageSourceBlocked(DamageSource const *arg1)
    {
        return ((bool(*)(LivingEntity*,DamageSource const*))0x0257C104)(this, arg1);
    }
    void breakItem(not_null_ptr<ItemInstance> arg1)
    {
        ((void(*)(LivingEntity*,not_null_ptr<ItemInstance>))0x0257C180)(this, arg1);
    }
    void die(DamageSource const *arg1)
    {
        ((void(*)(LivingEntity*,DamageSource const*))0x0257CA54)(this, arg1);
    }
    void dropEquipment(bool arg1, int arg2)
    {
        ((void(*)(LivingEntity*,bool,int))0x0257D858)(this, arg1, arg2);
    }
    void knockback(mc_boost::shared_ptr<Entity> arg1, float arg2, double arg3, double arg4)
    {
        ((void(*)(LivingEntity*,mc_boost::shared_ptr<Entity>,float,double,double))0x0257D85C)(this, arg1, arg2, arg3, arg4);
    }
    void getHurtSound(DamageSource const *arg1)
    {
        ((void(*)(LivingEntity*,DamageSource const*))0x0257DA4C)(this, arg1);
    }
    void getDeathSound()
    {
        ((void(*)(LivingEntity*))0x0257DA58)(this);
    }
    void getFallDamageSound(int arg1)
    {
        ((void(*)(LivingEntity*,int))0x0257DA64)(this, arg1);
    }
    void dropAllDeathLoot(bool arg1, int arg2, DamageSource const *arg3)
    {
        ((void(*)(LivingEntity*,bool,int,DamageSource const*))0x0257DA84)(this, arg1, arg2, arg3);
    }
    void dropDeathLoot(bool arg1, int arg2)
    {
        ((void(*)(LivingEntity*,bool,int))0x0257DB00)(this, arg1, arg2);
    }
    void trapdoorUsableAsLadder(BlockPos const &arg1, BlockState const *arg2)
    {
        ((void(*)(LivingEntity*,BlockPos const&,BlockState const*))0x0257DB04)(this, arg1, arg2);
    }
    bool onLadder()
    {
        return ((bool(*)(LivingEntity*))0x0257DCB4)(this);
    }
    bool isShootable()
    {
        return ((bool(*)(LivingEntity*))0x0257DFB4)(this);
    }
    bool isAlive()
    {
        return ((bool(*)(LivingEntity*))0x0257DFBC)(this);
    }
    void causeFallDamage(float arg1, float arg2)
    {
        ((void(*)(LivingEntity*,float,float))0x0257E018)(this, arg1, arg2);
    }
    void animateHurt()
    {
        ((void(*)(LivingEntity*))0x0257E4D8)(this);
    }
    void getArmorValue()
    {
        ((void(*)(LivingEntity*))0x0257E4F4)(this);
    }
    void hurtArmor(float arg1)
    {
        ((void(*)(LivingEntity*,float))0x0257E574)(this, arg1);
    }
    void hurtCurrentlyUsedShield(float arg1)
    {
        ((void(*)(LivingEntity*,float))0x0257E578)(this, arg1);
    }
    void getDamageAfterArmorAbsorb(DamageSource const *arg1, float arg2)
    {
        ((void(*)(LivingEntity*,DamageSource const*,float))0x0257E57C)(this, arg1, arg2);
    }
    void getDamageAfterMagicAbsorb(DamageSource const *arg1, float arg2)
    {
        ((void(*)(LivingEntity*,DamageSource const*,float))0x0257E69C)(this, arg1, arg2);
    }
    void actuallyHurt(DamageSource const *arg1, float arg2)
    {
        ((void(*)(LivingEntity*,DamageSource const*,float))0x0257E9B8)(this, arg1, arg2);
    }
    void spawnEatParticles(ItemInstance const &arg1, int arg2)
    {
        ((void(*)(LivingEntity*,ItemInstance const&,int))0x0257EB84)(this, arg1, arg2);
    }
    void getCombatTracker()
    {
        ((void(*)(LivingEntity*))0x0257F2B4)(this);
    }
    void getKillCredit()
    {
        ((void(*)(LivingEntity*))0x0257F2BC)(this);
    }
    float getMaxHealth()
    {
        return ((float(*)(LivingEntity*))0x0257F6A8)(this);
    }
    int getArrowCount()
    {
        return ((int(*)(LivingEntity*))0x0257F6F0)(this);
    }
    void setArrowCount(int arg1)
    {
        ((void(*)(LivingEntity*,int))0x0257F770)(this, arg1);
    }
    void getCurrentSwingDuration()
    {
        ((void(*)(LivingEntity*))0x0257F800)(this);
    }
    void swing(InteractionHand::EInteractionHand arg1)
    {
        ((void(*)(LivingEntity*,InteractionHand::EInteractionHand))0x0257F980)(this, arg1);
    }
    void handleEntityEvent(unsigned char arg1, int arg2)
    {
        ((void(*)(LivingEntity*,unsigned char,int))0x0258021C)(this, arg1, arg2);
    }
    void outOfWorld()
    {
        ((void(*)(LivingEntity*))0x0258078C)(this);
    }
    void updateSwingTime()
    {
        ((void(*)(LivingEntity*))0x025807AC)(this);
    }
    void getAttribute(Attribute *arg1)
    {
        ((void(*)(LivingEntity*,Attribute*))0x025808E0)(this, arg1);
    }
    void getAttributes()
    {
        ((void(*)(LivingEntity*))0x02580B80)(this);
    }
    void getMobType()
    {
        ((void(*)(LivingEntity*))0x02580CB4)(this);
    }
    void getMainHandItem(not_null_ptr<ItemInstance> &result)
    {
        ((void(*)(LivingEntity*,not_null_ptr<ItemInstance>&))0x02580CBC)(this, result);
    }
    not_null_ptr<ItemInstance> getMainHandItem()
    {
        not_null_ptr<ItemInstance> result;
        getMainHandItem(result);
        return result;
    }
    void getOffhandItem(not_null_ptr<ItemInstance> &result)
    {
        ((void(*)(LivingEntity*,not_null_ptr<ItemInstance>&))0x02580CD4)(this, result);
    }
    not_null_ptr<ItemInstance> getOffhandItem()
    {
        not_null_ptr<ItemInstance> result;
        getOffhandItem(result);
        return result;
    }
    void getItemInHand(not_null_ptr<ItemInstance> &result, InteractionHand::EInteractionHand arg1)
    {
        ((void(*)(LivingEntity*,not_null_ptr<ItemInstance>&,InteractionHand::EInteractionHand))0x02580CEC)(this, result, arg1);
    }
    not_null_ptr<ItemInstance> getItemInHand(InteractionHand::EInteractionHand arg1)
    {
        not_null_ptr<ItemInstance> result;
        getItemInHand(result, arg1);
        return result;
    }
    void setItemInHand(InteractionHand::EInteractionHand arg1, not_null_ptr<ItemInstance> arg2)
    {
        ((void(*)(LivingEntity*,InteractionHand::EInteractionHand,not_null_ptr<ItemInstance>))0x02580E14)(this, arg1, arg2);
    }
    bool hasItemInSlot(EquipmentSlot const *arg1)
    {
        return ((bool(*)(LivingEntity*,EquipmentSlot const*))0x02580FFC)(this, arg1);
    }
    void setSprinting(bool sprinting)
    {
        ((void(*)(LivingEntity*,bool))0x025811C4)(this, sprinting);
    }
    void getItemInHandIcon(not_null_ptr<ItemInstance> arg1, int arg2)
    {
        ((void(*)(LivingEntity*,not_null_ptr<ItemInstance>,int))0x02581298)(this, arg1, arg2);
    }
    void getSoundVolume()
    {
        ((void(*)(LivingEntity*))0x0258143C)(this);
    }
    void getVoicePitch()
    {
        ((void(*)(LivingEntity*))0x02581448)(this);
    }
    bool isImmobile()
    {
        return ((bool(*)(LivingEntity*))0x02581558)(this);
    }
    void findStandUpPosition(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(LivingEntity*,mc_boost::shared_ptr<Entity>))0x0258159C)(this, arg1);
    }
    bool shouldShowName()
    {
        return ((bool(*)(LivingEntity*))0x02582174)(this);
    }
    void getJumpPower()
    {
        ((void(*)(LivingEntity*))0x02582184)(this);
    }
    void jumpFromGround()
    {
        ((void(*)(LivingEntity*))0x02582190)(this);
    }
    void jumpInWater()
    {
        ((void(*)(LivingEntity*))0x02582314)(this);
    }
    void goDownInWater()
    {
        ((void(*)(LivingEntity*))0x0258232C)(this);
    }
    void jumpInLava()
    {
        ((void(*)(LivingEntity*))0x02582344)(this);
    }
    void getWaterSlowDown()
    {
        ((void(*)(LivingEntity*))0x0258235C)(this);
    }
    void getFrictionForTravel()
    {
        ((void(*)(LivingEntity*))0x02582368)(this);
    }
    bool shouldApplyWaterGravity()
    {
        return ((bool(*)(LivingEntity*))0x0258259C)(this);
    }
    void activateElytraSpeedBoost(double arg1)
    {
        ((void(*)(LivingEntity*,double))0x02582848)(this, arg1);
    }
    void CheckThermalAreas()
    {
        ((void(*)(LivingEntity*))0x025828AC)(this);
    }
    static void fallFlyingTravel(double &arg1, double &arg2, double &arg3, Vec3 *arg4, float &arg5, float &arg6, double &arg7, double arg8)
    {
        ((void(*)(double&,double&,double&,Vec3*,float&,float&,double&,double))0x0258456C)(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void travel(float arg1, float arg2, float arg3)
    {
        ((void(*)(LivingEntity*,float,float,float))0x02584860)(this, arg1, arg2, arg3);
    }
    void updateModelAnimation()
    {
        ((void(*)(LivingEntity*))0x02585E30)(this);
    }
    void takeFallFlyingCollisionDamage()
    {
        ((void(*)(LivingEntity*))0x02585F84)(this);
    }
    void getLightColor()
    {
        ((void(*)(LivingEntity*))0x02586338)(this);
    }
    void setBoundingBox(AABB *arg1)
    {
        ((void(*)(LivingEntity*,AABB*))0x025873B0)(this, arg1);
    }
    void getSpeed()
    {
        ((void(*)(LivingEntity*))0x02587778)(this);
    }
    void setSpeed(float arg1)
    {
        ((void(*)(LivingEntity*,float))0x02587780)(this, arg1);
    }
    void doHurtTarget(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(LivingEntity*,mc_boost::shared_ptr<Entity>))0x02587788)(this, arg1);
    }
    bool isSleeping()
    {
        return ((bool(*)(LivingEntity*))0x02587878)(this);
    }
    void updateEquipmentSlots()
    {
        ((void(*)(LivingEntity*))0x02587880)(this);
    }
    void tick()
    {
        ((void(*)(LivingEntity*))0x02588A68)(this);
    }
    void tickHeadTurn(float arg1, float arg2)
    {
        ((void(*)(LivingEntity*,float,float))0x02589314)(this, arg1, arg2);
    }
    void updateFallFlying()
    {
        ((void(*)(LivingEntity*))0x02589454)(this);
    }
    void aiStep()
    {
        ((void(*)(LivingEntity*))0x02589B10)(this);
    }
    void serverAiStep()
    {
        ((void(*)(LivingEntity*))0x0258A4B8)(this);
    }
    void pushEntities()
    {
        ((void(*)(LivingEntity*))0x0258A4BC)(this);
    }
    void doPush(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(LivingEntity*,mc_boost::shared_ptr<Entity>))0x0258AD10)(this, arg1);
    }
    void rideTick()
    {
        ((void(*)(LivingEntity*))0x0258AF34)(this);
    }
    void lerpTo(double arg1, double arg2, double arg3, float arg4, float arg5, int arg6, bool arg7)
    {
        ((void(*)(LivingEntity*,double,double,double,float,float,int,bool))0x0258AF84)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void setJumping(bool arg1)
    {
        ((void(*)(LivingEntity*,bool))0x0258AFA0)(this, arg1);
    }
    void take(mc_boost::shared_ptr<Entity> arg1, int arg2)
    {
        ((void(*)(LivingEntity*,mc_boost::shared_ptr<Entity>,int))0x0258AFA8)(this, arg1, arg2);
    }
    bool canSee(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(LivingEntity*,mc_boost::shared_ptr<Entity>))0x0258B6AC)(this, arg1);
    }
    void getViewVector(float arg1)
    {
        ((void(*)(LivingEntity*,float))0x0258B908)(this, arg1);
    }
    float getAttackAnim(float partialTicks)
    {
        return ((float(*)(LivingEntity*,float))0x0258B95C)(this, partialTicks);
    }
    void getSweptVolume()
    {
        ((void(*)(LivingEntity*))0x0258B98C)(this);
    }
    bool isEffectiveAi()
    {
        return ((bool(*)(LivingEntity*))0x0258B9D8)(this);
    }
    bool isPickable()
    {
        return ((bool(*)(LivingEntity*))0x0258B9EC)(this);
    }
    bool isPushable(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(LivingEntity*,mc_boost::shared_ptr<Entity>))0x0258B9FC)(this, arg1);
    }
    void markHurt()
    {
        ((void(*)(LivingEntity*))0x0258BA6C)(this);
    }
    void getYHeadRot()
    {
        ((void(*)(LivingEntity*))0x0258BB18)(this);
    }
    void setYHeadRot(float arg1)
    {
        ((void(*)(LivingEntity*,float))0x0258BB20)(this, arg1);
    }
    void setYBodyRot(float arg1)
    {
        ((void(*)(LivingEntity*,float))0x0258BB28)(this, arg1);
    }
    void getAbsorptionAmount()
    {
        ((void(*)(LivingEntity*))0x0258BB30)(this);
    }
    void setAbsorptionAmount(float arg1)
    {
        ((void(*)(LivingEntity*,float))0x0258BB38)(this, arg1);
    }
    void onEnterCombat()
    {
        ((void(*)(LivingEntity*))0x0258BB4C)(this);
    }
    void onLeaveCombat()
    {
        ((void(*)(LivingEntity*))0x0258BB50)(this);
    }
    void updateEffectVisibility()
    {
        ((void(*)(LivingEntity*))0x0258BB54)(this);
    }
    bool isUsingItem()
    {
        return ((bool(*)(LivingEntity*))0x0258BB60)(this);
    }
    void getUsedItemHand()
    {
        ((void(*)(LivingEntity*))0x0258BBF0)(this);
    }
    void getUseItemRemainingTicks()
    {
        ((void(*)(LivingEntity*))0x0258BC80)(this);
    }
    void updatingUsingItem()
    {
        ((void(*)(LivingEntity*))0x0258BC88)(this);
    }
    void startUsingItem(InteractionHand::EInteractionHand arg1)
    {
        ((void(*)(LivingEntity*,InteractionHand::EInteractionHand))0x0258BF98)(this, arg1);
    }
    void onSyncedDataUpdated(EntityDataAccessor_Base const *arg1)
    {
        ((void(*)(LivingEntity*,EntityDataAccessor_Base const*))0x0258C300)(this, arg1);
    }
    void spawnItemUseParticles(not_null_ptr<ItemInstance> arg1, int arg2)
    {
        ((void(*)(LivingEntity*,not_null_ptr<ItemInstance>,int))0x0258C738)(this, arg1, arg2);
    }
    void completeUsingItem()
    {
        ((void(*)(LivingEntity*))0x0258CDC0)(this);
    }
    void getTicksUsingItem()
    {
        ((void(*)(LivingEntity*))0x0258D278)(this);
    }
    void releaseUsingItem()
    {
        ((void(*)(LivingEntity*))0x0258D3A4)(this);
    }
    void releaseUsingItem(int arg1)
    {
        ((void(*)(LivingEntity*,int))0x0258D3FC)(this, arg1);
    }
    void stopUsingItem()
    {
        ((void(*)(LivingEntity*))0x0258D75C)(this);
    }
    bool isBlocking()
    {
        return ((bool(*)(LivingEntity*))0x0258D8D8)(this);
    }
    bool isFallFlying()
    {
        return ((bool(*)(LivingEntity*))0x0258DACC)(this);
    }
    void getFallFlyingTicks()
    {
        ((void(*)(LivingEntity*))0x0258DAE0)(this);
    }
    void getElytraProximityWarning()
    {
        ((void(*)(LivingEntity*))0x0258DAE8)(this);
    }
    void getElytraCollisionDistance()
    {
        ((void(*)(LivingEntity*))0x0258DAF0)(this);
    }
    void getUseItem()
    {
        ((void(*)(LivingEntity*))0x0258DAF8)(this);
    }
    void randomTeleport(double arg1, double arg2, double arg3)
    {
        ((void(*)(LivingEntity*,double,double,double))0x0258DBB8)(this, arg1, arg2, arg3);
    }
    bool isAffectedByPotions()
    {
        return ((bool(*)(LivingEntity*))0x0258E4BC)(this);
    }
    bool attackable()
    {
        return ((bool(*)(LivingEntity*))0x0258E4C4)(this);
    }
    void setRecordPlayingNearby(BlockPos const &arg1, bool arg2)
    {
        ((void(*)(LivingEntity*,BlockPos const&,bool))0x0258E4CC)(this, arg1, arg2);
    }
    void getTeam()
    {
        ((void(*)(LivingEntity*))0x0258E4D0)(this);
    }
    void disableFallFlyingState(bool arg1)
    {
        ((void(*)(LivingEntity*,bool))0x0258E57C)(this, arg1);
    }
    bool isFallFlyingStateDisabled()
    {
        return ((bool(*)(LivingEntity*))0x0258E584)(this);
    }
    void stopCurrentLerp()
    {
        ((void(*)(LivingEntity*))0x0258E58C)(this);
    }
    bool IsCreativeFlying()
    {
        return ((bool(*)(LivingEntity*))0x0258E5E4)(this);
    }
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x026027A4)();
    }

    unsigned long long invoke_GetType() { return getVTable()->GetType__Fv(this); }
    void invoke_registerAttributes() { getVTable()->registerAttributes__Fv(this); }
    bool invoke_isWaterMob() { return getVTable()->isWaterMob__Fv(this); }
    bool invoke_breathesWater() { return getVTable()->breathesWater__Fv(this); }
    bool invoke_breathesAir() { return getVTable()->breathesAir__Fv(this); }
    bool invoke_breathesLava() { return getVTable()->breathesLava__Fv(this); }
    bool invoke_breathesSolids() { return getVTable()->breathesSolids__Fv(this); }
    void invoke_GetSuffocateTime() { getVTable()->GetSuffocateTime__Fv(this); }
    void invoke_GetInhaleTime() { getVTable()->GetInhaleTime__Fv(this); }
    void invoke_generatesBubbles() { getVTable()->generatesBubbles__Fv(this); }
    void invoke_onChangedBlock() { getVTable()->onChangedBlock__FRC8BlockPos(this); }
    bool invoke_isBaby() { return getVTable()->isBaby__Fv(this); }
    void invoke_tickDeath() { getVTable()->tickDeath__Fv(this); }
    void invoke_shouldDropExperience() { getVTable()->shouldDropExperience__Fv(this); }
    void invoke_decreaseAirSupply() { getVTable()->decreaseAirSupply__Fi(this); }
    void invoke_getExperienceReward() { getVTable()->getExperienceReward__FQ2_5boost25shared_ptr__tm__8_6Player(this); }
    bool invoke_isAlwaysExperienceDropper() { return getVTable()->isAlwaysExperienceDropper__Fv(this); }
    mc::Random *invoke_getRandom() { return getVTable()->getRandom__Fv(this); }
    void invoke_getLastHurtByMob() { getVTable()->getLastHurtByMob__Fv(this); }
    void invoke_getLastHurtByMobTimestamp() { getVTable()->getLastHurtByMobTimestamp__Fv(this); }
    void invoke_setLastHurtByMob() { getVTable()->__CPR77__setLastHurtByMob__FQ2_5boost33shared_ptr__tm__15_J18J(this); }
    void invoke_getLastHurtMob() { getVTable()->getLastHurtMob__Fv(this); }
    void invoke_getLastHurtMobTimestamp() { getVTable()->getLastHurtMobTimestamp__Fv(this); }
    void invoke_setLastHurtMob() { getVTable()->setLastHurtMob__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_getNoActionTime() { getVTable()->getNoActionTime__Fv(this); }
    void invoke_tickEffects() { getVTable()->tickEffects__Fv(this); }
    void invoke_updateInvisibilityStatus() { getVTable()->updateInvisibilityStatus__Fv(this); }
    void invoke_removeEffectParticles() { getVTable()->removeEffectParticles__Fv(this); }
    void invoke_removeAllEffects() { getVTable()->removeAllEffects__Fv(this); }
    void invoke_getActiveEffects() { getVTable()->getActiveEffects__Fv(this); }
    bool invoke_hasEffect() { return getVTable()->hasEffect__FP9MobEffect(this); }
    void invoke_getEffect() { getVTable()->getEffect__FP9MobEffect(this); }
    void invoke_addEffect() { getVTable()->addEffect__FP17MobEffectInstanceRCQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_addEffectNoUpdate() { getVTable()->addEffectNoUpdate__FP17MobEffectInstance(this); }
    void invoke_canBeAffected() { getVTable()->canBeAffected__FP17MobEffectInstance(this); }
    bool invoke_isInvertedHealAndHarm() { return getVTable()->isInvertedHealAndHarm__Fv(this); }
    void invoke_removeEffectNoUpdate() { getVTable()->removeEffectNoUpdate__FP9MobEffect(this); }
    void invoke_removeEffect() { getVTable()->removeEffect__FP9MobEffect(this); }
    void invoke_onEffectAdded() { getVTable()->onEffectAdded__FP17MobEffectInstance(this); }
    void invoke_onEffectUpdated() { getVTable()->onEffectUpdated__FP17MobEffectInstanceb(this); }
    void invoke_onEffectRemoved() { getVTable()->onEffectRemoved__FP17MobEffectInstance(this); }
    void invoke_heal(float arg1) { getVTable()->heal__Ff(this, arg1); }
    float invoke_getHealth() { return getVTable()->getHealth__Fv(this); }
    void invoke_setHealth(float arg1) { getVTable()->setHealth__Ff(this, arg1); }
    void invoke_getLastDamageSource() { getVTable()->getLastDamageSource__Fv(this); }
    void invoke_blockUsingShield() { getVTable()->blockUsingShield__FRCQ2_5boost33shared_ptr__tm__15_12LivingEntity(this); }
    void invoke_playHurtSound() { getVTable()->playHurtSound__FPC12DamageSource(this); }
    void invoke_checkTotemDeathProtection() { getVTable()->checkTotemDeathProtection__FPC12DamageSource(this); }
    bool invoke_isDamageSourceBlocked() { return getVTable()->isDamageSourceBlocked__FPC12DamageSource(this); }
    void invoke_breakItem() { getVTable()->breakItem__F35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_die() { getVTable()->die__FPC12DamageSource(this); }
    void invoke_dropEquipment() { getVTable()->dropEquipment__Fbi(this); }
    void invoke_knockback() { getVTable()->knockback__FQ2_5boost25shared_ptr__tm__8_6EntityfdT3(this); }
    void invoke_getHurtSound() { getVTable()->getHurtSound__FPC12DamageSource(this); }
    void invoke_getDeathSound() { getVTable()->getDeathSound__Fv(this); }
    void invoke_getFallDamageSound() { getVTable()->getFallDamageSound__Fi(this); }
    void invoke_dropAllDeathLoot() { getVTable()->dropAllDeathLoot__FbiPC12DamageSource(this); }
    void invoke_dropDeathLoot() { getVTable()->dropDeathLoot__Fbi(this); }
    bool invoke_onLadder() { return getVTable()->onLadder__Fv(this); }
    bool invoke_isShootable() { return getVTable()->isShootable__Fv(this); }
    void invoke_getArmorValue() { getVTable()->getArmorValue__Fv(this); }
    void invoke_hurtArmor(float arg1) { getVTable()->hurtArmor__Ff(this, arg1); }
    void invoke_hurtCurrentlyUsedShield(float arg1) { getVTable()->hurtCurrentlyUsedShield__Ff(this, arg1); }
    void invoke_getDamageAfterArmorAbsorb() { getVTable()->getDamageAfterArmorAbsorb__FPC12DamageSourcef(this); }
    void invoke_getDamageAfterMagicAbsorb() { getVTable()->getDamageAfterMagicAbsorb__FPC12DamageSourcef(this); }
    void invoke_actuallyHurt() { getVTable()->actuallyHurt__FPC12DamageSourcef(this); }
    void invoke_getCombatTracker() { getVTable()->getCombatTracker__Fv(this); }
    void invoke_getKillCredit() { getVTable()->getKillCredit__Fv(this); }
    float invoke_getMaxHealth() { return getVTable()->getMaxHealth__Fv(this); }
    void invoke_getArrowCount() { getVTable()->getArrowCount__Fv(this); }
    void invoke_setArrowCount() { getVTable()->setArrowCount__Fi(this); }
    void invoke_swing() { getVTable()->swing__FQ2_15InteractionHand16EInteractionHand(this); }
    void invoke_updateSwingTime() { getVTable()->updateSwingTime__Fv(this); }
    void invoke_getAttribute() { getVTable()->getAttribute__FP9Attribute(this); }
    void invoke_getAttributes() { getVTable()->getAttributes__Fv(this); }
    void invoke_getMobType() { getVTable()->getMobType__Fv(this); }
    void invoke_getMainHandItem(not_null_ptr<ItemInstance> &result) { getVTable()->getMainHandItem__Fv(this, result); }
    not_null_ptr<ItemInstance> invoke_getMainHandItem();
    void invoke_getOffhandItem() { getVTable()->getOffhandItem__Fv(this); }
    void invoke_getItemInHand() { getVTable()->getItemInHand__FQ2_15InteractionHand16EInteractionHand(this); }
    void invoke_setItemInHand() { getVTable()->setItemInHand__FQ2_15InteractionHand16EInteractionHand35not_null_ptr__tm__15_12ItemInstance(this); }
    bool invoke_hasItemInSlot() { return getVTable()->hasItemInSlot__FPC13EquipmentSlot(this); }
    not_null_ptr<ItemInstance> invoke_getItemSlot(EquipmentSlot const *slot) { return getVTable()->getItemSlot__FPC13EquipmentSlot(this, slot); }
    void invoke_getItemInHandIcon() { getVTable()->getItemInHandIcon__F35not_null_ptr__tm__15_12ItemInstancei(this); }
    void invoke_getSoundVolume() { getVTable()->getSoundVolume__Fv(this); }
    void invoke_getVoicePitch() { getVTable()->getVoicePitch__Fv(this); }
    bool invoke_isImmobile() { return getVTable()->isImmobile__Fv(this); }
    void invoke_findStandUpPosition() { getVTable()->findStandUpPosition__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_getJumpPower() { getVTable()->getJumpPower__Fv(this); }
    void invoke_jumpFromGround() { getVTable()->jumpFromGround__Fv(this); }
    void invoke_jumpInWater() { getVTable()->jumpInWater__Fv(this); }
    void invoke_goDownInWater() { getVTable()->goDownInWater__Fv(this); }
    void invoke_jumpInLava() { getVTable()->jumpInLava__Fv(this); }
    void invoke_getWaterSlowDown() { getVTable()->getWaterSlowDown__Fv(this); }
    void invoke_travel() { getVTable()->travel__FfN21(this); }
    void invoke_updateModelAnimation() { getVTable()->updateModelAnimation__Fv(this); }
    float invoke_getSpeed() { return getVTable()->getSpeed__Fv(this); }
    void invoke_setSpeed(bool arg1) { getVTable()->setSpeed__Ff(this, arg1); }
    void invoke_doHurtTarget() { getVTable()->doHurtTarget__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    bool invoke_isSleeping() { return getVTable()->isSleeping__Fv(this); }
    void invoke_tickHeadTurn() { getVTable()->tickHeadTurn__FfT1(this); }
    void invoke_aiStep() { getVTable()->aiStep__Fv(this); }
    void invoke_serverAiStep() { getVTable()->serverAiStep__Fv(this); }
    void invoke_pushEntities() { getVTable()->pushEntities__Fv(this); }
    void invoke_doPush() { getVTable()->doPush__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_setJumping(bool arg1) { getVTable()->setJumping__Fb(this, arg1); }
    void invoke_take() { getVTable()->take__FQ2_5boost25shared_ptr__tm__8_6Entityi(this); }
    void invoke_canSee() { getVTable()->canSee__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    float invoke_getAttackAnim(float partialTicks) { return getVTable()->getAttackAnim__Ff(this, partialTicks); }
    void invoke_getSweptVolume() { getVTable()->getSweptVolume__Fv(this); }
    bool invoke_isEffectiveAi() { return getVTable()->isEffectiveAi__Fv(this); }
    float invoke_getAbsorptionAmount() { return getVTable()->getAbsorptionAmount__Fv(this); }
    void invoke_setAbsorptionAmount(float arg1) { getVTable()->setAbsorptionAmount__Ff(this, arg1); }
    void invoke_onEnterCombat() { getVTable()->onEnterCombat__Fv(this); }
    void invoke_onLeaveCombat() { getVTable()->onLeaveCombat__Fv(this); }
    void invoke_updateEffectVisibility() { getVTable()->updateEffectVisibility__Fv(this); }
    const mc::HumanoidArm *invoke_getMainArm() { return getVTable()->getMainArm__Fv(this); }
    bool invoke_isUsingItem() { return getVTable()->isUsingItem__Fv(this); }
    void invoke_getUsedItemHand() { getVTable()->getUsedItemHand__Fv(this); }
    void invoke_updatingUsingItem() { getVTable()->updatingUsingItem__Fv(this); }
    void invoke_startUsingItem() { getVTable()->startUsingItem__FQ2_15InteractionHand16EInteractionHand(this); }
    void invoke_spawnItemUseParticles() { getVTable()->spawnItemUseParticles__F35not_null_ptr__tm__15_12ItemInstancei(this); }
    void invoke_completeUsingItem() { getVTable()->completeUsingItem__Fv(this); }
    void invoke_getTicksUsingItem() { getVTable()->getTicksUsingItem__Fv(this); }
    // void invoke_releaseUsingItem() { getVTable()->releaseUsingItem__Fv(this); }
    // void invoke_releaseUsingItem() { getVTable()->releaseUsingItem__Fi(this); }
    void invoke_stopUsingItem() { getVTable()->stopUsingItem__Fv(this); }
    bool invoke_isBlocking() { return getVTable()->isBlocking__Fv(this); }
    bool invoke_isFallFlying() { return getVTable()->isFallFlying__Fv(this); }
    void invoke_getFallFlyingTicks() { getVTable()->getFallFlyingTicks__Fv(this); }
    bool invoke_isAffectedByPotions() { return getVTable()->isAffectedByPotions__Fv(this); }
    bool invoke_attackable() { return getVTable()->attackable__Fv(this); }
    void invoke_setRecordPlayingNearby() { getVTable()->setRecordPlayingNearby__FRC8BlockPosb(this); }
    bool invoke_IsCreativeFlying() { return getVTable()->IsCreativeFlying__Fv(this); }



};
MC_CHECK_SIZE(LivingEntity, 0x5F0);

} // namespace mc
