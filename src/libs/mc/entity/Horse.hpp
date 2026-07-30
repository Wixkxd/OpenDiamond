#include "Entity.hpp"
#include "AbstractHorse.hpp"

namespace mc {
    class DataFixerUpper;
    class Container;
    class EntityDataAccessor_Base;
    class EntityTooltipDataHolder;
}

namespace mc {
class Horse : public AbstractHorse{
public:
    class HorseGroupData {
    public:
        static HorseGroupData *__ct(HorseGroupData *ptr, int arg2) {
            return ((HorseGroupData*(*)(HorseGroupData*,int))0x0250A948)(ptr, arg2);
        }
        void __dt(bool disposing = true) {
            ((void(*)(HorseGroupData*,bool))0x0252EFDC)(this, disposing);
        }
    };

    static unsigned int create(Level *arg1) {
        return ((unsigned int(*)(Level*))0x023E6764)(arg1);
    }
    void __dt(bool disposing = true) {
        ((void(*)(Horse*,bool))0x0247B480)(this, disposing);
    }
    unsigned int getArmorType() {
        return ((unsigned int(*)(Horse*))0x0247B738)(this);
    }
    unsigned int containerChanged(Container *arg1) {
        return ((unsigned int(*)(Horse*,Container*))0x0247BA70)(this, arg1);
    }
    static unsigned int addDataWalkers(DataFixerUpper *arg1) {
        return ((unsigned int(*)(DataFixerUpper*))0x025057B0)(arg1);
    }
    static unsigned int staticCtor() {
        return ((unsigned int(*)())0x025058AC)();
    }
    static Horse *__ct(Horse *ptr, Level *arg2) {
        return ((Horse*(*)(Horse*,Level*))0x02505A5C)(ptr, arg2);
    }
    unsigned int defineSynchedData() {
        return ((unsigned int(*)(Horse*))0x02505BC4)(this);
    }
    unsigned int getVariant() {
        return ((unsigned int(*)(Horse*))0x02505E28)(this);
    }
    unsigned int addAdditonalSaveData(CompoundTag *arg1) {
        return ((unsigned int(*)(Horse*,CompoundTag*))0x02505EA8)(this, arg1);
    }
    unsigned int clearLayeredTextureInfo() {
        return ((unsigned int(*)(Horse*))0x02506350)(this);
    }
    unsigned int setVariant(int arg1) {
        return ((unsigned int(*)(Horse*,int))0x025063D0)(this, arg1);
    }
    unsigned int readAdditionalSaveData(CompoundTag *arg1) {
        return ((unsigned int(*)(Horse*,CompoundTag*))0x02506474)(this, arg1);
    }
    unsigned int rebuildLayeredTextureInfo() {
        return ((unsigned int(*)(Horse*))0x02506B9C)(this);
    }
    unsigned int getLayeredTextureHashName() {
        return ((unsigned int(*)(Horse*))0x02507194)(this);
    }
    unsigned int getLayeredTextureLayers() {
        return ((unsigned int(*)(Horse*))0x0250723C)(this);
    }
    bool isWearingDyedArmor() {
        return ((bool(*)(Horse*))0x02507298)(this);
    }
    unsigned int getDyedArmorColor() {
        return ((unsigned int(*)(Horse*))0x02507320)(this);
    }
    unsigned int getDyedArmorLayer() {
        return ((unsigned int(*)(Horse*))0x025075A4)(this);
    }
    unsigned int setArmorType(mc_boost::shared_ptr<ItemInstance> const &arg1) {
        return ((unsigned int(*)(Horse*,mc_boost::shared_ptr<ItemInstance> const&))0x025075F4)(this, arg1);
    }
    unsigned int updateEquipment() {
        return ((unsigned int(*)(Horse*))0x025078D4)(this);
    }
    unsigned int onSyncedDataUpdated(EntityDataAccessor_Base const *arg1) {
        return ((unsigned int(*)(Horse*,EntityDataAccessor_Base const*))0x025079FC)(this, arg1);
    }
    unsigned int playGallopSound(SoundType const *arg1) {
        return ((unsigned int(*)(Horse*,SoundType const*))0x02507A6C)(this, arg1);
    }
    unsigned int registerAttributes() {
        return ((unsigned int(*)(Horse*))0x02507B48)(this);
    }
    unsigned int tick() {
        return ((unsigned int(*)(Horse*))0x02507C98)(this);
    }
    unsigned int getAmbientSound() {
        return ((unsigned int(*)(Horse*))0x02507DD8)(this);
    }
    unsigned int getDeathSound() {
        return ((unsigned int(*)(Horse*))0x02507E0C)(this);
    }
    unsigned int getHurtSound(DamageSource const *arg1) {
        return ((unsigned int(*)(Horse*,DamageSource const*))0x02507E40)(this, arg1);
    }
    unsigned int getAngrySound() {
        return ((unsigned int(*)(Horse*))0x02507E74)(this);
    }
    unsigned int getDefaultLootTable() {
        return ((unsigned int(*)(Horse*))0x02507EA8)(this);
    }
    unsigned int mobInteract(mc_boost::shared_ptr<Player> const &arg1, InteractionHand::EInteractionHand arg2) {
        return ((unsigned int(*)(Horse*,mc_boost::shared_ptr<Player> const&,InteractionHand::EInteractionHand))0x02507EB4)(this, arg1, arg2);
    }
    unsigned int GetInteractTooltip(EntityTooltipDataHolder const &arg1) {
        return ((unsigned int(*)(Horse*,EntityTooltipDataHolder const&))0x02508C28)(this, arg1);
    }
    unsigned int HideUseTooltips() {
        return ((unsigned int(*)(Horse*))0x02509724)(this);
    }
    bool canMate(mc_boost::shared_ptr<Animal> const &arg1) {
        return ((bool(*)(Horse*,mc_boost::shared_ptr<Animal> const&))0x0250972C)(this, arg1);
    }
    unsigned int getBreedOffspring(mc_boost::shared_ptr<AgableMob> arg1) {
        return ((unsigned int(*)(Horse*,mc_boost::shared_ptr<AgableMob>))0x02509B20)(this, arg1);
    }
    unsigned int wearsArmor() {
        return ((unsigned int(*)(Horse*))0x0250A8BC)(this);
    }
    bool isArmor(mc_boost::shared_ptr<ItemInstance> const &arg1) {
        return ((bool(*)(Horse*,mc_boost::shared_ptr<ItemInstance> const&))0x0250A8C4)(this, arg1);
    }
    //unsigned int finalizeMobSpawn(DifficultyInstance const &arg1, MobGroupData *arg2, mstd::wstring arg3) {
    //    return ((unsigned int(*)(Horse*,DifficultyInstance const&,MobGroupData*,mstd::wstring))0x0250A9A4)(this, arg1, arg2, arg3);
    //}
    unsigned int removeWhenFarAway() {
        return ((unsigned int(*)(Horse*))0x0250AAD8)(this);
    }
    unsigned int GetType() {
        return ((unsigned int(*)(Horse*))0x0252EFCC)(this);
    }
};
}