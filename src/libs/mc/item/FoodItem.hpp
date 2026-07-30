#pragma once

#include <libs/mc/entity/effect/MobEffectInstance.hpp>
#include <libs/mc/item/ItemTooltipDataHolder.hpp>

#include "Item.hpp"

namespace mc
{

template <typename T> class not_null_ptr;
class ItemInstance;
class TextureAtlasSprite;

} // namespace mc

namespace mc_vtbl
{

struct VTable_FoodItem_Functions
{
public:
    MC_VFUNC(void, mc::Item, getDefaultInstance__Fv);
    MC_VFUNC(void, mc::Item, verifyTagAfterLoad__FP11CompoundTag, MC_UNDEFINED_TYPE(mc::CompoundTag*));
    MC_VFUNC(void, mc::Item, GetUseTooltip__FRC21ItemTooltipDataHolder, MC_UNDEFINED_TYPE(const mc::ItemToolTipDataHolder&));
    MC_VFUNC(void, mc::Item, __dt__Fv, bool);
    MC_VFUNC(void, mc::Item, useOn__FQ2_5boost25shared_ptr__tm__8_6PlayerP5LevelRC8BlockPosQ2_15InteractionHand16EInteractionHandPC9DirectionfN26b);
    MC_VFUNC(void, mc::Item, getDestroySpeed__F35not_null_ptr__tm__15_12ItemInstancePC10BlockState);
    MC_VFUNC(void, mc::Item, TestUse__FP5LevelQ2_5boost25shared_ptr__tm__8_6PlayerQ2_15InteractionHand16EInteractionHand);
    MC_VFUNC(void, mc::Item, use__FP5LevelQ2_5boost25shared_ptr__tm__8_6PlayerQ2_15InteractionHand16EInteractionHand);
    MC_VFUNC(void, mc::Item, finishUsingItem__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost33shared_ptr__tm__15_12LivingEntity);
    MC_VFUNC(void, mc::Item, getMaxStackSize__Fv);
    MC_VFUNC(void, mc::Item, getLevelDataForAuxValue__Fi);
    MC_VFUNC(void, mc::Item, hurtEnemy__F35not_null_ptr__tm__15_12ItemInstanceQ2_5boost33shared_ptr__tm__15_12LivingEntityT2, mc::not_null_ptr<mc::ItemInstance>, mc_boost::shared_ptr<mc::LivingEntity>, mc_boost::shared_ptr<mc::LivingEntity>);
    MC_VFUNC(void, mc::Item, mineBlock__F35not_null_ptr__tm__15_12ItemInstanceP5LevelPC10BlockStateRC8BlockPosQ2_5boost33shared_ptr__tm__15_12LivingEntity, mc::not_null_ptr<mc::ItemInstance>, mc::Level*, mc::BlockState const*, mc::BlockPos const&, mc_boost::shared_ptr<mc::LivingEntity>);
    MC_VFUNC(void, mc::Item, getAttackDamage__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Item, canDestroySpecial__FPC10BlockState);
    MC_VFUNC(void, mc::Item, interactEnemy__F35not_null_ptr__tm__15_12ItemInstanceQ2_5boost25shared_ptr__tm__8_6PlayerQ2_5boost33shared_ptr__tm__15_12LivingEntityQ2_15InteractionHand16EInteractionHand);
    MC_VFUNC(bool, mc::Item, isHandEquipped__Fv);
    MC_VFUNC(bool, mc::Item, isMirroredArt__Fv);
    MC_VFUNC(void, mc::Item, getDescriptionId__Fi);
    MC_VFUNC(void, mc::Item, getDescriptionId__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Item, getUseDescriptionId__Fv);
    MC_VFUNC(void, mc::Item, getUseDescriptionId__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Item, shouldOverrideMultiplayerNBT__Fv);
    MC_VFUNC(void, mc::Item, getColor__F35not_null_ptr__tm__15_12ItemInstancei);
    MC_VFUNC(void, mc::Item, inventoryTick__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost25shared_ptr__tm__8_6Entityib);
    MC_VFUNC(void, mc::Item, onCraftedBy__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(bool, mc::Item, isComplex__Fv);
    MC_VFUNC(void, mc::Item, getUseAnimation__CF36not_null_ptr__tm__16_C12ItemInstance);
    MC_VFUNC(void, mc::Item, getUseDuration__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Item, releaseUsing__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost33shared_ptr__tm__15_12LivingEntityi, mc::not_null_ptr<mc::ItemInstance>, mc::Level*, mc_boost::shared_ptr<mc::LivingEntity>, int);
    MC_VFUNC(void, mc::Item, appendHoverText__F35not_null_ptr__tm__15_12ItemInstanceQ2_5boost25shared_ptr__tm__8_6PlayerPQ2_3std66vector__tm__52_10HtmlStringQ2_3std30allocator__tm__13_10HtmlStringb);
    MC_VFUNC(void, mc::Item, getName__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(bool, mc::Item, isFoil__F35not_null_ptr__tm__15_12ItemInstance, mc::not_null_ptr<mc::ItemInstance>);
    MC_VFUNC(void, mc::Item, getRarity__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(bool, mc::Item, isEnchantable__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Item, getEnchantmentValue__Fv);
    MC_VFUNC(void, mc::Item, mayBePlacedInAdventureMode__Fv);
    MC_VFUNC(bool, mc::Item, isValidRepairItem__F35not_null_ptr__tm__15_12ItemInstanceT1);
    MC_VFUNC(void, mc::Item, getDefaultAttributeModifiers__FPC13EquipmentSlot);
    MC_VFUNC(void, mc::Item, registerIcons__FP12IconRegister);
    MC_VFUNC(void, mc::Item, hasMultipleSpriteLayers__Fv);
    MC_VFUNC(void, mc::Item, getLayerIcon__FiT135not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(int, mc::Item, getIconType__Fv);
    MC_VFUNC(mc::TextureAtlasSprite*, mc::Item, getIcon__Fi, int);
    MC_VFUNC(mc::TextureAtlasSprite*, mc::Item, getIcon__F35not_null_ptr__tm__15_12ItemInstance, mc::not_null_ptr<mc::ItemInstance>);
    MC_VFUNC(void, mc::Item, GetArmorType__Fv);
    MC_VFUNC(void, mc::Item, GetOverrideCount__Fv);
    MC_VFUNC(void, mc::Item, GetOverrideCountColour__Fv);
    MC_VFUNC(void, mc::Item, GetOverrideCountIcon__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Item, addEatEffect__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::Item, getNutrition__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Item, getSaturationModifier__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(bool, mc::Item, isMeat__Fv);
    MC_VFUNC(void, mc::Item, setEatEffect__FP17MobEffectInstancef);
    MC_VFUNC(void, mc::Item, setCanAlwaysEat__Fv);
};

struct VTable_FoodItem : public mc_ghs::VTable, public VTable_FoodItem_Functions
{
};

} // namespace mc_vtbl

namespace mc {

class FoodItem : public Item {
public:
    mc_vtbl::VTable_FoodItem *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_FoodItem*>(vtable);
    }
    unsigned int _init() {
        return ((unsigned int(*)(FoodItem*))0x024138E8)(this);
    }
    // static FoodItem *__ct(void *ptr, int arg2, float arg3, bool arg4) {
    //     return ((FoodItem*(*)(void*,int,float,bool))0x02413908)(ptr, arg2, arg3, arg4);
    // }
    // FoodItem(int arg1, float arg2, bool arg3) {
    //     ((void(*)(FoodItem*,int,float,bool))0x02413908)(this, arg1, arg2, arg3);
    // }
    // static FoodItem *__ct(void *ptr, int arg2, bool arg3) {
    //     return ((FoodItem*(*)(void*,int,bool))0x024139C8)(ptr, arg2, arg3);
    // }
    // FoodItem(int arg1, bool arg2) {
    //     ((void(*)(FoodItem*,int,bool))0x024139C8)(this, arg1, arg2);
    // }
    unsigned int finishUsingItem(mc_boost::shared_ptr<ItemInstance> arg1, Level *arg2, mc_boost::shared_ptr<LivingEntity> arg3) {
        return ((unsigned int(*)(FoodItem*,mc_boost::shared_ptr<ItemInstance>,Level*,mc_boost::shared_ptr<LivingEntity>))0x02413A74)(this, arg1, arg2, arg3);
    }
    unsigned int addEatEffect(mc_boost::shared_ptr<ItemInstance> arg1, Level *arg2, mc_boost::shared_ptr<Player> arg3) {
        return ((unsigned int(*)(FoodItem*,mc_boost::shared_ptr<ItemInstance>,Level*,mc_boost::shared_ptr<Player>))0x02414738)(this, arg1, arg2, arg3);
    }
    unsigned int getUseDuration(mc_boost::shared_ptr<ItemInstance> arg1) {
        return ((unsigned int(*)(FoodItem*,mc_boost::shared_ptr<ItemInstance>))0x024148A8)(this, arg1);
    }
    unsigned int getUseAnimation(mc_boost::shared_ptr<ItemInstance const> arg1) {
        return ((unsigned int(*)(FoodItem*,mc_boost::shared_ptr<ItemInstance const>))0x024148C0)(this, arg1);
    }
    unsigned int use(Level *arg1, mc_boost::shared_ptr<Player> arg2, InteractionHand::EInteractionHand arg3) {
        return ((unsigned int(*)(FoodItem*,Level*,mc_boost::shared_ptr<Player>,InteractionHand::EInteractionHand))0x024148C8)(this, arg1, arg2, arg3);
    }
    bool canEat(mc_boost::shared_ptr<Player> arg1) {
        return ((bool(*)(FoodItem*,mc_boost::shared_ptr<Player>))0x02414C48)(this, arg1);
    }
    unsigned int GetUseTooltip(ItemTooltipDataHolder const &arg1) {
        return ((unsigned int(*)(FoodItem*,ItemTooltipDataHolder const&))0x02414CCC)(this, arg1);
    }
    unsigned int getNutrition(mc_boost::shared_ptr<ItemInstance> arg1) {
        return ((unsigned int(*)(FoodItem*,mc_boost::shared_ptr<ItemInstance>))0x02414DD4)(this, arg1);
    }
    unsigned int getSaturationModifier(mc_boost::shared_ptr<ItemInstance> arg1) {
        return ((unsigned int(*)(FoodItem*,mc_boost::shared_ptr<ItemInstance>))0x02414EF0)(this, arg1);
    }
    bool isMeat() {
        return ((bool(*)(FoodItem*))0x0241500C)(this);
    }
    unsigned int setEatEffect(MobEffectInstance *arg1, float arg2) {
        return ((unsigned int(*)(FoodItem*,MobEffectInstance*,float))0x02415014)(this, arg1, arg2);
    }
    unsigned int setCanAlwaysEat() {
        return ((unsigned int(*)(FoodItem*))0x02415084)(this);
    }
    unsigned int setIsFastFood() {
        return ((unsigned int(*)(FoodItem*))0x02415090)(this);
    }
    void __dt(bool disposing = false) {
        ((void(*)(FoodItem*,bool))0x0246CD54)(this, disposing);
    }
    ~FoodItem() {
        ((void(*)(FoodItem*))0x0246CD54)(this);
    }
};

}