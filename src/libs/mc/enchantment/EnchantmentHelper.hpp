#pragma once

#include <libs/mc/resources/NonNullList.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mstd { template <typename T> class vector; }

namespace mc
{

class DamageSource;
class Enchantment;
class EnchantmentInstance;
class ItemInstance;
class LivingEntity;
class Random;

class EnchantmentHelper
{
public:
    class GetDamageProtectionIteration
    {
    public:
        void doEnchantment(Enchantment *arg1, int arg2)
        {
            ((void(*)(GetDamageProtectionIteration*,Enchantment*,int))0x022F7DBC)(this, arg1, arg2);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(GetDamageProtectionIteration*,bool))0x02309394)(this, disposing);
        }
    };
    class GetDamageBonusIteration
    {
    public:
        void doEnchantment(Enchantment *arg1, int arg2)
        {
            ((void(*)(GetDamageBonusIteration*,Enchantment*,int))0x022F7E0C)(this, arg1, arg2);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(GetDamageBonusIteration*,bool))0x023093B4)(this, disposing);
        }
    };
    class DoPostHurtIteration
    {
    public:
        void doEnchantment(Enchantment *arg1, int arg2)
        {
            ((void(*)(DoPostHurtIteration*,Enchantment*,int))0x022F7E5C)(this, arg1, arg2);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(DoPostHurtIteration*,bool))0x023094A0)(this, disposing);
        }
    };
    class DoPostDamageIteration
    {
    public:
        void doEnchantment(Enchantment *arg1, int arg2)
        {
            ((void(*)(DoPostDamageIteration*,Enchantment*,int))0x022F8008)(this, arg1, arg2);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(DoPostDamageIteration*,bool))0x0230961C)(this, disposing);
        }
    };
    class EnchantmentIterationMethod
    {
    public:
        void __dt(bool disposing = true)
        {
            ((void(*)(EnchantmentIterationMethod*,bool))0x02309374)(this, disposing);
        }
    };

    static int getItemEnchantmentLevel(Enchantment const *enchantment, mc_boost::shared_ptr<ItemInstance> const &item)
    {
        return ((int(*)(Enchantment const*,mc_boost::shared_ptr<ItemInstance> const&))0x022F2DB0)(enchantment, item);
    }
    static void *getEnchantments(mc_boost::shared_ptr<ItemInstance> const &item)
    {
        return ((void*(*)(mc_boost::shared_ptr<ItemInstance> const&))0x022F3C00)(item);
    }
    // static void setEnchantments(mstd::unordered_map<Enchantment*, int> *enchantments, mc_boost::shared_ptr<ItemInstance> const &item)
    // {
    //     ((void(*)(mstd::unordered_map<Enchantment*, int>*,mc_boost::shared_ptr<ItemInstance> const&))0x022F3FB8)(enchantments, item);
    // }
    static void getEnchantmentLevel(Enchantment *enchantment, mc_boost::shared_ptr<LivingEntity> const &entity)
    {
        ((void(*)(Enchantment*,mc_boost::shared_ptr<LivingEntity> const&))0x022F4614)(enchantment, entity);
    }
    static void runIterationOnItem(EnchantmentIterationMethod &method, mc_boost::shared_ptr<ItemInstance> const &item)
    {
        ((void(*)(EnchantmentIterationMethod&,mc_boost::shared_ptr<ItemInstance> const&))0x022F4950)(method, item);
    }
    static void runIterationOnInventory(EnchantmentIterationMethod &method, NonNullList<mc_boost::shared_ptr<ItemInstance>> item)
    {
        ((void(*)(EnchantmentIterationMethod&,NonNullList<mc_boost::shared_ptr<ItemInstance>>))0x022F4BE4)(method, item);
    }
    static int getDamageProtection(NonNullList<mc_boost::shared_ptr<ItemInstance>> items, DamageSource const *damageSource)
    {
        return ((int(*)(NonNullList<mc_boost::shared_ptr<ItemInstance>>,DamageSource const*))0x022F4C6C)(items, damageSource);
    }
    static int getDamageBonus(mc_boost::shared_ptr<ItemInstance> const &item, mc_boost::shared_ptr<LivingEntity> const &entity)
    {
        return ((int(*)(mc_boost::shared_ptr<ItemInstance> const&,mc_boost::shared_ptr<LivingEntity> const&))0x022F4D88)(item, entity);
    }
    static bool doPostHurtEffects(mc_boost::shared_ptr<LivingEntity> const &entity1, mc_boost::shared_ptr<Entity> const &entity2)
    {
        return ((bool(*)(mc_boost::shared_ptr<LivingEntity> const&,mc_boost::shared_ptr<Entity> const&))0x022F4EC4)(entity1, entity2);
    }
    static bool doPostDamageEffects(mc_boost::shared_ptr<LivingEntity> const &entity1, mc_boost::shared_ptr<Entity> const &entity2)
    {
        return ((bool(*)(mc_boost::shared_ptr<LivingEntity> const&,mc_boost::shared_ptr<Entity> const&))0x022F5350)(entity1, entity2);
    }
    static int getKnockbackBonus(mc_boost::shared_ptr<LivingEntity> const &entity1, mc_boost::shared_ptr<LivingEntity> const &entity2)
    {
        return ((int(*)(mc_boost::shared_ptr<LivingEntity> const&,mc_boost::shared_ptr<LivingEntity> const&))0x022F5800)(entity1, entity2);
    }
    static int getFireAspect(mc_boost::shared_ptr<LivingEntity> const &entity)
    {
        return ((int(*)(mc_boost::shared_ptr<LivingEntity> const&))0x022F581C)(entity);
    }
    static int getRespiration(mc_boost::shared_ptr<LivingEntity> const &entity)
    {
        return ((int(*)(mc_boost::shared_ptr<LivingEntity> const&))0x022F5838)(entity);
    }
    static int getDepthStrider(mc_boost::shared_ptr<LivingEntity> const &entity)
    {
        return ((int(*)(mc_boost::shared_ptr<LivingEntity> const&))0x022F5854)(entity);
    }
    static int getBlockEfficiency(mc_boost::shared_ptr<LivingEntity> const &entity)
    {
        return ((int(*)(mc_boost::shared_ptr<LivingEntity> const&))0x022F5870)(entity);
    }
    static int getFishingLuckBonus(mc_boost::shared_ptr<ItemInstance> const &item)
    {
        return ((int(*)(mc_boost::shared_ptr<ItemInstance> const&))0x022F588C)(item);
    }
    static int getFishingSpeedBonus(mc_boost::shared_ptr<ItemInstance> const &item)
    {
        return ((int(*)(mc_boost::shared_ptr<ItemInstance> const&))0x022F58A8)(item);
    }
    static int getMobLooting(mc_boost::shared_ptr<LivingEntity> const &entity)
    {
        return ((int(*)(mc_boost::shared_ptr<LivingEntity> const&))0x022F58C4)(entity);
    }
    static bool hasAquaAffinity(mc_boost::shared_ptr<LivingEntity> const &entity)
    {
        return ((bool(*)(mc_boost::shared_ptr<LivingEntity> const&))0x022F58E0)(entity);
    }
    static bool hasFrostWalker(mc_boost::shared_ptr<LivingEntity> const &entity)
    {
        return ((bool(*)(mc_boost::shared_ptr<LivingEntity> const&))0x022F5924)(entity);
    }
    static bool hasBindingCurse(mc_boost::shared_ptr<ItemInstance> const &item)
    {
        return ((bool(*)(mc_boost::shared_ptr<ItemInstance> const&))0x022F5968)(item);
    }
    static bool hasVanishingCurse(mc_boost::shared_ptr<ItemInstance> const &item)
    {
        return ((bool(*)(mc_boost::shared_ptr<ItemInstance> const&))0x022F59AC)(item);
    }
    static bool hasChanneling(mc_boost::shared_ptr<ItemInstance> const &item)
    {
        return ((bool(*)(mc_boost::shared_ptr<ItemInstance> const&))0x022F59F0)(item);
    }
    static void getRandomItemWith(mc_boost::shared_ptr<ItemInstance> &result, Enchantment *enchantment, mc_boost::shared_ptr<LivingEntity> const &entity)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>&,Enchantment*,mc_boost::shared_ptr<LivingEntity> const&))0x022F5BB0)(result, enchantment, entity);
    }
    static mc_boost::shared_ptr<ItemInstance> getRandomItemWith(Enchantment *enchantment, mc_boost::shared_ptr<LivingEntity> const &entity)
    {
        mc_boost::shared_ptr<ItemInstance> result;
        ((void(*)(mc_boost::shared_ptr<ItemInstance>&,Enchantment*,mc_boost::shared_ptr<LivingEntity> const&))0x022F5BB0)(result, enchantment, entity);
        return result;
    }
    static int getEnchantmentCost(Random *random, int arg2, int arg3, mc_boost::shared_ptr<ItemInstance> const &item)
    {
        return ((int(*)(Random*,int,int,mc_boost::shared_ptr<ItemInstance> const&))0x022F6474)(random, arg2, arg3, item);
    }
    static void getAvailableEnchantmentResults(mstd::vector<Enchantment*> &result, int arg1, mc_boost::shared_ptr<ItemInstance> const &item, bool arg3)
    {
        ((void(*)(mstd::vector<Enchantment*>&,int,mc_boost::shared_ptr<ItemInstance> const&,bool))0x022F6DA0)(result, arg1, item, arg3);
    }
    static mstd::vector<Enchantment*> getAvailableEnchantmentResults(int arg1, mc_boost::shared_ptr<ItemInstance> const &item, bool arg3)
    {
        mstd::vector<Enchantment*> result;
        ((void(*)(mstd::vector<Enchantment*>&,int,mc_boost::shared_ptr<ItemInstance> const&,bool))0x022F6DA0)(result, arg1, item, arg3);
        return result;
    }
    static void filterCompatibleEnchantments(mstd::vector<EnchantmentInstance*> *arg1, EnchantmentInstance const *arg2)
    {
        ((void(*)(mstd::vector<EnchantmentInstance*>*,EnchantmentInstance const*))0x022F7224)(arg1, arg2);
    }
    static void *selectEnchantment(Random *random, mc_boost::shared_ptr<ItemInstance> const &item, int arg3, bool arg4)
    {
        return ((void*(*)(Random*,mc_boost::shared_ptr<ItemInstance> const&,int,bool))0x022F7328)(random, item, arg3, arg4);
    }
    static void enchantItem(Random *random, mc_boost::shared_ptr<ItemInstance> item, int arg3, bool arg4)
    {
        ((void(*)(Random*,mc_boost::shared_ptr<ItemInstance>,int,bool))0x022F7658)(random, item, arg3, arg4);
    }
};

} // namespace mc
