#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>
// #include <libs/mc/internal/std/vector.hpp>
#include <libs/mc/util/ArrayWithLength.hpp>

namespace mc
{

class DamageSource;
class Enchantment;
class EnchantmentCategory;
class Entity;
class EquipmentSlot;
class ItemInstance;
class LivingEntity;
class Rarity;

} // namespace mc

namespace mc_vtbl
{

struct VTable_Enchantment_Functions
{
    MC_VFUNC(mc::Rarity*, mc::Enchantment, getRarity__Fv);
#if 0 // weak_ptr未解析
    MC_VFUNC(void, mc::Enchantment, getSlotItems__FQ2_5boost33shared_ptr__tm__15_12LivingEntity, mstd::vector<mc_boost::weak_ptr<mc::ItemInstance>>&, mc_boost::shared_ptr<mc::LivingEntity>);
#else
    MC_VFUNC(void, mc::Enchantment, getSlotItems__FQ2_5boost33shared_ptr__tm__15_12LivingEntity, void*, mc_boost::shared_ptr<mc::LivingEntity>);
#endif
    MC_VFUNC(int, mc::Enchantment, getMinLevel__Fv);
    MC_VFUNC(int, mc::Enchantment, getMaxLevel__Fv);
    MC_VFUNC(int, mc::Enchantment, getMinCost__Fi, int);
    MC_VFUNC(int, mc::Enchantment, getMaxCost__Fi, int);
    MC_VFUNC(int, mc::Enchantment, getDamageProtection__FiPC12DamageSource, int, mc::DamageSource const*);
    MC_VFUNC(float, mc::Enchantment, getDamageBonus__FiRCQ2_5boost33shared_ptr__tm__15_12LivingEntity, int, mc_boost::shared_ptr<mc::LivingEntity> const&);
    MC_VFUNC(void, mc::Enchantment, checkCompatibility__CFPC11Enchantment, mc::Enchantment const*);
    MC_VFUNC(void, mc::Enchantment, setDescriptionId__Fi, int);
    MC_VFUNC(int, mc::Enchantment, getDescriptionId__Fv);
    MC_VFUNC(void, mc::Enchantment, getFullname__Fi, mstd::wstring&, int);
    MC_VFUNC(bool, mc::Enchantment, canEnchant__F35not_null_ptr__tm__15_12ItemInstance, mc_boost::shared_ptr<mc::ItemInstance>);
    MC_VFUNC(void, mc::Enchantment, doPostAttack__FQ2_5boost33shared_ptr__tm__15_12LivingEntityQ2_5boost25shared_ptr__tm__8_6Entityi, mc_boost::shared_ptr<mc::LivingEntity>, mc_boost::shared_ptr<mc::Entity>, int);
    MC_VFUNC(void, mc::Enchantment, doPostHurt__FQ2_5boost33shared_ptr__tm__15_12LivingEntityQ2_5boost25shared_ptr__tm__8_6Entityi, mc_boost::shared_ptr<mc::LivingEntity>, mc_boost::shared_ptr<mc::Entity>, int);
    MC_VFUNC(bool, mc::Enchantment, isTreasureOnly__Fv);
    MC_VFUNC(bool, mc::Enchantment, isCurse__Fv);
    MC_VFUNC(void, mc::Enchantment, __dt__Fv, bool);
};

struct VTable_Enchantment : public mc_ghs::VTable, public VTable_Enchantment_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class Enchantment
{
public:
    unsigned int field_0x0;
    unsigned int descriptionId;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_Enchantment *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_Enchantment*>(vtable);
    }

