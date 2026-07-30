#pragma once

#include "PlayerUID.hpp"
#include <libs/mc/network/packet/clientbound/ClientboundChatPacket.hpp>
#include <libs/mc/util/Abilities.hpp>
#include <libs/mc/util/ArrayWithLength.hpp>
#include <libs/mc/util/FoodData.hpp>

#include "../LivingEntity.hpp"

#include <string>

namespace mc
{

class AbstractContainerMenu;
class AbstractHorse;
class Achievement;
class BaseCommandBlock;
class CameraController;
class CommandBlockEntity;
class Container;
class DamageSource;
class EntityDataAccessor_Base;
class GameMode;
class GameType;
class HumanoidArm;
class InteractionObject;
class Inventory;
class InventoryMenu;
class ItemEntity;
class LockCode;
class Merchant;
class ModelPart;
class PlayerEnderChestContainer;
class PlayerModelPart;
class SignBlockEntity;
class Stat;

} // namespace mc

namespace mc_vtbl
{

struct VTable_Player_Functions : public VTable_LivingEntity_Functions
{
    MC_VFUNC(void, mc::Player, updateFrameTick__Fv);
    MC_VFUNC(void, mc::Player, closeContainer__Fv);
    MC_VFUNC(void, mc::Player, touch__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Player, getScore__Fv);
    MC_VFUNC(void, mc::Player, setScore__Fi);
    MC_VFUNC(void, mc::Player, increaseScore__Fi);
    MC_VFUNC(void, mc::Player, drop__Fb);
    MC_VFUNC(void, mc::Player, reallyDrop__FQ2_5boost31shared_ptr__tm__13_10ItemEntity);
    MC_VFUNC(void, mc::Player, GetThirdPersonView__Fb);
    MC_VFUNC(void, mc::Player, SetThirdPersonView__Fi);
    MC_VFUNC(void, mc::Player, CanChangeThirdPersonView__Fv);
    MC_VFUNC(void, mc::Player, GetCameraController__Fv);
    MC_VFUNC(void, mc::Player, SetCameraController__FP16CameraControllerb);
    MC_VFUNC(void, mc::Player, canHarmPlayer__FQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::Player, canHarmPlayer__FQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w);
    MC_VFUNC(void, mc::Player, getArmorCoverPercentage__Fv);
    MC_VFUNC(void, mc::Player, openTextEdit__FQ2_5boost36shared_ptr__tm__18_15SignBlockEntity, mc_boost::shared_ptr<mc::SignBlockEntity>);
    MC_VFUNC(void, mc::Player, openMinecartCommandBlock__FQ2_5boost37shared_ptr__tm__19_16BaseCommandBlock);
    MC_VFUNC(void, mc::Player, openCommandBlock__FQ2_5boost39shared_ptr__tm__21_18CommandBlockEntity);
    MC_VFUNC(void, mc::Player, openTrading__FQ2_5boost28shared_ptr__tm__10_8MerchantRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wi);
    MC_VFUNC(void, mc::Player, openContainer__FQ2_5boost29shared_ptr__tm__11_9Container);
    MC_VFUNC(void, mc::Player, openHorseInventory__FQ2_5boost34shared_ptr__tm__16_13AbstractHorseQ2_5boost29shared_ptr__tm__11_9Container);
    MC_VFUNC(void, mc::Player, startBlockInteraction__FR17InteractionObject);
    MC_VFUNC(void, mc::Player, openItemInstanceGui__F35not_null_ptr__tm__15_12ItemInstanceQ2_15InteractionHand16EInteractionHand);
    MC_VFUNC(void, mc::Player, interactOn__FQ2_5boost25shared_ptr__tm__8_6EntityQ2_15InteractionHand16EInteractionHand);
    MC_VFUNC(void, mc::Player, attack__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Player, disableShield__Fb);
    MC_VFUNC(void, mc::Player, crit__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Player, magicCrit__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Player, respawn__Fv);
    MC_VFUNC(void, mc::Player, isLocalPlayer__Fv);
    MC_VFUNC(void, mc::Player, getGameProfile__Fv);
    MC_VFUNC(void, mc::Player, startSleepInBed__FRC8BlockPosb);
    MC_VFUNC(void, mc::Player, stopSleepInBed__FbN21);
    MC_VFUNC(void, mc::Player, displayClientMessage__Fib);
    MC_VFUNC(void, mc::Player, getRespawnPosition__Fv);
    MC_VFUNC(void, mc::Player, isRespawnForced__Fv);
    MC_VFUNC(void, mc::Player, setRespawnPosition__FP8BlockPosb);
    MC_VFUNC(void, mc::Player, hasAchievement__FP11Achievement);
    MC_VFUNC(void, mc::Player, awardStat__FP4Stat25arrayWithLength__tm__3_Uc, mc::Stat*, mc::arrayWithLength<unsigned char>);
    MC_VFUNC(void, mc::Player, resetStat__FP4Stat);
    MC_VFUNC(void, mc::Player, checkMovementStatistiscs__FdN21);
    MC_VFUNC(void, mc::Player, increaseXp__Fi);
    MC_VFUNC(void, mc::Player, getEnchantmentSeed__Fv);
    MC_VFUNC(void, mc::Player, onEnchantmentPerformed__Fi);
    MC_VFUNC(void, mc::Player, giveExperienceLevels__Fi);
    MC_VFUNC(void, mc::Player, mayBuild__Fv);
    MC_VFUNC(void, mc::Player, mayUseItemAt__FRC8BlockPosPC9Direction35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Player, onUpdateAbilities__Fv);
    MC_VFUNC(void, mc::Player, setGameMode__FPC8GameType);
    MC_VFUNC(void, mc::Player, __pure_virtual_called);
    MC_VFUNC(void, mc::Player, GetScoreboard__Fv);
    MC_VFUNC(void, mc::Player, onCrafted__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Player, getTexture__Fv);
    MC_VFUNC(void, mc::Player, setCustomSkin__FUi);
    MC_VFUNC(void, mc::Player, setCustomCape__FUi);
    MC_VFUNC(void, mc::Player, handleCollectItem__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Player, SetCamera__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Player, SpectatePlayerNext__Fv);
    MC_VFUNC(void, mc::Player, SpectatePlayerPrev__Fv);
    MC_VFUNC(void, mc::Player, StopSpectatingPlayer__Fv);
    MC_VFUNC(void, mc::Player, IsSpectatingOtherPlayer__Fv);
    MC_VFUNC(void, mc::Player, __pure_virtual_called_1);
    MC_VFUNC(mc::GameMode*, mc::Player, GetGameMode__Fv);
    MC_VFUNC(void, mc::Player, AutoEquip__FR35not_null_ptr__tm__15_12ItemInstanceT1Rb);
    MC_VFUNC(void, mc::Player, OnEquipArmor__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Player, OnTakeFromAnvil__F35not_null_ptr__tm__15_12ItemInstance);
};

struct VTable_Player : public mc_ghs::VTable, public VTable_Player_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class Player : public LivingEntity
{
public:
    enum EPlayerGamePrivileges
    {
        ALLOWED_TO_FLY = 5
    };

