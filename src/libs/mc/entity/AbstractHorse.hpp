#include "Entity.hpp"
namespace mc {
    class DamageSource;
    class DifficultyInstance;
    class MobGroupData;
    class AgableMob;
    class Animal;
}
namespace mc {
class AbstractHorse : public Entity {
public:
    unsigned int getFlag(int arg1) {
        return ((unsigned int(*)(AbstractHorse*,int))0x02002210)(this, arg1);
    }
    bool isSaddled() {
        return ((bool(*)(AbstractHorse*))0x020022A8)(this);
    }
    unsigned int containerChanged(Container *arg1) {
        return ((unsigned int(*)(AbstractHorse*,Container*))0x020022BC)(this, arg1);
    }
    unsigned int setFlag(int arg1, bool arg2) {
        return ((unsigned int(*)(AbstractHorse*,int,bool))0x02002440)(this, arg1, arg2);
    }
    unsigned int setEating(bool arg1) {
        return ((unsigned int(*)(AbstractHorse*,bool))0x0200256C)(this, arg1);
    }
    unsigned int setStanding(bool arg1) {
        return ((unsigned int(*)(AbstractHorse*,bool))0x02002584)(this, arg1);
    }
    unsigned int stand() {
        return ((unsigned int(*)(AbstractHorse*))0x020025F0)(this);
    }
    unsigned int onPlayerJump(int arg1) {
        return ((unsigned int(*)(AbstractHorse*,int))0x02002618)(this, arg1);
    }
    bool canJump() {
        return ((bool(*)(AbstractHorse*))0x02002778)(this);
    }
    unsigned int getJumpRidingScale() {
        return ((unsigned int(*)(AbstractHorse*))0x0200281C)(this);
    }
    unsigned int setJumpRidingScale(float arg1) {
        return ((unsigned int(*)(AbstractHorse*,float))0x02002838)(this, arg1);
    }
    unsigned int handleStartJump(int arg1) {
        return ((unsigned int(*)(AbstractHorse*,int))0x02002854)(this, arg1);
    }
    unsigned int handleStopJump() {
        return ((unsigned int(*)(AbstractHorse*))0x02002C1C)(this);
    }
    unsigned int getOwnerUUID() {
        return ((unsigned int(*)(AbstractHorse*))0x02002C48)(this);
    }
    unsigned int getOwner() {
        return ((unsigned int(*)(AbstractHorse*))0x02002D8C)(this);
    }
    unsigned int getTailCounter() {
        return ((unsigned int(*)(AbstractHorse*))0x0201A014)(this);
    }
    static unsigned int staticCtor() {
        return ((unsigned int(*)())0x0201A01C)();
    }
    static AbstractHorse *__ct(AbstractHorse *ptr, Level *arg2) {
        return ((AbstractHorse*(*)(AbstractHorse*,Level*))0x0201A1C8)(ptr, arg2);
    }
    unsigned int fjDerivedCtorCalls() {
        return ((unsigned int(*)(AbstractHorse*))0x0201A33C)(this);
    }
    unsigned int registerGoals() {
        return ((unsigned int(*)(AbstractHorse*))0x0201A388)(this);
    }
    unsigned int defineSynchedData() {
        return ((unsigned int(*)(AbstractHorse*))0x0201A5D4)(this);
    }
    bool isTamed() {
        return ((bool(*)(AbstractHorse*))0x0201A78C)(this);
    }
    //unsigned int setOwnerUUID(mstd::wstring arg1) {
    //    return ((unsigned int(*)(AbstractHorse*,mstd::wstring))0x0201A7A0)(this, arg1);
    //}
    unsigned int getFoalScale() {
        return ((unsigned int(*)(AbstractHorse*))0x0201A890)(this);
    }
    unsigned int updateSize(bool arg1) {
        return ((unsigned int(*)(AbstractHorse*,bool))0x0201A89C)(this, arg1);
    }
    bool isJumping() {
        return ((bool(*)(AbstractHorse*))0x0201A914)(this);
    }
    unsigned int setTamed(bool arg1) {
        return ((unsigned int(*)(AbstractHorse*,bool))0x0201A91C)(this, arg1);
    }
    unsigned int setIsJumping(bool arg1) {
        return ((unsigned int(*)(AbstractHorse*,bool))0x0201A934)(this, arg1);
    }
    bool canBeLeashed(mc_boost::shared_ptr<Player> const &arg1) {
        return ((bool(*)(AbstractHorse*,mc_boost::shared_ptr<Player> const&))0x0201A93C)(this, arg1);
    }
    bool isEating() {
        return ((bool(*)(AbstractHorse*))0x0201A94C)(this);
    }
    unsigned int onLeashDistance(float arg1) {
        return ((unsigned int(*)(AbstractHorse*,float))0x0201A960)(this, arg1);
    }
    bool isStanding() {
        return ((bool(*)(AbstractHorse*))0x0201A9CC)(this);
    }
    bool isBred() {
        return ((bool(*)(AbstractHorse*))0x0201A9E0)(this);
    }
    unsigned int setBred(bool arg1) {
        return ((unsigned int(*)(AbstractHorse*,bool))0x0201A9F4)(this, arg1);
    }
    unsigned int setSaddled(bool arg1) {
        return ((unsigned int(*)(AbstractHorse*,bool))0x0201AA0C)(this, arg1);
    }
    unsigned int getTemper() {
        return ((unsigned int(*)(AbstractHorse*))0x0201AA74)(this);
    }
    unsigned int setTemper(int arg1) {
        return ((unsigned int(*)(AbstractHorse*,int))0x0201AA7C)(this, arg1);
    }
    unsigned int modifyTemper(int arg1) {
        return ((unsigned int(*)(AbstractHorse*,int))0x0201AA84)(this, arg1);
    }
    unsigned int hurt(DamageSource const *arg1, float arg2) {
        return ((unsigned int(*)(AbstractHorse*,DamageSource const*,float))0x0201AB24)(this, arg1, arg2);
    }
    bool isPushable(mc_boost::shared_ptr<Entity> arg1) {
        return ((bool(*)(AbstractHorse*,mc_boost::shared_ptr<Entity>))0x0201B188)(this, arg1);
    }
    unsigned int openMouth() {
        return ((unsigned int(*)(AbstractHorse*))0x0201B250)(this);
    }
    unsigned int eating(int arg1) {
        return ((unsigned int(*)(AbstractHorse*,int))0x0201B27C)(this, arg1);
    }
    unsigned int causeFallDamage(float arg1, float arg2) {
        return ((unsigned int(*)(AbstractHorse*,float,float))0x0201B658)(this, arg1, arg2);
    }
    unsigned int mobInteract(mc_boost::shared_ptr<Player> const &arg1, InteractionHand::EInteractionHand arg2) {
        return ((unsigned int(*)(AbstractHorse*,mc_boost::shared_ptr<Player> const&,InteractionHand::EInteractionHand))0x0201BAEC)(this, arg1, arg2);
    }
    unsigned int getInventorySize() {
        return ((unsigned int(*)(AbstractHorse*))0x0201BDB8)(this);
    }
    unsigned int createInventory() {
        return ((unsigned int(*)(AbstractHorse*))0x0201BF70)(this);
    }
    unsigned int updateEquipment() {
        return ((unsigned int(*)(AbstractHorse*))0x0201C770)(this);
    }
    unsigned int getClosestMommy(mc_boost::shared_ptr<Entity> const &arg1, double arg2) {
        return ((unsigned int(*)(AbstractHorse*,mc_boost::shared_ptr<Entity> const&,double))0x0201C928)(this, arg1, arg2);
    }
    unsigned int getCustomJump() {
        return ((unsigned int(*)(AbstractHorse*))0x0201CE34)(this);
    }
    unsigned int getJumpSound() {
        return ((unsigned int(*)(AbstractHorse*))0x0201CE78)(this);
    }
    unsigned int getDeathSound() {
        return ((unsigned int(*)(AbstractHorse*))0x0201CE84)(this);
    }
    unsigned int getHurtSound(DamageSource const *arg1) {
        return ((unsigned int(*)(AbstractHorse*,DamageSource const*))0x0201CE8C)(this, arg1);
    }
    unsigned int getAmbientSound() {
        return ((unsigned int(*)(AbstractHorse*))0x0201CE94)(this);
    }
    unsigned int getAngrySound() {
        return ((unsigned int(*)(AbstractHorse*))0x0201CE9C)(this);
    }
    bool canBeSaddled() {
        return ((bool(*)(AbstractHorse*))0x0201CEA4)(this);
    }
    unsigned int playStepSound(BlockPos const &arg1, Block *arg2) {
        return ((unsigned int(*)(AbstractHorse*,BlockPos const&,Block*))0x0201CEAC)(this, arg1, arg2);
    }
    unsigned int playGallopSound(SoundType const *arg1) {
        return ((unsigned int(*)(AbstractHorse*,SoundType const*))0x0201D1A4)(this, arg1);
    }
    unsigned int registerAttributes() {
        return ((unsigned int(*)(AbstractHorse*))0x0201D250)(this);
    }
    unsigned int getMaxSpawnClusterSize() {
        return ((unsigned int(*)(AbstractHorse*))0x0201D31C)(this);
    }
    unsigned int getMaxTemper() {
        return ((unsigned int(*)(AbstractHorse*))0x0201D324)(this);
    }
    unsigned int getSoundVolume() {
        return ((unsigned int(*)(AbstractHorse*))0x0201D32C)(this);
    }
    unsigned int getAmbientSoundInterval() {
        return ((unsigned int(*)(AbstractHorse*))0x0201D338)(this);
    }
    unsigned int openInventory(mc_boost::shared_ptr<Player> const &arg1) {
        return ((unsigned int(*)(AbstractHorse*,mc_boost::shared_ptr<Player> const&))0x0201D340)(this, arg1);
    }
    unsigned int CheckAndSetInLove(mc_boost::shared_ptr<Player> arg1) {
        return ((unsigned int(*)(AbstractHorse*,mc_boost::shared_ptr<Player>))0x0201D884)(this, arg1);
    }
    unsigned int handleEating(mc_boost::shared_ptr<Player> const &arg1, mc_boost::shared_ptr<ItemInstance> const &arg2) {
        return ((unsigned int(*)(AbstractHorse*,mc_boost::shared_ptr<Player> const&,mc_boost::shared_ptr<ItemInstance> const&))0x0201DAD4)(this, arg1, arg2);
    }
    unsigned int doPlayerRide(mc_boost::shared_ptr<Player> const &arg1) {
        return ((unsigned int(*)(AbstractHorse*,mc_boost::shared_ptr<Player> const&))0x0201E170)(this, arg1);
    }
    bool isImmobile() {
        return ((bool(*)(AbstractHorse*))0x0201E434)(this);
    }
    bool isFood(mc_boost::shared_ptr<ItemInstance> const &arg1) {
        return ((bool(*)(AbstractHorse*,mc_boost::shared_ptr<ItemInstance> const&))0x0201E4F8)(this, arg1);
    }
    unsigned int moveTail() {
        return ((unsigned int(*)(AbstractHorse*))0x0201E500)(this);
    }
    unsigned int die(DamageSource const *arg1) {
        return ((unsigned int(*)(AbstractHorse*,DamageSource const*))0x0201E50C)(this, arg1);
    }
    unsigned int aiStep() {
        return ((unsigned int(*)(AbstractHorse*))0x0201E90C)(this);
    }
    unsigned int followMommy() {
        return ((unsigned int(*)(AbstractHorse*))0x0201ECFC)(this);
    }
    bool canEatGrass() {
        return ((bool(*)(AbstractHorse*))0x0201F184)(this);
    }
    unsigned int tick() {
        return ((unsigned int(*)(AbstractHorse*))0x0201F18C)(this);
    }
    unsigned int makeMad() {
        return ((unsigned int(*)(AbstractHorse*))0x0201F58C)(this);
    }
    unsigned int tameWithName(mc_boost::shared_ptr<Player> const &arg1) {
        return ((unsigned int(*)(AbstractHorse*,mc_boost::shared_ptr<Player> const&))0x0201F694)(this, arg1);
    }
    unsigned int travel(float arg1, float arg2, float arg3) {
        return ((unsigned int(*)(AbstractHorse*,float,float,float))0x0201FA4C)(this, arg1, arg2, arg3);
    }
    unsigned int updateModelAnimation() {
        return ((unsigned int(*)(AbstractHorse*))0x0202030C)(this);
    }
    static unsigned int addDataWalkers(DataFixerUpper *arg1, unsigned long long arg2) {
        return ((unsigned int(*)(DataFixerUpper*,unsigned long long))0x0202041C)(arg1, arg2);
    }
    unsigned int addAdditonalSaveData(CompoundTag *arg1) {
        return ((unsigned int(*)(AbstractHorse*,CompoundTag*))0x02020500)(this, arg1);
    }
    unsigned int readAdditionalSaveData(CompoundTag *arg1) {
        return ((unsigned int(*)(AbstractHorse*,CompoundTag*))0x02020C0C)(this, arg1);
    }
    bool canMate(mc_boost::shared_ptr<Animal> const &arg1) {
        return ((bool(*)(AbstractHorse*,mc_boost::shared_ptr<Animal> const&))0x02021C1C)(this, arg1);
    }
    bool canParent() {
        return ((bool(*)(AbstractHorse*))0x02021C24)(this);
    }
    unsigned int getBreedOffspring(mc_boost::shared_ptr<AgableMob> arg1) {
        return ((unsigned int(*)(AbstractHorse*,mc_boost::shared_ptr<AgableMob>))0x02021D1C)(this, arg1);
    }
    unsigned int generateRandomMaxHealth() {
        return ((unsigned int(*)(AbstractHorse*))0x02021D68)(this);
    }
    unsigned int generateRandomJumpStrength() {
        return ((unsigned int(*)(AbstractHorse*))0x02021E34)(this);
    }
    unsigned int generateRandomSpeed() {
        return ((unsigned int(*)(AbstractHorse*))0x02021EE0)(this);
    }
    unsigned int setOffspringAttributes(mc_boost::shared_ptr<AgableMob> const &arg1, mc_boost::shared_ptr<AbstractHorse> const &arg2) {
        return ((unsigned int(*)(AbstractHorse*,mc_boost::shared_ptr<AgableMob> const&,mc_boost::shared_ptr<AbstractHorse> const&))0x02021F98)(this, arg1, arg2);
    }
    bool canBeControlledByRider() {
        return ((bool(*)(AbstractHorse*))0x02022350)(this);
    }
    unsigned int getEatAnim(float arg1) {
        return ((unsigned int(*)(AbstractHorse*,float))0x020224D8)(this, arg1);
    }
    unsigned int getStandAnim(float arg1) {
        return ((unsigned int(*)(AbstractHorse*,float))0x020224EC)(this, arg1);
    }
    unsigned int getMouthAnim(float arg1) {
        return ((unsigned int(*)(AbstractHorse*,float))0x02022500)(this, arg1);
    }
    unsigned int spawnTamingParticles(bool arg1) {
        return ((unsigned int(*)(AbstractHorse*,bool))0x02022514)(this, arg1);
    }
    unsigned int handleEntityEvent(unsigned char arg1, int arg2) {
        return ((unsigned int(*)(AbstractHorse*,unsigned char,int))0x020229C4)(this, arg1, arg2);
    }
    unsigned int positionRider(mc_boost::shared_ptr<Entity> const &arg1) {
        return ((unsigned int(*)(AbstractHorse*,mc_boost::shared_ptr<Entity> const&))0x02022A10)(this, arg1);
    }
    bool onLadder() {
        return ((bool(*)(AbstractHorse*))0x02023028)(this);
    }
    unsigned int getEyeHeight() {
        return ((unsigned int(*)(AbstractHorse*))0x02023030)(this);
    }
    unsigned int wearsArmor() {
        return ((unsigned int(*)(AbstractHorse*))0x02023038)(this);
    }
    bool isArmor(mc_boost::shared_ptr<ItemInstance> const &arg1) {
        return ((bool(*)(AbstractHorse*,mc_boost::shared_ptr<ItemInstance> const&))0x02023040)(this, arg1);
    }
    unsigned int setSlot(int arg1, mc_boost::shared_ptr<ItemInstance> const &arg2) {
        return ((unsigned int(*)(AbstractHorse*,int,mc_boost::shared_ptr<ItemInstance> const&))0x02023048)(this, arg1, arg2);
    }
    unsigned int getControllingPassenger() {
        return ((unsigned int(*)(AbstractHorse*))0x02023418)(this);
    }
    //unsigned int finalizeMobSpawn(DifficultyInstance const &arg1, MobGroupData *arg2, mstd::wstring arg3) {
    //    return ((unsigned int(*)(AbstractHorse*,DifficultyInstance const&,MobGroupData*,mstd::wstring))0x02023554)(this, arg1, arg2, arg3);
    //}
    unsigned int removeWhenFarAway() {
        return ((unsigned int(*)(AbstractHorse*))0x02023660)(this);
    }
    void __dt(bool disposing = true) {
        ((void(*)(AbstractHorse*,bool))0x020B0554)(this, disposing);
    }
    unsigned int GetType() {
        return ((unsigned int(*)(AbstractHorse*))0x020B16EC)(this);
    }
};
}