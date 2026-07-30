#pragma once

#include <libs/mc/internal/common.h>

#include "LivingEntity.hpp"

namespace mc
{

class BlockPathTypes;
class CompoundTag;
class DamageSource;
class DataFixerUpper;
class DifficultyInstance;
class EntityTooltipDataHolder;
class EquipmentSlot;
class HumanoidArm;
class ItemEntity;
class Level;
class Mob;
class MobGroupData;

} // namespace mc

namespace mc_vtbl
{

struct VTable_Mob_Functions : public VTable_LivingEntity_Functions
{
    MC_VFUNC(void, mc::Mob, registerGoals__Fv);
    MC_VFUNC(void, mc::Mob, createNavigation__FP5Level);
    MC_VFUNC(void, mc::Mob, getPathfindingMalus__FPC14BlockPathTypes);
    MC_VFUNC(void, mc::Mob, setPathfindingMalus__FPC14BlockPathTypesf);
    MC_VFUNC(void, mc::Mob, createBodyControl__Fv);
    MC_VFUNC(void, mc::Mob, getLookControl__Fv);
    MC_VFUNC(void, mc::Mob, getMoveControl__Fv);
    MC_VFUNC(void, mc::Mob, getJumpControl__Fv);
    MC_VFUNC(void, mc::Mob, getNavigation__Fv);
    MC_VFUNC(void, mc::Mob, getSensing__Fv);
    MC_VFUNC(void, mc::Mob, getTarget__Fv);
    MC_VFUNC(void, mc::Mob, setTarget__FQ2_5boost33shared_ptr__tm__15_12LivingEntity);
    MC_VFUNC(void, mc::Mob, canAttackType__FUL);
    MC_VFUNC(void, mc::Mob, ate__Fv);
    MC_VFUNC(void, mc::Mob, getAmbientSoundInterval__Fv);
    MC_VFUNC(void, mc::Mob, playAmbientSound__Fv);
    MC_VFUNC(void, mc::Mob, resetAmbientSoundTime__Fv);
    MC_VFUNC(void, mc::Mob, spawnAnim__Fv);
    MC_VFUNC(void, mc::Mob, getAmbientSound__Fv);
    MC_VFUNC(void, mc::Mob, getDeathLoot__Fv);
    MC_VFUNC(void, mc::Mob, getDefaultLootTable__Fv);
    MC_VFUNC(void, mc::Mob, getDefaultGearTable__Fv);
    MC_VFUNC(void, mc::Mob, setZza__Ff);
    MC_VFUNC(void, mc::Mob, setYya__Ff);
    MC_VFUNC(void, mc::Mob, setXxa__Ff);
    MC_VFUNC(void, mc::Mob, pickUpItem__FQ2_5boost31shared_ptr__tm__13_10ItemEntity);
    MC_VFUNC(void, mc::Mob, canHoldItem__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Mob, removeWhenFarAway__Fv);
    MC_VFUNC(void, mc::Mob, checkDespawn__Fv);
    MC_VFUNC(void, mc::Mob, customServerAiStep__Fv);
    MC_VFUNC(void, mc::Mob, getMaxHeadXRot__Fv);
    MC_VFUNC(void, mc::Mob, getMaxHeadYRot__Fv);
    MC_VFUNC(void, mc::Mob, checkSpawnRules__Fv);
    MC_VFUNC(void, mc::Mob, checkSpawnObstruction__Fv);
    MC_VFUNC(void, mc::Mob, getSizeScale__Fv);
    MC_VFUNC(void, mc::Mob, getHeadSizeScale__Fv);
    MC_VFUNC(void, mc::Mob, getMaxSpawnClusterSize__Fv);
    MC_VFUNC(void, mc::Mob, populateDefaultEquipmentSlots__FRC18DifficultyInstance);
    MC_VFUNC(void, mc::Mob, populateDefaultEquipmentEnchantments__FRC18DifficultyInstance);
    MC_VFUNC(void, mc::Mob, finalizeMobSpawn__FRC18DifficultyInstanceP12MobGroupDataRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w);
    MC_VFUNC(void, mc::Mob, finalizeSpawnEggSpawn__Fi);
    MC_VFUNC(bool, mc::Mob, canBeControlledByRider__Fv);
    MC_VFUNC(void, mc::Mob, setDropChance__FPC13EquipmentSlotf);
    MC_VFUNC(bool, mc::Mob, canPickUpLoot__Fv);
    MC_VFUNC(void, mc::Mob, setCanPickUpLoot__Fb);
    MC_VFUNC(bool, mc::Mob, isPersistenceRequired__Fv);
    MC_VFUNC(void, mc::Mob, mobInteract__FRCQ2_5boost25shared_ptr__tm__8_6PlayerQ2_15InteractionHand16EInteractionHand);
    MC_VFUNC(void, mc::Mob, underwaterEjectRider__Fv);
    MC_VFUNC(void, mc::Mob, setNoAi__Fb);
    MC_VFUNC(void, mc::Mob, setLeftHanded__Fb);
    MC_VFUNC(bool, mc::Mob, isNoAi__Fv);
};

struct VTable_Mob : public mc_ghs::VTable, public VTable_Mob_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class Mob : public LivingEntity
{
public:
    unsigned int field_0x5F0;
    unsigned int field_0x5F4;
    unsigned int field_0x5F8;
    unsigned int field_0x5FC;
    unsigned int field_0x600;
    unsigned int field_0x604;
    unsigned int field_0x608;
    unsigned int field_0x60C;
    unsigned int field_0x610;
    unsigned int field_0x614;
    unsigned int field_0x618;
    unsigned int field_0x61C;
    unsigned int field_0x620;
    unsigned int field_0x624;
    unsigned int field_0x628;
    unsigned int field_0x62C;
    unsigned int field_0x630;
    unsigned int field_0x634;
    unsigned int field_0x638;
    unsigned int field_0x63C;
    unsigned int field_0x640;
    unsigned int field_0x644;
    unsigned int field_0x648;
    unsigned int field_0x64C;
    unsigned int field_0x650;
    unsigned int field_0x654;
    unsigned int field_0x658;
    unsigned int field_0x65C;
    unsigned int field_0x660;
    unsigned int field_0x664;
    unsigned int field_0x668;
    unsigned int field_0x66C;
    unsigned int field_0x670;
    unsigned int field_0x674;
    unsigned int field_0x678;
    unsigned int field_0x67C;
    unsigned int field_0x680;
    unsigned int field_0x684;
    unsigned int field_0x688;
    unsigned int field_0x68C;
    unsigned int field_0x690;
    unsigned int field_0x694;
    unsigned int field_0x698;
    unsigned int field_0x69C;
    unsigned int field_0x6A0;
    unsigned int field_0x6A4;
    unsigned int field_0x6A8;
    unsigned int field_0x6AC;
    unsigned int field_0x6B0;
    unsigned int field_0x6B4;
    unsigned int field_0x6B8;
    unsigned int field_0x6BC;
    unsigned int field_0x6C0;
    unsigned int field_0x6C4;
    unsigned int field_0x6C8;
    unsigned int field_0x6CC;
    unsigned int field_0x6D0;
    unsigned int field_0x6D4;
    unsigned int field_0x6D8;
    unsigned int field_0x6DC;
    unsigned int field_0x6E0;
    unsigned int field_0x6E4;
    unsigned int field_0x6E8;
    unsigned int field_0x6EC;
    unsigned int field_0x6F0;
    unsigned int field_0x6F4;
    unsigned int field_0x6F8;
    unsigned int field_0x6FC;
    unsigned int field_0x700;
    unsigned int field_0x704;