    enum class TimerAchievements
    {
    };

    class PreventsMeFromSleeping
    {
    public:
        static PreventsMeFromSleeping *__ct(PreventsMeFromSleeping *ptr, mc_boost::shared_ptr<Player> arg2)
        {
            return ((PreventsMeFromSleeping*(*)(PreventsMeFromSleeping*,mc_boost::shared_ptr<Player>))0x02720990)(ptr, arg2);
        }
        // PreventsMeFromSleeping(mc_boost::shared_ptr<Player> arg1)
        // {
        //     ((void(*)(PreventsMeFromSleeping*,mc_boost::shared_ptr<Player>))0x02720990)(this, arg1);
        // }
        void apply(mc_boost::shared_ptr<Entity> arg1)
        {
            ((void(*)(PreventsMeFromSleeping*,mc_boost::shared_ptr<Entity>))0x0272D030)(this, arg1);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(PreventsMeFromSleeping*,bool))0x027CD524)(this, disposing);
        }
        // ~PreventsMeFromSleeping()
        // {
        //     ((void(*)(PreventsMeFromSleeping*))0x027CD524)(this);
        // }
    };

    class ChatVisiblity
    {
    public:
        static ChatVisiblity *__ct(ChatVisiblity *ptr, int arg2)
        {
            return ((ChatVisiblity*(*)(ChatVisiblity*,int))0x0272CFE0)(ptr, arg2);
        }
        // ChatVisiblity(int arg1)
        // {
        //     ((void(*)(ChatVisiblity*,int))0x0272CFE0)(this, arg1);
        // }
    };

    Inventory *inventory;
    unsigned int field_0x5F4;
    unsigned int enderChestInventory;
    unsigned int field_0x5FC;
    InventoryMenu *inventoryMenu;
    AbstractContainerMenu *currentContainer;
    FoodData foodData;
    unsigned int field_0x61C;
    unsigned int field_0x620;
    unsigned int field_0x624;
    unsigned int field_0x628;
    mstd::wstring customSkinPath;
    mstd::wstring customCapePath;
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
    unsigned int field_0x708;
    Abilities abilities;
    unsigned int xpLevel;
    unsigned int xpMiddleLevel;
    float xpNeedNextLevel;
    Entity *thrownItem;
    unsigned int field_0x72C;
    unsigned int field_0x730;
    float redirection; //default: 0.02f
    unsigned int field_0x738;
    unsigned int field_0x73C;
    mstd::wstring name;
    unsigned int field_0x760;
    not_null_ptr<ItemInstance> handHoldItem;
    unsigned int field_0x76C;
    unsigned int field_0x770;
    unsigned int field_0x774;
    unsigned int field_0x778;
    unsigned int field_0x77C;
    unsigned int field_0x780;
    PlayerUID firstUid;
    PlayerUID secondUid;
    PlayerUID thirdUid;
    unsigned int field_0x7C0;
    unsigned int field_0x7C4;
    unsigned int field_0x7C8;
    unsigned int field_0x7CC;
    unsigned int field_0x7D0;
    unsigned int field_0x7D4;
    unsigned int field_0x7D8;
    unsigned int customSkinId;
    unsigned int customCapeId;
    int colourIndex;
    unsigned int field_0x7E8;
    unsigned int field_0x7EC;
    unsigned int field_0x7F0;
    unsigned int field_0x7F4;
    unsigned int field_0x7F8;
    unsigned int field_0x7FC;
    unsigned int field_0x800;
    unsigned int field_0x804;
    unsigned int field_0x808;
    mc_boost::shared_ptr<Entity> spectatorEntity;
    bool isPedestal;
    bool field_0x815;
    bool field_0x816;
    bool field_0x817;
    unsigned int field_0x818;
    unsigned int field_0x81C;
    unsigned int field_0x820;
    unsigned int field_0x824;
    bool field_0x828;
    bool field_0x829;
    bool field_0x82A;
    bool isSpectatorMode;
    unsigned int field_0x82C;
    unsigned int field_0x830;
    unsigned int field_0x834;
    unsigned int field_0x838;
    unsigned int field_0x83C;
    float field_0x840;
    float field_0x844;
    float field_0x848;
    float field_0x84C;
    unsigned int field_0x850;
    unsigned int field_0x854;
    unsigned int field_0x858;
    unsigned int field_0x85C;
    unsigned int field_0x860;
    unsigned int field_0x864;

    mc_vtbl::VTable_Player *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_Player*>(vtable);
    }

    mstd::wstring *createDisplayName();
    std::string getDisplayName();

    void __dt(bool disposing = true)
    {
        ((void(*)(Player*,bool))0x026D285C)(this, disposing);
    }
    // ~Player()
    // {
    //     ((void(*)(Player*))0x026D285C)(this);
    // }
    // void getDisplayName()
    // {
    //     ((void(*)(Player*))0x026D2EDC)(this);
    // }
    bool isSendMessageEnabled()
    {
        return ((bool(*)(Player*))0x026D2F80)(this);
    }
    void SetPowerupTicks(MC_UNDEFINED_TYPE(PowerupItems::eGlide_Timed_Powerup_ID) arg1, int arg2)
    {
        ((void(*)(Player*,MC_UNDEFINED_TYPE(PowerupItems::eGlide_Timed_Powerup_ID),int))0x0270ACC8)(this, arg1, arg2);
    }
    bool isStarving()
    {
        return ((bool(*)(Player*))0x0270BC78)(this);
    }
    void tickArmor()
    {
        ((void(*)(Player*))0x0270BC8C)(this);
    }
    static void staticCtor()
    {
        ((void(*)())0x0270BEAC)();
    }
    void _init()
    {
        ((void(*)(Player*))0x0270D4EC)(this);
    }
    static Player *__ct(Player *ptr, Level *arg2, const mstd::wstring &arg3)
    {
        return ((Player*(*)(Player*,Level*,const mstd::wstring&))0x0270E1A8)(ptr, arg2, arg3);
    }
    // Player(Level *arg1, const mstd::wstring &arg2)
    // {
    //     ((void(*)(Player*,Level*,const mstd::wstring&))0x0270E1A8)(this, arg1, arg2);
    // }
    void registerAttributes()
    {
        ((void(*)(Player*))0x0270E7A0)(this);
    }
    void defineSynchedData()
    {
        ((void(*)(Player*))0x0270EC80)(this);
    }
    bool shouldRenderAtSqrDistance(double arg1)
    {
        return ((bool(*)(Player*,double))0x0270EF10)(this, arg1);
    }
    bool shouldTick()
    {
        return ((bool(*)(Player*))0x0270EFCC)(this);
    }
    bool checkBedExists()
    {
        return ((bool(*)(Player*))0x0270EFD4)(this);
    }
    void updateFrameTick()
    {
        ((void(*)(Player*))0x0270F030)(this);
    }
    void getSUID()
    {
        ((void(*)(Player*))0x0270F37C)(this);
    }
    void AwardTimerAchievement(Player::TimerAchievements arg1)
    {
        ((void(*)(Player*,Player::TimerAchievements))0x0270F44C)(this, arg1);
    }
    void CheckTimerAchievements()
    {
        ((void(*)(Player*))0x0270F57C)(this);
    }
    static void getPlayerGamePrivilege(unsigned int arg1, Player::EPlayerGamePrivileges arg2)
    {
        ((void(*)(unsigned int,Player::EPlayerGamePrivileges))0x0270F62C)(arg1, arg2);
    }
    void getPlayerGamePrivilege(Player::EPlayerGamePrivileges arg1)
    {
        ((void(*)(Player*,Player::EPlayerGamePrivileges))0x0270F65C)(this, arg1);
    }
    bool hasInvulnerablePrivilege()
    {
        return ((bool(*)(Player*))0x0270F670)(this);
    }
    void tickCamera()
    {
        ((void(*)(Player*))0x0270F6F0)(this);
    }
    void moveCloak()
    {
        ((void(*)(Player*))0x0270FA70)(this);
    }
    void resetAttackStrengthTicker()
    {
        ((void(*)(Player*))0x0270FB40)(this);
    }
    void updatePlayerSize()
    {
        ((void(*)(Player*))0x0270FB4C)(this);
    }
    void PlayerRingSoundEffect(int arg1)
    {
        ((void(*)(Player*,int))0x0270FD94)(this, arg1);
    }
    void tick()
    {
        ((void(*)(Player*))0x02710080)(this);
    }
    void getPortalWaitTime()
    {
        ((void(*)(Player*))0x02711DA8)(this);
    }
    void GetSuffocateTime()
    {
        ((void(*)(Player*))0x02711DC0)(this);
    }
    void GetInhaleTime()
    {
        ((void(*)(Player*))0x02711DC8)(this);
    }
    void generatesBubbles()
    {
        ((void(*)(Player*))0x02711DD4)(this);
    }
    void getSwimSound()
    {
        ((void(*)(Player*))0x02711DDC)(this);
    }
    void getSwimSplashSound()
    {
        ((void(*)(Player*))0x02711DE8)(this);
    }
    void getHeavySplashSound()
    {
        ((void(*)(Player*))0x02711DF4)(this);
    }
    void getDimensionChangingDelay()
    {
        ((void(*)(Player*))0x02711E00)(this);
    }
    void playSound(SoundEvent const *arg1, float arg2, float arg3)
    {
        ((void(*)(Player*,SoundEvent const*,float,float))0x02711E08)(this, arg1, arg2, arg3);
    }
    void getSoundSource()
    {
        ((void(*)(Player*))0x027120FC)(this);
    }
    void handleEntityEvent(unsigned char arg1, int arg2)
    {
        ((void(*)(Player*,unsigned char,int))0x02712104)(this, arg1, arg2);
    }
    bool isImmobile()
    {
        return ((bool(*)(Player*))0x02712158)(this);
    }
    void onChangedBlock(BlockPos const &arg1)
    {
        ((void(*)(Player*,BlockPos const&))0x027121D0)(this, arg1);
    }
    void closeContainer()
    {
        ((void(*)(Player*))0x02712234)(this);
    }
    void prepareCustomTextures()
    {
        ((void(*)(Player*))0x02712240)(this);
    }
    void checkRidingStatistiscs(double arg1, double arg2, double arg3)
    {
        ((void(*)(Player*,double,double,double))0x027122FC)(this, arg1, arg2, arg3);
    }
    void rideTick()
    {
        ((void(*)(Player*))0x02712CFC)(this);
    }
    void SetNormalSize()
    {
        ((void(*)(Player*))0x027134C0)(this);
    }
    void resetPos()
    {
        ((void(*)(Player*))0x027134FC)(this);
    }
    void serverAiStep()
    {
        ((void(*)(Player*))0x0271357C)(this);
    }
    void playShoulderEntityAmbientSound(CompoundTag *arg1)
    {
        ((void(*)(Player*,CompoundTag*))0x02714238)(this, arg1);
    }
    void getShoulderEntityLeft()
    {
        ((void(*)(Player*))0x027146F8)(this);
    }
    void getShoulderEntityRight()
    {
        ((void(*)(Player*))0x02714778)(this);
    }
    void respawnEntityOnShoulder(CompoundTag *arg1)
    {
        ((void(*)(Player*,CompoundTag*))0x027147F8)(this, arg1);
    }
    void setShoulderEntityLeft(CompoundTag *arg1)
    {
        ((void(*)(Player*,CompoundTag*))0x02714C74)(this, arg1);
    }
    void setShoulderEntityRight(CompoundTag *arg1)
    {
        ((void(*)(Player*,CompoundTag*))0x02714D04)(this, arg1);
    }
    void removeEntitiesOnShoulder()
    {
        ((void(*)(Player*))0x02714D94)(this);
    }
    void calculateFlapping()
    {
        ((void(*)(Player*))0x02714EF0)(this);
    }
    void aiStep()
    {
        ((void(*)(Player*))0x0271501C)(this);
    }
    void touch(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<Entity>))0x02715BD8)(this, arg1);
    }
    void getScore()
    {
        ((void(*)(Player*))0x02715E98)(this);
    }
    void setScore(int arg1)
    {
        ((void(*)(Player*,int))0x02715FD4)(this, arg1);
    }
    void increaseScore(int arg1)
    {
        ((void(*)(Player*,int))0x02716064)(this, arg1);
    }
    void drop(mc_boost::shared_ptr<ItemInstance> arg1, bool arg2, bool arg3)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<ItemInstance>,bool,bool))0x02716114)(this, arg1, arg2, arg3);
    }
    void destroyVanishingCursedItems()
    {
        ((void(*)(Player*))0x02716D18)(this);
    }
    void die(DamageSource const *arg1)
    {
        ((void(*)(Player*,DamageSource const*))0x02716FBC)(this, arg1);
    }
    void getHurtSound(DamageSource const *arg1)
    {
        ((void(*)(Player*,DamageSource const*))0x02717648)(this, arg1);
    }
    void getDeathSound()
    {
        ((void(*)(Player*))0x0271770C)(this);
    }
    void drop(mc_boost::shared_ptr<ItemInstance> arg1, bool arg2)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<ItemInstance>,bool))0x02717718)(this, arg1, arg2);
    }
    void drop(bool arg1)
    {
        ((void(*)(Player*,bool))0x02717808)(this, arg1);
    }
    void reallyDrop(mc_boost::shared_ptr<ItemEntity> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<ItemEntity>))0x02717C90)(this, arg1);
    }
    void getDestroySpeed(BlockState const *arg1)
    {
        ((void(*)(Player*,BlockState const*))0x02717ED0)(this, arg1);
    }
    bool canDestroy(BlockState const *arg1)
    {
        return ((bool(*)(Player*,BlockState const*))0x0271871C)(this, arg1);
    }
    static void addWalkers(DataFixerUpper *arg1)
    {
        ((void(*)(DataFixerUpper*))0x027187A0)(arg1);
    }
    void readAdditionalSaveData(CompoundTag *arg1)
    {
        ((void(*)(Player*,CompoundTag*))0x02718960)(this, arg1);
    }
    void addAdditonalSaveData(CompoundTag *arg1)
    {
        ((void(*)(Player*,CompoundTag*))0x02719AF8)(this, arg1);
    }
    void GetCameraController()
    {
        ((void(*)(Player*))0x0271A968)(this);
    }
    void SetCameraController(CameraController *arg1, bool arg2)
    {
        ((void(*)(Player*,CameraController*,bool))0x0271A970)(this, arg1, arg2);
    }
    bool isAllowedToFly()
    {
        return ((bool(*)(Player*))0x0271AA10)(this);
    }
    void hurt(DamageSource const *arg1, float arg2)
    {
        ((void(*)(Player*,DamageSource const*,float))0x0271AA90)(this, arg1, arg2);
    }
    void blockUsingShield(mc_boost::shared_ptr<LivingEntity> const &arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<LivingEntity> const&))0x0271B3EC)(this, arg1);
    }
    bool canHarmPlayer(mc_boost::shared_ptr<Player> arg1)
    {
        return ((bool(*)(Player*,mc_boost::shared_ptr<Player>))0x0271B5B8)(this, arg1);
    }
    bool hasInvisiblePrivilege()
    {
        return ((bool(*)(Player*))0x0271B6A0)(this);
    }
    bool isAllowedToAttackPlayers()
    {
        return ((bool(*)(Player*))0x0271B720)(this);
    }
    bool canHarmPlayer(std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>> arg1)
    {
        return ((bool(*)(Player*,std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>))0x0271B7E0)(this, arg1);
    }
    void hurtArmor(float arg1)
    {
        ((void(*)(Player*,float))0x0271B7F0)(this, arg1);
    }
    void getArmorCoverPercentage()
    {
        ((void(*)(Player*))0x0271B884)(this);
    }
    void hurtCurrentlyUsedShield(float arg1)
    {
        ((void(*)(Player*,float))0x0271BA04)(this, arg1);
    }
    bool isAllowedToIgnoreExhaustion()
    {
        return ((bool(*)(Player*))0x0271BA08)(this);
    }
    void causeFoodExhaustion(float arg1)
    {
        ((void(*)(Player*,float))0x0271BA88)(this, arg1);
    }
    void actuallyHurt(DamageSource const *arg1, float arg2)
    {
        ((void(*)(Player*,DamageSource const*,float))0x0271BBA0)(this, arg1, arg2);
    }
    void openTextEdit(mc_boost::shared_ptr<SignBlockEntity> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<SignBlockEntity>))0x0271BDC8)(this, arg1);
    }
    void openMinecartCommandBlock(mc_boost::shared_ptr<BaseCommandBlock> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<BaseCommandBlock>))0x0271BDCC)(this, arg1);
    }
    void openCommandBlock(mc_boost::shared_ptr<CommandBlockEntity> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<CommandBlockEntity>))0x0271BDD0)(this, arg1);
    }
    void openTrading(mc_boost::shared_ptr<Merchant> arg1, const mstd::wstring &arg2, int arg3)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<Merchant>,const mstd::wstring&,int))0x0271BDD4)(this, arg1, arg2, arg3);
    }
    void openContainer(mc_boost::shared_ptr<Container> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<Container>))0x0271BDDC)(this, arg1);
    }
    void openHorseInventory(mc_boost::shared_ptr<AbstractHorse> arg1, mc_boost::shared_ptr<Container> arg2)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<AbstractHorse>,mc_boost::shared_ptr<Container>))0x0271BDE4)(this, arg1, arg2);
    }
    void startBlockInteraction(InteractionObject &arg1)
    {
        ((void(*)(Player*,InteractionObject&))0x0271BDEC)(this, arg1);
    }
    void openItemInstanceGui(mc_boost::shared_ptr<ItemInstance> arg1, InteractionHand::EInteractionHand arg2)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<ItemInstance>,InteractionHand::EInteractionHand))0x0271BDF4)(this, arg1, arg2);
    }
    void interactOn(mc_boost::shared_ptr<Entity> arg1, InteractionHand::EInteractionHand arg2)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<Entity>,InteractionHand::EInteractionHand))0x0271BDF8)(this, arg1, arg2);
    }
    void getRidingHeight()
    {
        ((void(*)(Player*))0x0271D138)(this);
    }
    void stopRiding()
    {
        ((void(*)(Player*))0x0271D144)(this);
    }
    void attack(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<Entity>))0x0271D184)(this, arg1);
    }
    void disableShield(bool arg1)
    {
        ((void(*)(Player*,bool))0x0271FE7C)(this, arg1);
    }
    void crit(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<Entity>))0x0271FE80)(this, arg1);
    }
    void magicCrit(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<Entity>))0x0271FE84)(this, arg1);
    }
    void respawn()
    {
        ((void(*)(Player*))0x0271FE88)(this);
    }
    void onSyncedDataUpdated(EntityDataAccessor_Base const *arg1)
    {
        ((void(*)(Player*,EntityDataAccessor_Base const*))0x0271FEB0)(this, arg1);
    }
    void remove()
    {
        ((void(*)(Player*))0x027201C0)(this);
    }
    bool isInWall()
    {
        return ((bool(*)(Player*))0x02720690)(this);
    }
    bool isLocalPlayer()
    {
        return ((bool(*)(Player*))0x027206E4)(this);
    }
    void getGameProfile()
    {
        ((void(*)(Player*))0x027206EC)(this);
    }
    void bedInRange(BlockPos const &arg1, Direction const *arg2)
    {
        ((void(*)(Player*,BlockPos const&,Direction const*))0x02720764)(this, arg1, arg2);
    }
    void setBedOffset(Direction const *arg1)
    {
        ((void(*)(Player*,Direction const*))0x02720AF8)(this, arg1);
    }
    void startSleepInBed(BlockPos const &arg1, bool arg2)
    {
        ((void(*)(Player*,BlockPos const&,bool))0x02720B5C)(this, arg1, arg2);
    }
    void stopSleepInBed(bool arg1, bool arg2, bool arg3)
    {
        ((void(*)(Player*,bool,bool,bool))0x027216A0)(this, arg1, arg2, arg3);
    }
    static void checkBedValidRespawnPosition(Level *arg1, BlockPos const &arg2, bool arg3)
    {
        ((void(*)(Level*,BlockPos const&,bool))0x02721980)(arg1, arg2, arg3);
    }
    void getSleepRotation()
    {
        ((void(*)(Player*))0x02721BD0)(this);
    }
    bool isSleeping()
    {
        return ((bool(*)(Player*))0x02721D10)(this);
    }
    bool isSleepingLongEnough()
    {
        return ((bool(*)(Player*))0x02721D18)(this);
    }
    void getSleepTimer()
    {
        ((void(*)(Player*))0x02721D40)(this);
    }
    void getDeathFadeTimer()
    {
        ((void(*)(Player*))0x02721D48)(this);
    }
    void displayClientMessage(int arg1, bool arg2)
    {
        ((void(*)(Player*,int,bool))0x02721D50)(this, arg1, arg2);
    }
    void getRespawnPosition()
    {
        ((void(*)(Player*))0x02721D54)(this);
    }
    bool isRespawnForced()
    {
        return ((bool(*)(Player*))0x02721D5C)(this);
    }
    void setRespawnPosition(BlockPos *arg1, bool arg2)
    {
        ((void(*)(Player*,BlockPos*,bool))0x02721D64)(this, arg1, arg2);
    }
    bool hasAchievement(Achievement *arg1)
    {
        return ((bool(*)(Player*,Achievement*))0x02721DE0)(this, arg1);
    }
    void awardStat(Stat *arg1, arrayWithLength<unsigned char> arg2)
    {
        ((void(*)(Player*,Stat*,arrayWithLength<unsigned char>))0x02721DE8)(this, arg1, arg2);
    }
    void resetStat(Stat *arg1)
    {
        ((void(*)(Player*,Stat*))0x02721E04)(this, arg1);
    }
    void jumpFromGround()
    {
        ((void(*)(Player*))0x02721E08)(this);
    }
    void fjCheckSuperSonic(double arg1, double arg2, double arg3, double arg4, double arg5, double arg6)
    {
        ((void(*)(Player*,double,double,double,double,double,double))0x02721ED4)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void travel(float arg1, float arg2, float arg3)
    {
        ((void(*)(Player*,float,float,float))0x02722458)(this, arg1, arg2, arg3);
    }
    void getSpeed()
    {
        ((void(*)(Player*))0x027229DC)(this);
    }
    void ResetTimerAchievement(Player::TimerAchievements arg1)
    {
        ((void(*)(Player*,Player::TimerAchievements))0x02722A24)(this, arg1);
    }
    void checkMovementStatistiscs(double arg1, double arg2, double arg3)
    {
        ((void(*)(Player*,double,double,double))0x02722A48)(this, arg1, arg2, arg3);
    }
    void causeFallDamage(float arg1, float arg2)
    {
        ((void(*)(Player*,float,float))0x02723540)(this, arg1, arg2);
    }
    void doWaterSplashEffect()
    {
        ((void(*)(Player*))0x0272381C)(this);
    }
    void getFallDamageSound(int arg1)
    {
        ((void(*)(Player*,int))0x02723870)(this, arg1);
    }
    void killed(mc_boost::shared_ptr<LivingEntity> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<LivingEntity>))0x02723924)(this, arg1);
    }
    void makeStuckInWeb()
    {
        ((void(*)(Player*))0x02724BEC)(this);
    }
    void getItemInHandIcon(mc_boost::shared_ptr<ItemInstance> arg1, int arg2)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<ItemInstance>,int))0x02724C08)(this, arg1, arg2);
    }
    void getXpNeededForNextLevel()
    {
        ((void(*)(Player*))0x027250A4)(this);
    }
    void increaseXp(int arg1)
    {
        ((void(*)(Player*,int))0x027250DC)(this, arg1);
    }
    void getEnchantmentSeed()
    {
        ((void(*)(Player*))0x02725298)(this);
    }
    void onEnchantmentPerformed(int arg1)
    {
        ((void(*)(Player*,int))0x027252A0)(this, arg1);
    }
    void giveExperienceLevels(int arg1)
    {
        ((void(*)(Player*,int))0x02725330)(this, arg1);
    }
    void getFoodData()
    {
        ((void(*)(Player*))0x02725594)(this);
    }
    bool canEat(bool arg1)
    {
        return ((bool(*)(Player*,bool))0x0272559C)(this, arg1);
    }
    bool isHurt()
    {
        return ((bool(*)(Player*))0x02725624)(this);
    }
    bool mayBuild()
    {
        return ((bool(*)(Player*))0x027256D0)(this);
    }
    bool mayUseItemAt(BlockPos const &arg1, Direction const *arg2, mc_boost::shared_ptr<ItemInstance> arg3)
    {
        return ((bool(*)(Player*,BlockPos const&,Direction const*,mc_boost::shared_ptr<ItemInstance>))0x027256D8)(this, arg1, arg2, arg3);
    }
    void getExperienceReward(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<Player>))0x0272596C)(this, arg1);
    }
    bool isAlwaysExperienceDropper()
    {
        return ((bool(*)(Player*))0x027259E8)(this);
    }
    bool shouldShowName()
    {
        return ((bool(*)(Player*))0x027259F0)(this);
    }
    void makeStepSound()
    {
        ((void(*)(Player*))0x027259F8)(this);
    }
    void onUpdateAbilities()
    {
        ((void(*)(Player*))0x02725A08)(this);
    }
    void setGameMode(GameType const *arg1)
    {
        ((void(*)(Player*,GameType const*))0x02725A0C)(this, arg1);
    }
    void getName()
    {
        ((void(*)(Player*))0x02725A10)(this);
    } // NOTE: Arguments may be incorrect
    void getNetworkName()
    {
        ((void(*)(Player*))0x02725A88)(this);
    }
    void getEnderChestInventory(mc_boost::shared_ptr<mc::PlayerEnderChestContainer> &result)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<mc::PlayerEnderChestContainer>&))0x02725B00)(this, result);
    }
    not_null_ptr<ItemInstance> getItemSlot(EquipmentSlot const *slot)
    {
        not_null_ptr<ItemInstance> result;
        ((void(*)(Player*,not_null_ptr<ItemInstance>&,EquipmentSlot const*))0x02725B9C)(this, result, slot);
        return result;
    }
    void setItemSlot(EquipmentSlot const *slot, not_null_ptr<ItemInstance> itemInstance)
    {
        ((void(*)(Player*,EquipmentSlot const*,not_null_ptr<ItemInstance>))0x02725F70)(this, slot, itemInstance);
    }
    void addItem(not_null_ptr<ItemInstance> const &arg1)
    {
        ((void(*)(Player*,not_null_ptr<ItemInstance> const&))0x027265C4)(this, arg1);
    }
    void getHandSlots()
    {
        ((void(*)(Player*))0x027267D0)(this);
    }
    void getArmorSlots()
    {
        ((void(*)(Player*))0x02726B9C)(this);
    }
    void setEntityOnShoulder(CompoundTag *arg1)
    {
        ((void(*)(Player*,CompoundTag*))0x02726CC0)(this, arg1);
    }
    bool isInvisibleTo(mc_boost::shared_ptr<Player> arg1)
    {
        return ((bool(*)(Player*,mc_boost::shared_ptr<Player>))0x02726E14)(this, arg1);
    }
    bool isPushedByWater()
    {
        return ((bool(*)(Player*))0x02726FB0)(this);
    }
    void GetScoreboard()
    {
        ((void(*)(Player*))0x02726FC0)(this);
    }
    void getTeam()
    {
        ((void(*)(Player*))0x02726FD4)(this);
    }
    void SpectateAsOtherEntity()
    {
        ((void(*)(Player*))0x02727198)(this);
    }
    void SpectateAsFloatingHead()
    {
        ((void(*)(Player*))0x02727258)(this);
    }
    void getEyeHeight()
    {
        ((void(*)(Player*))0x027272C8)(this);
    }
    void setAbsorptionAmount(float arg1)
    {
        ((void(*)(Player*,float))0x027275DC)(this, arg1);
    }
    void getAbsorptionAmount()
    {
        ((void(*)(Player*))0x02727718)(this);
    }
    bool canUnlock(LockCode *arg1)
    {
        return ((bool(*)(Player*,LockCode*))0x02727848)(this, arg1);
    }
    bool isModelPartShown(PlayerModelPart const *arg1)
    {
        return ((bool(*)(Player*,PlayerModelPart const*))0x02727B90)(this, arg1);
    }
    void setSlot(int arg1, mc_boost::shared_ptr<ItemInstance> const &arg2)
    {
        ((void(*)(Player*,int,mc_boost::shared_ptr<ItemInstance> const&))0x02727B98)(this, arg1, arg2);
    }
    bool isReducedDebugInfo()
    {
        return ((bool(*)(Player*))0x02728584)(this);
    }
    const HumanoidArm *getMainArm()
    {
        return ((const HumanoidArm*(*)(Player*))0x0272858C)(this);
    }
    void setMainArm(HumanoidArm const *arg1)
    {
        ((void(*)(Player*,HumanoidArm const*))0x027286F4)(this, arg1);
    }
    void getCurrentItemAttackStrengthDelay()
    {
        ((void(*)(Player*))0x02728794)(this);
    }
    void getAttackStrengthScale(float arg1)
    {
        ((void(*)(Player*,float))0x027287F4)(this, arg1);
    }
    void getCooldowns()
    {
        ((void(*)(Player*))0x02728800)(this);
    }
    void push(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<Entity>))0x02728808)(this, arg1);
    }
    void pushEntities()
    {
        ((void(*)(Player*))0x0272891C)(this);
    }
    void getLuck()
    {
        ((void(*)(Player*))0x02728970)(this);
    }
    bool canUseCommandBlocks()
    {
        return ((bool(*)(Player*))0x027289B8)(this);
    }
    static void GetModelTypeFromAnimBitmask(unsigned int arg1)
    {
        ((void(*)(unsigned int))0x027289C0)(arg1);
    }
    static void GetModelTypeFromTextureId(int arg1)
    {
        ((void(*)(int))0x027289E4)(arg1);
    }
    void getModelName()
    {
        ((void(*)(Player*))0x02728A2C)(this);
    }
    static bool hash_fnct(mc_boost::shared_ptr<Player> arg1)
    {
        return ((bool(*)(mc_boost::shared_ptr<Player>))0x02728B28)(arg1);
    }
    static void eq_test(mc_boost::shared_ptr<Player> arg1, mc_boost::shared_ptr<Player> arg2)
    {
        ((void(*)(mc_boost::shared_ptr<Player>,mc_boost::shared_ptr<Player>))0x02728C38)(arg1, arg2);
    }
    void getTexture()
    {
        ((void(*)(Player*))0x02728D34)(this);
    }
    void setPlayerDefaultSkin(MC_UNDEFINED_TYPE(EDefaultSkins) arg1)
    {
        ((void(*)(Player*,MC_UNDEFINED_TYPE(EDefaultSkins)))0x02728D60)(this, arg1);
    }
    static void getSkinAdjustmentsById(unsigned int arg1)
    {
        ((void(*)(unsigned int))0x02728D68)(arg1);
    }
    void SetAdditionalModelParts(mstd::vector<ModelPart*> *arg1)
    {
        ((void(*)(Player*,mstd::vector<ModelPart*>*))0x02728EC8)(this, arg1);
    }
    void setCustomSkin(unsigned int arg1)
    {
        ((void(*)(Player*,unsigned int))0x02728ED0)(this, arg1);
    }
    static void getCapePathFromId(unsigned int arg1)
    {
        ((void(*)(unsigned int))0x0272904C)(arg1);
    }
    void setCustomCape(unsigned int arg1)
    {
        ((void(*)(Player*,unsigned int))0x0272917C)(this, arg1);
    }
    static void getCapeIdFromPath(const mstd::wstring &arg1)
    {
        ((void(*)(const mstd::wstring&))0x02729E68)(arg1);
    }
    void setXuid(PlayerUID arg1)
    {
        ((void(*)(Player*,PlayerUID))0x0272A178)(this, arg1);
    }
    static void setPlayerGamePrivilege(unsigned int &arg1, Player::EPlayerGamePrivileges arg2, unsigned int arg3)
    {
        ((void(*)(unsigned int&,Player::EPlayerGamePrivileges,unsigned int))0x0272A238)(arg1, arg2, arg3);
    }
    void setPlayerGamePrivilege(Player::EPlayerGamePrivileges arg1, unsigned int arg2)
    {
        ((void(*)(Player*,Player::EPlayerGamePrivileges,unsigned int))0x0272A570)(this, arg1, arg2);
    }
    bool isAllowedToUse(Block *arg1)
    {
        return ((bool(*)(Player*,Block*))0x0272A584)(this, arg1);
    }
    bool isAllowedToUse(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        return ((bool(*)(Player*,mc_boost::shared_ptr<ItemInstance>))0x0272AA2C)(this, arg1);
    }
    bool isAllowedToInteract(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Player*,mc_boost::shared_ptr<Entity>))0x0272AC94)(this, arg1);
    }
    bool isAllowedToMine()
    {
        return ((bool(*)(Player*))0x0272B284)(this);
    }
    bool isAllowedToAttackAnimals()
    {
        return ((bool(*)(Player*))0x0272B304)(this);
    }
    bool isAllowedToHurtEntity(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Player*,mc_boost::shared_ptr<Entity>))0x0272B384)(this, arg1);
    }
    bool isModerator()
    {
        return ((bool(*)(Player*))0x0272B714)(this);
    }
    bool IsCreativeFlying()
    {
        return ((bool(*)(Player*))0x0272B74C)(this);
    }
    static void enableAllPlayerPrivileges(unsigned int &arg1, bool arg2)
    {
        ((void(*)(unsigned int&,bool))0x0272B754)(arg1, arg2);
    }
    void enableAllPlayerPrivileges(bool arg1)
    {
        ((void(*)(Player*,bool))0x0272B838)(this, arg1);
    }
    bool canCreateParticles()
    {
        return ((bool(*)(Player*))0x0272B84C)(this);
    }
    void GetAdditionalModelParts()
    {
        ((void(*)(Player*))0x0272B880)(this);
    }
    void UpdateSize()
    {
        ((void(*)(Player*))0x0272BBD0)(this);
    }
    void SetSmallSize()
    {
        ((void(*)(Player*))0x0272BBE0)(this);
    }
    void SetNoCollisionSize()
    {
        ((void(*)(Player*))0x0272BBEC)(this);
    }
    void setName(const mstd::wstring &arg1)
    {
        ((void(*)(Player*,const mstd::wstring&))0x0272BBF8)(this, arg1);
    }
    void SetCamera(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<Entity>))0x0272BC14)(this, arg1);
    }
    void GetCamera()
    {
        ((void(*)(Player*))0x0272C188)(this);
    }
    void Follow(bool arg1)
    {
        ((void(*)(Player*,bool))0x0272C3A8)(this, arg1);
    }
    void SpectateAsSkull()
    {
        ((void(*)(Player*))0x0272C3BC)(this);
    }
    void SpectateAsInvisible()
    {
        ((void(*)(Player*))0x0272C44C)(this);
    }
    void GetSpectateEntity()
    {
        ((void(*)(Player*))0x0272C4BC)(this);
    }
    void getAttachPos(Entity::EEntityLocation arg1, float arg2)
    {
        ((void(*)(Player*,Entity::EEntityLocation,float))0x0272C4F8)(this, arg1, arg2);
    }
    bool IsSpectatingOtherPlayer()
    {
        return ((bool(*)(Player*))0x0272C57C)(this);
    }
    void AutoEquip(mc_boost::shared_ptr<ItemInstance> &arg1, mc_boost::shared_ptr<ItemInstance> &arg2, bool &arg3)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<ItemInstance>&,mc_boost::shared_ptr<ItemInstance>&,bool&))0x0272C5DC)(this, arg1, arg2, arg3);
    }
    void CheckPowerup(MC_UNDEFINED_TYPE(PowerupItems::eGlide_Timed_Powerup_ID) arg1)
    {
        ((void(*)(Player*,MC_UNDEFINED_TYPE(PowerupItems::eGlide_Timed_Powerup_ID)))0x0272CDFC)(this, arg1);
    }
    bool CanRecordStats(Stat *arg1, arrayWithLength<unsigned char> arg2)
    {
        return ((bool(*)(Player*,Stat*,arrayWithLength<unsigned char>))0x0272CE28)(this, arg1, arg2);
    }
    void getUnderwaterLightLevel()
    {
        ((void(*)(Player*))0x0272CEE0)(this);
    }
    void setUnderwaterLightLevel(float arg1)
    {
        ((void(*)(Player*,float))0x0272CEE8)(this, arg1);
    }
    void getUnderwaterVisionScale()
    {
        ((void(*)(Player*))0x0272CEF0)(this);
    }
    void setUnderwaterVisionScale(float arg1)
    {
        ((void(*)(Player*,float))0x0272CEF8)(this, arg1);
    }
    void startSpinAttack()
    {
        ((void(*)(Player*))0x0272CF00)(this);
    }
    void stopSpinAttack()
    {
        ((void(*)(Player*))0x0272CF50)(this);
    }
    void AdvanceTimerAchievement(Player::TimerAchievements arg1, int arg2)
    {
        ((void(*)(Player*,Player::TimerAchievements,int))0x0272CFA0)(this, arg1, arg2);
    }
    void SetLastAteKelp(bool arg1)
    {
        ((void(*)(Player*,bool))0x0272CFC0)(this, arg1);
    }
    void sendMessage(ClientboundChatPacket::EChatPacketMessage arg1, int *arg2, unsigned int arg3, std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>> *arg4, unsigned int arg5)
    {
        ((void(*)(Player*,ClientboundChatPacket::EChatPacketMessage,int*,unsigned int,std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>*,unsigned int))0x027B04C0)(this, arg1, arg2, arg3, arg4, arg5);
    }
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x027CD2F4)();
    }
    void GetThirdPersonView(bool arg1)
    {
        ((void(*)(Player*,bool))0x027CD300)(this, arg1);
    }
    void SetThirdPersonView(int arg1)
    {
        ((void(*)(Player*,int))0x027CD308)(this, arg1);
    }
    bool CanChangeThirdPersonView()
    {
        return ((bool(*)(Player*))0x027CD30C)(this);
    }
    void onCrafted(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<ItemInstance>))0x027CD314)(this, arg1);
    }
    void setInvisible(bool arg1)
    {
        ((void(*)(Player*,bool))0x027CD318)(this, arg1);
    }
    void handleCollectItem(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<ItemInstance>))0x027CD328)(this, arg1);
    }
    void SpectatePlayerNext()
    {
        ((void(*)(Player*))0x027CD32C)(this);
    }
    void SpectatePlayerPrev()
    {
        ((void(*)(Player*))0x027CD340)(this);
    }
    void StopSpectatingPlayer()
    {
        ((void(*)(Player*))0x027CD354)(this);
    }
    bool ShouldRenderShadow()
    {
        return ((bool(*)(Player*))0x027CD43C)(this);
    }
    void PositionLocked()
    {
        ((void(*)(Player*))0x027CD4B0)(this);
    }
    void SetPositionLocked(bool arg1)
    {
        ((void(*)(Player*,bool))0x027CD4B8)(this, arg1);
    }
    void TakeGlideCollisionDamage()
    {
        ((void(*)(Player*))0x027CD4C0)(this);
    }
    void SetGlideCollisionDamage(bool arg1)
    {
        ((void(*)(Player*,bool))0x027CD4C8)(this, arg1);
    }
    void GetLiftForceModifier()
    {
        ((void(*)(Player*))0x027CD4D0)(this);
    }
    void SetLiftForceModifier(double arg1)
    {
        ((void(*)(Player*,double))0x027CD4D8)(this, arg1);
    }
    GameMode *GetGameMode()
    {
        return ((GameMode*(*)(Player*))0x027CD4E0)(this);
    }
    bool isPickable()
    {
        return ((bool(*)(Player*))0x027CD4E8)(this);
    }
    void OnEquipArmor(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<ItemInstance>))0x027CD51C)(this, arg1);
    }
    void OnTakeFromAnvil(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(Player*,mc_boost::shared_ptr<ItemInstance>))0x027CD520)(this, arg1);
    }

    void invoke_updateFrameTick() { getVTable()->updateFrameTick__Fv(this); }
    void invoke_closeContainer() { getVTable()->closeContainer__Fv(this); }
    void invoke_touch() { getVTable()->touch__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_getScore() { getVTable()->getScore__Fv(this); }
    void invoke_setScore() { getVTable()->setScore__Fi(this); }
    void invoke_increaseScore() { getVTable()->increaseScore__Fi(this); }
    void invoke_drop() { getVTable()->drop__Fb(this); }
    void invoke_reallyDrop() { getVTable()->reallyDrop__FQ2_5boost31shared_ptr__tm__13_10ItemEntity(this); }
    void invoke_GetThirdPersonView() { getVTable()->GetThirdPersonView__Fb(this); }
    void invoke_SetThirdPersonView() { getVTable()->SetThirdPersonView__Fi(this); }
    void invoke_CanChangeThirdPersonView() { getVTable()->CanChangeThirdPersonView__Fv(this); }
    void invoke_GetCameraController() { getVTable()->GetCameraController__Fv(this); }
    void invoke_SetCameraController() { getVTable()->SetCameraController__FP16CameraControllerb(this); }
    // void invoke_canHarmPlayer() { getVTable()->canHarmPlayer__FQ2_5boost25shared_ptr__tm__8_6Player(this); }
    // void invoke_canHarmPlayer() { getVTable()->canHarmPlayer__FQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w(this); }
    void invoke_getArmorCoverPercentage() { getVTable()->getArmorCoverPercentage__Fv(this); }
    void invoke_openTextEdit(mc_boost::shared_ptr<mc::SignBlockEntity> arg1) { getVTable()->openTextEdit__FQ2_5boost36shared_ptr__tm__18_15SignBlockEntity(this, arg1); }
    void invoke_openMinecartCommandBlock() { getVTable()->openMinecartCommandBlock__FQ2_5boost37shared_ptr__tm__19_16BaseCommandBlock(this); }
    void invoke_openCommandBlock() { getVTable()->openCommandBlock__FQ2_5boost39shared_ptr__tm__21_18CommandBlockEntity(this); }
    void invoke_openTrading() { getVTable()->openTrading__FQ2_5boost28shared_ptr__tm__10_8MerchantRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wi(this); }
    void invoke_openContainer() { getVTable()->openContainer__FQ2_5boost29shared_ptr__tm__11_9Container(this); }
    void invoke_openHorseInventory() { getVTable()->openHorseInventory__FQ2_5boost34shared_ptr__tm__16_13AbstractHorseQ2_5boost29shared_ptr__tm__11_9Container(this); }
    void invoke_startBlockInteraction() { getVTable()->startBlockInteraction__FR17InteractionObject(this); }
    void invoke_openItemInstanceGui() { getVTable()->openItemInstanceGui__F35not_null_ptr__tm__15_12ItemInstanceQ2_15InteractionHand16EInteractionHand(this); }
    void invoke_interactOn() { getVTable()->interactOn__FQ2_5boost25shared_ptr__tm__8_6EntityQ2_15InteractionHand16EInteractionHand(this); }
    void invoke_attack() { getVTable()->attack__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_disableShield() { getVTable()->disableShield__Fb(this); }
    void invoke_crit() { getVTable()->crit__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_magicCrit() { getVTable()->magicCrit__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_respawn() { getVTable()->respawn__Fv(this); }
    void invoke_isLocalPlayer() { getVTable()->isLocalPlayer__Fv(this); }
    void invoke_getGameProfile() { getVTable()->getGameProfile__Fv(this); }
    void invoke_startSleepInBed() { getVTable()->startSleepInBed__FRC8BlockPosb(this); }
    void invoke_stopSleepInBed() { getVTable()->stopSleepInBed__FbN21(this); }
    void invoke_displayClientMessage() { getVTable()->displayClientMessage__Fib(this); }
    void invoke_getRespawnPosition() { getVTable()->getRespawnPosition__Fv(this); }
    void invoke_isRespawnForced() { getVTable()->isRespawnForced__Fv(this); }
    void invoke_setRespawnPosition() { getVTable()->setRespawnPosition__FP8BlockPosb(this); }
    void invoke_hasAchievement() { getVTable()->hasAchievement__FP11Achievement(this); }
    void invoke_awardStat(mc::Stat *arg1, mc::arrayWithLength<unsigned char> arg2) { getVTable()->awardStat__FP4Stat25arrayWithLength__tm__3_Uc(this, arg1, arg2); }
    void invoke_resetStat() { getVTable()->resetStat__FP4Stat(this); }
    void invoke_checkMovementStatistiscs() { getVTable()->checkMovementStatistiscs__FdN21(this); }
    void invoke_increaseXp() { getVTable()->increaseXp__Fi(this); }
    void invoke_getEnchantmentSeed() { getVTable()->getEnchantmentSeed__Fv(this); }
    void invoke_onEnchantmentPerformed() { getVTable()->onEnchantmentPerformed__Fi(this); }
    void invoke_giveExperienceLevels() { getVTable()->giveExperienceLevels__Fi(this); }
    void invoke_mayBuild() { getVTable()->mayBuild__Fv(this); }
    void invoke_mayUseItemAt() { getVTable()->mayUseItemAt__FRC8BlockPosPC9Direction35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_onUpdateAbilities() { getVTable()->onUpdateAbilities__Fv(this); }
    void invoke_setGameMode() { getVTable()->setGameMode__FPC8GameType(this); }
    void invoke___pure_virtual_called() { getVTable()->__pure_virtual_called(this); }
    void invoke_GetScoreboard() { getVTable()->GetScoreboard__Fv(this); }
    void invoke_onCrafted() { getVTable()->onCrafted__F35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_getTexture() { getVTable()->getTexture__Fv(this); }
    void invoke_setCustomSkin() { getVTable()->setCustomSkin__FUi(this); }
    void invoke_setCustomCape() { getVTable()->setCustomCape__FUi(this); }
    void invoke_handleCollectItem() { getVTable()->handleCollectItem__F35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_SetCamera() { getVTable()->SetCamera__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_SpectatePlayerNext() { getVTable()->SpectatePlayerNext__Fv(this); }
    void invoke_SpectatePlayerPrev() { getVTable()->SpectatePlayerPrev__Fv(this); }
    void invoke_StopSpectatingPlayer() { getVTable()->StopSpectatingPlayer__Fv(this); }
    void invoke_IsSpectatingOtherPlayer() { getVTable()->IsSpectatingOtherPlayer__Fv(this); }
    void invoke___pure_virtual_called_1() { getVTable()->__pure_virtual_called_1(this); }
    mc::GameMode *invoke_GetGameMode() { return getVTable()->GetGameMode__Fv(this); }
    void invoke_AutoEquip() { getVTable()->AutoEquip__FR35not_null_ptr__tm__15_12ItemInstanceT1Rb(this); }
    void invoke_OnEquipArmor() { getVTable()->OnEquipArmor__F35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_OnTakeFromAnvil() { getVTable()->OnTakeFromAnvil__F35not_null_ptr__tm__15_12ItemInstance(this); }
};
MC_CHECK_SIZE(Player, 0x868);

} // namespace mc
