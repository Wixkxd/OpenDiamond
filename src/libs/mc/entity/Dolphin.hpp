#pragma once


namespace mstd
{

template <typename charT>
class basic_string;

using wstring = basic_string<wchar_t>;

} // namespace mstd

namespace mc_boost
{

template<typename T>
class shared_ptr;

} // namespace mc_boost

namespace mc
{

class Item;
class ItemInstance;
class Level;
class Player;
class AgableMob;
class DifficultyInstance;
class MobGroupData;
class DifficultyInstance;
class DamageSource;
class EntityTooltipDataHolder;
class DataFixerUpper;
class CompoundTag;

class Dolphin
{
public:
    Dolphin(Level *arg1)
    {
        ((void(*)(Dolphin*,Level*))0x022D27C4)(this, arg1);
    }
    void finalizeMobSpawn(DifficultyInstance const &arg1, MobGroupData *arg2, const mstd::wstring &arg3)
    {
        ((void(*)(Dolphin*,DifficultyInstance const&,MobGroupData*,const mstd::wstring&))0x022D294C)(this, arg1, arg2, arg3);
    }
    void getMaxAirSupply()
    {
        ((void(*)(Dolphin*))0x022D2A5C)(this);
    }
    void getEyeHeight()
    {
        ((void(*)(Dolphin*))0x022D2A64)(this);
    }
    void getAmbientSoundInterval()
    {
        ((void(*)(Dolphin*))0x022D2A70)(this);
    }
    void getMaxHeadXRot()
    {
        ((void(*)(Dolphin*))0x022D2A78)(this);
    }
    void getMaxHeadYRot()
    {
        ((void(*)(Dolphin*))0x022D2A80)(this);
    }
    void aiStep()
    {
        ((void(*)(Dolphin*))0x022D2A88)(this);
    }
    void tick()
    {
        ((void(*)(Dolphin*))0x022D2CD0)(this);
    }
    bool isPushedByWater()
    {
        return ((bool(*)(Dolphin*))0x022D2E1C)(this);
    }
    bool isInSpawnableOcean()
    {
        return ((bool(*)(Dolphin*))0x022D2E24)(this);
    }
    void checkSpawnRules()
    {
        ((void(*)(Dolphin*))0x022D2F24)(this);
    }
    bool canBeLeashed(mc_boost::shared_ptr<Player> const &arg1)
    {
        return ((bool(*)(Dolphin*,mc_boost::shared_ptr<Player> const&))0x022D2FFC)(this, arg1);
    }
    void getDefaultLootTable()
    {
        ((void(*)(Dolphin*))0x022D3004)(this);
    }
    void doHurtTarget(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Dolphin*,mc_boost::shared_ptr<Entity>))0x022D3010)(this, arg1);
    }
    void positionRider(mc_boost::shared_ptr<Entity> const &arg1)
    {
        ((void(*)(Dolphin*,mc_boost::shared_ptr<Entity> const&))0x022D36F4)(this, arg1);
    }
    void drop(mc_boost::shared_ptr<ItemInstance> const &arg1)
    {
        ((void(*)(Dolphin*,mc_boost::shared_ptr<ItemInstance> const&))0x022D39F8)(this, arg1);
    }
    void getBreedOffspring(mc_boost::shared_ptr<AgableMob> arg1)
    {
        ((void(*)(Dolphin*,mc_boost::shared_ptr<AgableMob>))0x022D43B0)(this, arg1);
    }
    bool isItemABribingFish(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        return ((bool(*)(Dolphin*,mc_boost::shared_ptr<ItemInstance>))0x022D47A0)(this, arg1);
    }
    void GetInteractTooltip(EntityTooltipDataHolder const &arg1)
    {
        ((void(*)(Dolphin*,EntityTooltipDataHolder const&))0x022D496C)(this, arg1);
    }
    void addAdditonalSaveData(CompoundTag *arg1)
    {
        ((void(*)(Dolphin*,CompoundTag*))0x022D4B14)(this, arg1);
    }
    void readAdditionalSaveData(CompoundTag *arg1)
    {
        ((void(*)(Dolphin*,CompoundTag*))0x022D4BE8)(this, arg1);
    }
    void registerGoals()
    {
        ((void(*)(Dolphin*))0x022D4CE0)(this);
    }
    void registerAttributes()
    {
        ((void(*)(Dolphin*))0x022D5158)(this);
    }
    void createNavigation(Level *arg1)
    {
        ((void(*)(Dolphin*,Level*))0x022D52F0)(this, arg1);
    }
    void mobInteract(mc_boost::shared_ptr<Player> const &arg1, InteractionHand::EInteractionHand arg2)
    {
        ((void(*)(Dolphin*,mc_boost::shared_ptr<Player> const&,InteractionHand::EInteractionHand))0x022D530C)(this, arg1, arg2);
    }
    bool canHoldItem(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        return ((bool(*)(Dolphin*,mc_boost::shared_ptr<ItemInstance>))0x022D5C1C)(this, arg1);
    }
    bool canRide(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Dolphin*,mc_boost::shared_ptr<Entity>))0x022D5DD0)(this, arg1);
    }
    void getHurtSound(DamageSource const *arg1)
    {
        ((void(*)(Dolphin*,DamageSource const*))0x022D5DD8)(this, arg1);
    }
    void getDeathSound()
    {
        ((void(*)(Dolphin*))0x022D5DE4)(this);
    }
    void getAmbientSound()
    {
        ((void(*)(Dolphin*))0x022D5DF0)(this);
    }
    void getSwimSound()
    {
        ((void(*)(Dolphin*))0x022D5E44)(this);
    }
    void getSwimSplashSound()
    {
        ((void(*)(Dolphin*))0x022D5E50)(this);
    }
    void generatesBubbles()
    {
        ((void(*)(Dolphin*))0x022D5E5C)(this);
    }
    ~Dolphin()
    {
        ((void(*)(Dolphin*))0x02303854)(this);
    }
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x02305870)();
    }
    static void create(Level *arg1)
    {
        ((void(*)(Level*))0x023E6400)(arg1);
    }
};

} // namespace mc