    mc_vtbl::VTable_Mob *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_Mob*>(vtable);
    }
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x020B14EC)();
    }
    //void GetType()
    //{
    //    ((void(*)(Mob*))0x020B14EC)(this);
    //}
    // void GetType()
    // {
    //     ((void(*)(Mob*))0x0246D194)(this);
    // }
    static void staticCtor()
    {
        ((void(*)())0x02610A40)();
    }
    //pair<unsigned long long const, SpawnPlacementType(unsigned int arg1, char::hasher const &arg2, char::key_equal const &arg3, boost::unordered::detail::rebind_wrap<char::allocator, char::node>::type const &arg4)
    //{
    //    return ((pair<unsigned long long const,(*)(Mob*,unsigned int,char::hasher const&,char::key_equal const&,boost::unordered::detail::rebind_wrap<char::allocator, char::node>::type const&))0x0261201C)(this, arg1, arg2, arg3, arg4);
    //}
    //pair<unsigned long long const, SpawnPlacementType()
    //{
    //    return ((pair<unsigned long long const,(*)(Mob*))0x02612240)(this);
    //}
    //pair<unsigned long long const, SpawnPlacementType(unsigned int arg1)
    //{
    //    return ((pair<unsigned long long const,(*)(Mob*,unsigned int))0x026122E4)(this, arg1);
    //}
    // pair<unsigned long long const, SpawnPlacementType(unsigned int arg1)
    // {
    //     return ((pair<unsigned long long const,(*)(Mob*,unsigned int))0x026125A4)(this, arg1);
    // }
    //pair<unsigned long long const, SpawnPlacementType(boost::unordered::detail::table<char> const &arg1, boost::unordered::detail::rebind_wrap<char::allocator, char::node>::type const &arg2)
    //{
    //    return ((pair<unsigned long long const,(*)(Mob*,boost::unordered::detail::table<char> const&,boost::unordered::detail::rebind_wrap<char::allocator, char::node>::type const&))0x02612D84)(this, arg1, arg2);
    //}
    //pair<unsigned long long const, SpawnPlacementType(boost::unordered::detail::table<char> const &arg1)
    //{
    //    return ((pair<unsigned long long const,(*)(Mob*,boost::unordered::detail::table<char> const&))0x026130EC)(this, arg1);
    //}
    // pair<unsigned long long const, SpawnPlacementType()
    // {
    //     return ((pair<unsigned long long const,(*)(Mob*))0x02613244)(this);
    // }
    void __dt(bool disposing = true)
    {
        ((void(*)(Mob*,bool))0x02616EC0)(this, disposing);
    }
    ~Mob()
    {
        ((void(*)(Mob*))0x02616EC0)(this);
    }
    void _init()
    {
        ((void(*)(Mob*))0x02644550)(this);
    }
    void registerAttributes()
    {
        ((void(*)(Mob*))0x02644FFC)(this);
    }
    static Mob *__ct(Mob *ptr, Level *arg2)
    {
        return ((Mob*(*)(Mob*,Level*))0x02645104)(ptr, arg2);
    }
    Mob(Level *arg1)
    {
        ((void(*)(Mob*,Level*))0x02645104)(this, arg1);
    }
    void fjDerivedCtorCalls()
    {
        ((void(*)(Mob*))0x02645454)(this);
    }
    void registerGoals()
    {
        ((void(*)(Mob*))0x026454D4)(this);
    }
    void createNavigation(Level *arg1)
    {
        ((void(*)(Mob*,Level*))0x026454D8)(this, arg1);
    }
    void getPathfindingMalus(BlockPathTypes const *arg1)
    {
        ((void(*)(Mob*,BlockPathTypes const*))0x02645640)(this, arg1);
    }
    void setPathfindingMalus(BlockPathTypes const *arg1, float arg2)
    {
        ((void(*)(Mob*,BlockPathTypes const*,float))0x02646138)(this, arg1, arg2);
    }
    void createBodyControl()
    {
        ((void(*)(Mob*))0x02646190)(this);
    }
    void getLookControl()
    {
        ((void(*)(Mob*))0x026461A8)(this);
    }
    void getMoveControl()
    {
        ((void(*)(Mob*))0x026461B0)(this);
    }
    void getJumpControl()
    {
        ((void(*)(Mob*))0x026461B8)(this);
    }
    void getNavigation()
    {
        ((void(*)(Mob*))0x026461C0)(this);
    }
    void getSensing()
    {
        ((void(*)(Mob*))0x026461C8)(this);
    }
    void getTarget()
    {
        ((void(*)(Mob*))0x026461D0)(this);
    }
    void setTarget(mc_boost::shared_ptr<LivingEntity> arg1)
    {
        ((void(*)(Mob*,mc_boost::shared_ptr<LivingEntity>))0x02646264)(this, arg1);
    }
    bool canAttackType(unsigned long long arg1)
    {
        return ((bool(*)(Mob*,unsigned long long))0x0264631C)(this, arg1);
    }
    void ate()
    {
        ((void(*)(Mob*))0x02646344)(this);
    }
    void defineSynchedData()
    {
        ((void(*)(Mob*))0x02646348)(this);
    }
    void getAmbientSoundInterval()
    {
        ((void(*)(Mob*))0x026463D8)(this);
    }
    void playAmbientSound()
    {
        ((void(*)(Mob*))0x026463E0)(this);
    }
    void baseTick()
    {
        ((void(*)(Mob*))0x026464B8)(this);
    }
    void playHurtSound(DamageSource const *arg1)
    {
        ((void(*)(Mob*,DamageSource const*))0x02646560)(this, arg1);
    }
    void resetAmbientSoundTime()
    {
        ((void(*)(Mob*))0x026465BC)(this);
    }
    void getExperienceReward(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(Mob*,mc_boost::shared_ptr<Player>))0x026465FC)(this, arg1);
    }
    void spawnAnim()
    {
        ((void(*)(Mob*))0x02646964)(this);
    }
    void handleEntityEvent(unsigned char arg1, int arg2)
    {
        ((void(*)(Mob*,unsigned char,int))0x02646EAC)(this, arg1, arg2);
    }
    void setLeader(bool arg1)
    {
        ((void(*)(Mob*,bool))0x02646ED4)(this, arg1);
    }
    void tick()
    {
        ((void(*)(Mob*))0x02646EDC)(this);
    }
    void tickHeadTurn(float arg1, float arg2)
    {
        ((void(*)(Mob*,float,float))0x026472E4)(this, arg1, arg2);
    }
    void getAmbientSound()
    {
        ((void(*)(Mob*))0x02647334)(this);
    }
    void getDeathLoot()
    {
        ((void(*)(Mob*))0x0264733C)(this);
    }
    void dropDeathLoot(bool arg1, int arg2)
    {
        ((void(*)(Mob*,bool,int))0x02647344)(this, arg1, arg2);
    }
    static void addDataWalkers(DataFixerUpper *arg1, unsigned long long arg2)
    {
        ((void(*)(DataFixerUpper*,unsigned long long))0x02647724)(arg1, arg2);
    }
    bool isLeftHanded()
    {
        return ((bool(*)(Mob*))0x02647938)(this);
    }
    void addAdditonalSaveData(CompoundTag *arg1)
    {
        ((void(*)(Mob*,CompoundTag*))0x026479BC)(this, arg1);
    }
    void setPersistenceRequired(bool arg1)
    {
        ((void(*)(Mob*,bool))0x0264906C)(this, arg1);
    }
    void readAdditionalSaveData(CompoundTag *arg1)
    {
        ((void(*)(Mob*,CompoundTag*))0x02649074)(this, arg1);
    }
    void getDefaultLootTable()
    {
        ((void(*)(Mob*))0x0264A6B8)(this);
    }
    void getDefaultGearTable()
    {
        ((void(*)(Mob*))0x0264A6C0)(this);
    }
    void dropAllDeathLoot(bool arg1, int arg2, DamageSource const *arg3)
    {
        ((void(*)(Mob*,bool,int,DamageSource const*))0x0264A6C8)(this, arg1, arg2, arg3);
    }
    void setZza(float arg1)
    {
        ((void(*)(Mob*,float))0x0264B110)(this, arg1);
    }
    void setYya(float arg1)
    {
        ((void(*)(Mob*,float))0x0264B118)(this, arg1);
    }
    void setXxa(float arg1)
    {
        ((void(*)(Mob*,float))0x0264B120)(this, arg1);
    }
    void setSpeed(float arg1)
    {
        ((void(*)(Mob*,float))0x0264B128)(this, arg1);
    }
    void aiStep()
    {
        ((void(*)(Mob*))0x0264B194)(this);
    }
    static void getEquipmentSlotForItem(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x0264B694)(arg1);
    }
    void pickUpItem(mc_boost::shared_ptr<ItemEntity> arg1)
    {
        ((void(*)(Mob*,mc_boost::shared_ptr<ItemEntity>))0x0264B8D4)(this, arg1);
    }
    bool canHoldItem(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        return ((bool(*)(Mob*,mc_boost::shared_ptr<ItemInstance>))0x0264C8F0)(this, arg1);
    }
    void removeWhenFarAway()
    {
        ((void(*)(Mob*))0x0264C8F8)(this);
    }
    void checkDespawn()
    {
        ((void(*)(Mob*))0x0264C92C)(this);
    }
    void serverAiStep()
    {
        ((void(*)(Mob*))0x0264CE08)(this);
    }
    void customServerAiStep()
    {
        ((void(*)(Mob*))0x0264D520)(this);
    }
    void getMaxHeadXRot()
    {
        ((void(*)(Mob*))0x0264D524)(this);
    }
    void getMaxHeadYRot()
    {
        ((void(*)(Mob*))0x0264D52C)(this);
    }
    void rotlerp(float arg1, float arg2, float arg3)
    {
        ((void(*)(Mob*,float,float,float))0x0264D534)(this, arg1, arg2, arg3);
    }
    void lookAt(mc_boost::shared_ptr<Entity> arg1, float arg2, float arg3)
    {
        ((void(*)(Mob*,mc_boost::shared_ptr<Entity>,float,float))0x0264D5B8)(this, arg1, arg2, arg3);
    }
    void checkSpawnRules()
    {
        ((void(*)(Mob*))0x0264DAB0)(this);
    }
    void checkSpawnObstruction()
    {
        ((void(*)(Mob*))0x0264DCE4)(this);
    }
    void getSizeScale()
    {
        ((void(*)(Mob*))0x0264E0C4)(this);
    }
    void getHeadSizeScale()
    {
        ((void(*)(Mob*))0x0264E0D0)(this);
    }
    void getMaxSpawnClusterSize()
    {
        ((void(*)(Mob*))0x0264E0DC)(this);
    }
    void getMaxFallDistance()
    {
        ((void(*)(Mob*))0x0264E0E4)(this);
    }
    void getHandSlots()
    {
        ((void(*)(Mob*))0x0264E28C)(this);
    }
    void getArmorSlots()
    {
        ((void(*)(Mob*))0x0264E35C)(this);
    }
    //void getItemSlot(EquipmentSlot const *arg1)
    //{
    //    ((void(*)(Mob*,EquipmentSlot const*))0x0264E42C)(this, arg1);
    //}
    mc_boost::shared_ptr<ItemInstance> getItemSlot(EquipmentSlot const *slot)
    {
        mc_boost::shared_ptr<ItemInstance> result;
        ((void(*)(Mob*,mc_boost::shared_ptr<ItemInstance>&,EquipmentSlot const*))0x0264E42C)(this, result, slot);
        return result;
    }
    void setItemSlot(EquipmentSlot const *arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        ((void(*)(Mob*,EquipmentSlot const*,mc_boost::shared_ptr<ItemInstance>))0x0264E844)(this, arg1, arg2);
    }
    void dropEquipment(bool arg1, int arg2)
    {
        ((void(*)(Mob*,bool,int))0x0264EA68)(this, arg1, arg2);
    }
    static void getEquipmentForSlot(EquipmentSlot const *arg1, int arg2)
    {
        ((void(*)(EquipmentSlot const*,int))0x0264EFD0)(arg1, arg2);
    }
    void populateDefaultEquipmentSlots(DifficultyInstance const &arg1)
    {
        ((void(*)(Mob*,DifficultyInstance const&))0x0264F1A8)(this, arg1);
    }
    void populateDefaultEquipmentEnchantments(DifficultyInstance const &arg1)
    {
        ((void(*)(Mob*,DifficultyInstance const&))0x02650400)(this, arg1);
    }
    void finalizeMobSpawn(DifficultyInstance const &arg1, MobGroupData *arg2, const mstd::wstring &arg3)
    {
        ((void(*)(Mob*,DifficultyInstance const&,MobGroupData*,const mstd::wstring&))0x02650A6C)(this, arg1, arg2, arg3);
    }
    void finalizeSpawnEggSpawn(int arg1)
    {
        ((void(*)(Mob*,int))0x02650AEC)(this, arg1);
    }
    bool canBeControlledByRider()
    {
        return ((bool(*)(Mob*))0x02650AF0)(this);
    }
    void setDropChance(EquipmentSlot const *arg1, float arg2)
    {
        ((void(*)(Mob*,EquipmentSlot const*,float))0x02650AF8)(this, arg1, arg2);
    }
    bool canPickUpLoot()
    {
        return ((bool(*)(Mob*))0x02650B34)(this);
    }
    void setCanPickUpLoot(bool arg1)
    {
        ((void(*)(Mob*,bool))0x02650B3C)(this, arg1);
    }
    bool isPersistenceRequired()
    {
        return ((bool(*)(Mob*))0x02650B44)(this);
    }
    //void interact(mc_boost::shared_ptr<Player> const &arg1, InteractionHand::EInteractionHand arg2)
    //{
    //    ((void(*)(Mob*,mc_boost::shared_ptr<Player> const&,InteractionHand::EInteractionHand))0x02650B4C)(this, arg1, arg2);
    //}
    //void mobInteract(mc_boost::shared_ptr<Player> const &arg1, InteractionHand::EInteractionHand arg2)
    //{
    //    ((void(*)(Mob*,mc_boost::shared_ptr<Player> const&,InteractionHand::EInteractionHand))0x026511FC)(this, arg1, arg2);
    //}
    void underwaterEjectRider()
    {
        ((void(*)(Mob*))0x02651204)(this);
    }
    bool canBeLeashed(mc_boost::shared_ptr<Player> const &arg1)
    {
        return ((bool(*)(Mob*,mc_boost::shared_ptr<Player> const&))0x02651258)(this, arg1);
    }
    void startRiding(mc_boost::shared_ptr<Entity> arg1, bool arg2)
    {
        ((void(*)(Mob*,mc_boost::shared_ptr<Entity>,bool))0x026514B8)(this, arg1, arg2);
    }
    void GetInteractTooltip(EntityTooltipDataHolder const &arg1)
    {
        ((void(*)(Mob*,EntityTooltipDataHolder const&))0x02651600)(this, arg1);
    }
    bool shouldRender(double arg1)
    {
        return ((bool(*)(Mob*,double))0x0265173C)(this, arg1);
    }
    static bool isValidSlotForItem(EquipmentSlot const *arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        return ((bool(*)(EquipmentSlot const*,mc_boost::shared_ptr<ItemInstance>))0x02651984)(arg1, arg2);
    }
    void setSlot(int arg1, mc_boost::shared_ptr<ItemInstance> const &arg2)
    {
        ((void(*)(Mob*,int,mc_boost::shared_ptr<ItemInstance> const&))0x02651AC8)(this, arg1, arg2);
    }

    bool isControlledByLocalInstance()
    {
        return ((bool(*)(Mob*))0x02651DE4)(this);
    }
    bool isEffectiveAi()
    {
        return ((bool(*)(Mob*))0x02651E54)(this);
    }
    void setNoAi(bool arg1)
    {
        ((void(*)(Mob*,bool))0x02651EC4)(this, arg1);
    }
    void setLeftHanded(bool arg1)
    {
        ((void(*)(Mob*,bool))0x02651FB4)(this, arg1);
    }
    bool isNoAi()
    {
        return ((bool(*)(Mob*))0x026520A4)(this);
    }
    void getMainArm()
    {
        ((void(*)(Mob*))0x02652128)(this);
    }
    void setLevel(Level *arg1)
    {
        ((void(*)(Mob*,Level*))0x0265217C)(this, arg1);
    }
    void getName()
    {
        ((void(*)(Mob*))0x02652208)(this);
    } // NOTE: Arguments may be incorrect
    void maxFlockSize()
    {
        ((void(*)(Mob*))0x02652218)(this);
    }
    bool shouldFollow()
    {
        return ((bool(*)(Mob*))0x02652220)(this);
    }
    void setFollowsLeader(bool arg1)
    {
        ((void(*)(Mob*,bool))0x02652288)(this, arg1);
    }
    void followsLeader()
    {
        ((void(*)(Mob*))0x02652290)(this);
    }
    bool isLeader()
    {
        return ((bool(*)(Mob*))0x02652298)(this);
    }

    void invoke_registerGoals() { getVTable()->registerGoals__Fv(this); }
    void invoke_createNavigation() { getVTable()->createNavigation__FP5Level(this); }
    void invoke_getPathfindingMalus() { getVTable()->getPathfindingMalus__FPC14BlockPathTypes(this); }
    void invoke_setPathfindingMalus() { getVTable()->setPathfindingMalus__FPC14BlockPathTypesf(this); }
    void invoke_createBodyControl() { getVTable()->createBodyControl__Fv(this); }
    void invoke_getLookControl() { getVTable()->getLookControl__Fv(this); }
    void invoke_getMoveControl() { getVTable()->getMoveControl__Fv(this); }
    void invoke_getJumpControl() { getVTable()->getJumpControl__Fv(this); }
    void invoke_getNavigation() { getVTable()->getNavigation__Fv(this); }
    void invoke_getSensing() { getVTable()->getSensing__Fv(this); }
    void invoke_getTarget() { getVTable()->getTarget__Fv(this); }
    void invoke_setTarget() { getVTable()->setTarget__FQ2_5boost33shared_ptr__tm__15_12LivingEntity(this); }
    void invoke_canAttackType() { getVTable()->canAttackType__FUL(this); }
    void invoke_ate() { getVTable()->ate__Fv(this); }
    void invoke_getAmbientSoundInterval() { getVTable()->getAmbientSoundInterval__Fv(this); }
    void invoke_playAmbientSound() { getVTable()->playAmbientSound__Fv(this); }
    void invoke_resetAmbientSoundTime() { getVTable()->resetAmbientSoundTime__Fv(this); }
    void invoke_spawnAnim() { getVTable()->spawnAnim__Fv(this); }
    void invoke_getAmbientSound() { getVTable()->getAmbientSound__Fv(this); }
    void invoke_getDeathLoot() { getVTable()->getDeathLoot__Fv(this); }
    void invoke_getDefaultLootTable() { getVTable()->getDefaultLootTable__Fv(this); }
    void invoke_getDefaultGearTable() { getVTable()->getDefaultGearTable__Fv(this); }
    void invoke_setZza() { getVTable()->setZza__Ff(this); }
    void invoke_setYya() { getVTable()->setYya__Ff(this); }
    void invoke_setXxa() { getVTable()->setXxa__Ff(this); }
    void invoke_pickUpItem() { getVTable()->pickUpItem__FQ2_5boost31shared_ptr__tm__13_10ItemEntity(this); }
    void invoke_canHoldItem() { getVTable()->canHoldItem__F35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_removeWhenFarAway() { getVTable()->removeWhenFarAway__Fv(this); }
    void invoke_checkDespawn() { getVTable()->checkDespawn__Fv(this); }
    void invoke_customServerAiStep() { getVTable()->customServerAiStep__Fv(this); }
    void invoke_getMaxHeadXRot() { getVTable()->getMaxHeadXRot__Fv(this); }
    void invoke_getMaxHeadYRot() { getVTable()->getMaxHeadYRot__Fv(this); }
    void invoke_checkSpawnRules() { getVTable()->checkSpawnRules__Fv(this); }
    void invoke_checkSpawnObstruction() { getVTable()->checkSpawnObstruction__Fv(this); }
    void invoke_getSizeScale() { getVTable()->getSizeScale__Fv(this); }
    void invoke_getHeadSizeScale() { getVTable()->getHeadSizeScale__Fv(this); }
    void invoke_getMaxSpawnClusterSize() { getVTable()->getMaxSpawnClusterSize__Fv(this); }
    void invoke_populateDefaultEquipmentSlots() { getVTable()->populateDefaultEquipmentSlots__FRC18DifficultyInstance(this); }
    void invoke_populateDefaultEquipmentEnchantments() { getVTable()->populateDefaultEquipmentEnchantments__FRC18DifficultyInstance(this); }
    void invoke_finalizeMobSpawn() { getVTable()->finalizeMobSpawn__FRC18DifficultyInstanceP12MobGroupDataRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w(this); }
    void invoke_finalizeSpawnEggSpawn() { getVTable()->finalizeSpawnEggSpawn__Fi(this); }
    bool invoke_canBeControlledByRider() { return getVTable()->canBeControlledByRider__Fv(this); }
    void invoke_setDropChance() { getVTable()->setDropChance__FPC13EquipmentSlotf(this); }
    bool invoke_canPickUpLoot() { return getVTable()->canPickUpLoot__Fv(this); }
    void invoke_setCanPickUpLoot() { getVTable()->setCanPickUpLoot__Fb(this); }
    bool invoke_isPersistenceRequired() { return getVTable()->isPersistenceRequired__Fv(this); }
    void invoke_mobInteract() { getVTable()->mobInteract__FRCQ2_5boost25shared_ptr__tm__8_6PlayerQ2_15InteractionHand16EInteractionHand(this); }
    void invoke_underwaterEjectRider() { getVTable()->underwaterEjectRider__Fv(this); }
    void invoke_setNoAi() { getVTable()->setNoAi__Fb(this); }
    void invoke_setLeftHanded() { getVTable()->setLeftHanded__Fb(this); }
    bool invoke_isNoAi() { return getVTable()->isNoAi__Fv(this); }
};
MC_CHECK_SIZE(Mob, 0x708);

} // namespacee mc