    static Enchantment *byId(int arg1)
    {
        return ((Enchantment*(*)(int))0x022C8F28)(arg1);
    }
    static int getId(Enchantment *arg1)
    {
        return ((int(*)(Enchantment*))0x022C9CF0)(arg1);
    }
    int getId()
    {
        return getId(this);
    }
    static Enchantment *byName(const mstd::wstring &arg1)
    {
        return ((Enchantment*(*)(const mstd::wstring&))0x022DA484)(arg1);
    }
    Rarity *getRarity()
    {
        return ((Rarity*(*)(Enchantment*))0x022DA508)(this);
    }
#if 0 // weak_ptr未解析
    void getSlotItems(mstd::vector<mc_boost::weak_ptr<ItemInstance>> &result, mc_boost::shared_ptr<LivingEntity> arg1)
    {
        ((void(*)(Enchantment*,mstd::vector<mc_boost::weak_ptr<ItemInstance>>&,mc_boost::shared_ptr<LivingEntity>))0x022DB30C)(this, result, arg1);
    }
    mstd::vector<mc_boost::weak_ptr<ItemInstance>> getSlotItems(mc_boost::shared_ptr<LivingEntity> arg1)
    {
        mstd::vector<mc_boost::weak_ptr<ItemInstance>> result;
        getSlotItems(result, arg1);
        return result;
    }
#else
    void getSlotItems(void *result, mc_boost::shared_ptr<LivingEntity> arg1)
    {
        ((void(*)(Enchantment*,void*,mc_boost::shared_ptr<LivingEntity>))0x022DB30C)(this, result, arg1);
    }
    void *getSlotItems(mc_boost::shared_ptr<LivingEntity> arg1)
    {
        void *result;
        getSlotItems(result, arg1);
        return result;
    }
#endif
    int getMinLevel()
    {
        return ((int(*)(Enchantment*))0x022DB578)(this);
    }
    int getMaxLevel()
    {
        return ((int(*)(Enchantment*))0x022DB580)(this);
    }
    int getMinCost(int arg1)
    {
        return ((int(*)(Enchantment*,int))0x022DB588)(this, arg1);
    }
    int getMaxCost(int arg1)
    {
        return ((int(*)(Enchantment*,int))0x022DB594)(this, arg1);
    }
    int getDamageProtection(int arg1, DamageSource const *arg2)
    {
        return ((int(*)(Enchantment*,int,DamageSource const*))0x022DB5C4)(this, arg1, arg2);
    }
    float getDamageBonus(int arg1, mc_boost::shared_ptr<LivingEntity> const &arg2)
    {
        return ((float(*)(Enchantment*,int,mc_boost::shared_ptr<LivingEntity> const&))0x022DB5CC)(this, arg1, arg2);
    }
    bool isCompatibleWith(Enchantment *arg1)
    {
        return ((bool(*)(Enchantment*,Enchantment*))0x022DB5D8)(this, arg1);
    }
    void checkCompatibility(Enchantment const *arg1)
    {
        ((void(*)(Enchantment*,Enchantment const*))0x022DB658)(this, arg1);
    }
    void setDescriptionId(int descriptionId)
    {
        ((void(*)(Enchantment*,int))0x022DB668)(this, descriptionId);
    }
    int getDescriptionId()
    {
        return ((int(*)(Enchantment*))0x022DB670)(this);
    }
    void getLevelString(mstd::wstring &name, int level)
    {
        ((void(*)(Enchantment*,mstd::wstring&,int))0x022DB678)(this, name, level);
    }
    mstd::wstring getLevelString(int level)
    {
        mstd::wstring name;
        getLevelString(name, level);
        return name;
    }
    void getFullname(mstd::wstring &name, int arg1)
    {
        ((void(*)(Enchantment*,mstd::wstring&,int))0x022DB7E0)(this, name, arg1);
    }
    mstd::wstring getFullname(int arg1)
    {
        mstd::wstring name;
        getFullname(name, arg1);
        return name;
    }
    bool canEnchant(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        return ((bool(*)(Enchantment*,mc_boost::shared_ptr<ItemInstance>))0x022DB92C)(this, arg1);
    }
    void doPostAttack(mc_boost::shared_ptr<LivingEntity> arg1, mc_boost::shared_ptr<Entity> arg2, int arg3)
    {
        ((void(*)(Enchantment*,mc_boost::shared_ptr<LivingEntity>,mc_boost::shared_ptr<Entity>,int))0x022DB9E0)(this, arg1, arg2, arg3);
    }
    void doPostHurt(mc_boost::shared_ptr<LivingEntity> arg1, mc_boost::shared_ptr<Entity> arg2, int arg3)
    {
        ((void(*)(Enchantment*,mc_boost::shared_ptr<LivingEntity>,mc_boost::shared_ptr<Entity>,int))0x022DB9E4)(this, arg1, arg2, arg3);
    }
    bool isTreasureOnly()
    {
        return ((bool(*)(Enchantment*))0x022DB9E8)(this);
    }
    bool isCurse()
    {
        return ((bool(*)(Enchantment*))0x022DB9F0)(this);
    }
    static Enchantment *__ct(Enchantment *ptr, Rarity const *arg2, EnchantmentCategory const *arg3, arrayWithLength<EquipmentSlot const*> arg4)
    {
        return ((Enchantment*(*)(Enchantment*,Rarity const*,EnchantmentCategory const*,arrayWithLength<EquipmentSlot const*>))0x022DB9F8)(ptr, arg2, arg3, arg4);
    }
    static void staticCtor()
    {
        ((void(*)())0x022DBC14)();
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Enchantment*,bool))0x023069CC)(this, disposing);
    }

    mc::Rarity *invoke_getRarity() { return getVTable()->getRarity__Fv(this); }
#if 0 // weak_ptr未解析
    void invoke_getSlotItems(mstd::vector<mc_boost::weak_ptr<mc::ItemInstance>> &arg1, mc_boost::shared_ptr<mc::LivingEntity> arg2) { getVTable()->getSlotItems__FQ2_5boost33shared_ptr__tm__15_12LivingEntity(this, arg1, arg2); }
#else
    void invoke_getSlotItems(void *arg1, mc_boost::shared_ptr<mc::LivingEntity> arg2) { getVTable()->getSlotItems__FQ2_5boost33shared_ptr__tm__15_12LivingEntity(this, arg1, arg2); }
#endif
    int invoke_getMinLevel() { return getVTable()->getMinLevel__Fv(this); }
    int invoke_getMaxLevel() { return getVTable()->getMaxLevel__Fv(this); }
    int invoke_getMinCost(int arg1) { return getVTable()->getMinCost__Fi(this, arg1); }
    int invoke_getMaxCost(int arg1) { return getVTable()->getMaxCost__Fi(this, arg1); }
    int invoke_getDamageProtection(int arg1, mc::DamageSource const *arg2) { return getVTable()->getDamageProtection__FiPC12DamageSource(this, arg1, arg2); }
    float invoke_getDamageBonus(int arg1, mc_boost::shared_ptr<mc::LivingEntity> const &arg2) { return getVTable()->getDamageBonus__FiRCQ2_5boost33shared_ptr__tm__15_12LivingEntity(this, arg1, arg2); }
    void invoke_checkCompatibility(mc::Enchantment const *arg1) { getVTable()->checkCompatibility__CFPC11Enchantment(this, arg1); }
    void invoke_setDescriptionId(int arg1) { getVTable()->setDescriptionId__Fi(this, arg1); }
    int invoke_getDescriptionId() { return getVTable()->getDescriptionId__Fv(this); }
    void invoke_getFullname(mstd::wstring &arg1, int arg2) { getVTable()->getFullname__Fi(this, arg1, arg2); }
    bool invoke_canEnchant(mc_boost::shared_ptr<mc::ItemInstance> arg1) { return getVTable()->canEnchant__F35not_null_ptr__tm__15_12ItemInstance(this, arg1); }
    void invoke_doPostAttack(mc_boost::shared_ptr<mc::LivingEntity> arg1, mc_boost::shared_ptr<mc::Entity> arg2, int arg3) { getVTable()->doPostAttack__FQ2_5boost33shared_ptr__tm__15_12LivingEntityQ2_5boost25shared_ptr__tm__8_6Entityi(this, arg1, arg2, arg3); }
    void invoke_doPostHurt(mc_boost::shared_ptr<mc::LivingEntity> arg1, mc_boost::shared_ptr<mc::Entity> arg2, int arg3) { getVTable()->doPostHurt__FQ2_5boost33shared_ptr__tm__15_12LivingEntityQ2_5boost25shared_ptr__tm__8_6Entityi(this, arg1, arg2, arg3); }
    bool invoke_isTreasureOnly() { return getVTable()->isTreasureOnly__Fv(this); }
    bool invoke_isCurse() { return getVTable()->isCurse__Fv(this); }
    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
};
MC_CHECK_SIZE(Enchantment, 0x18);

} // namespace mc
