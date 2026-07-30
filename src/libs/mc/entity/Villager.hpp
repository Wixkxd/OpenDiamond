#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/ghs/VTable.hpp>

#include "AgableMob.hpp"

namespace mc
{

class Random;
class Item;
class ItemInstance;
class Merchant;
class MerchantRecipeList;
class Level;
class Player;
class DifficultyInstance;
class MobGroupData;
class DamageSource;
class EntityTooltipDataHolder;
class DataFixerUpper;
class CompoundTag;
class LivingEntity;
class ParticleType;
class MerchantRecipe;
class LightningBolt;
class ItemEntity;
class AgeableMob;

class Villager : public AgableMob
{
public:
    class PriceRange
    {
    public:
        PriceRange()
        {
            ((void(*)(PriceRange*))0x02A70008)(this);
        }
        PriceRange(int arg1, int arg2)
        {
            ((void(*)(PriceRange*,int,int))0x02A700EC)(this, arg1, arg2);
        }
        void getValue(Random *arg1)
        {
            ((void(*)(PriceRange*,Random*))0x02A7CDB8)(this, arg1);
        }
    };
    class EmeraldForItems
    {
    public:
        EmeraldForItems(Item *arg1, Villager::PriceRange arg2)
        {
            ((void(*)(EmeraldForItems*,Item*,Villager::PriceRange))0x02A70054)(this, arg1, arg2);
        }
        void addMerchantRecipe(mc_boost::shared_ptr<Merchant> arg1, MerchantRecipeList *arg2, Random *arg3)
        {
            ((void(*)(EmeraldForItems*,mc_boost::shared_ptr<Merchant>,MerchantRecipeList*,Random*))0x02A7CE24)(this, arg1, arg2, arg3);
        }
    };
    class ItemForEmeralds
    {
    public:
        ItemForEmeralds(Item *arg1, Villager::PriceRange const &arg2)
        {
            ((void(*)(ItemForEmeralds*,Item*,Villager::PriceRange const&))0x02A7014C)(this, arg1, arg2);
        }
        ItemForEmeralds(ItemInstance const &arg1, Villager::PriceRange const &arg2)
        {
            ((void(*)(ItemForEmeralds*,ItemInstance const&,Villager::PriceRange const&))0x02A714D8)(this, arg1, arg2);
        }
        void addMerchantRecipe(mc_boost::shared_ptr<Merchant> arg1, MerchantRecipeList *arg2, Random *arg3)
        {
            ((void(*)(ItemForEmeralds*,mc_boost::shared_ptr<Merchant>,MerchantRecipeList*,Random*))0x02A7D1F0)(this, arg1, arg2, arg3);
        }
    };
    class ItemAndEmeraldToItem
    {
    public:
        ItemAndEmeraldToItem(Item *arg1, Villager::PriceRange const &arg2, Item *arg3, Villager::PriceRange const &arg4)
        {
            ((void(*)(ItemAndEmeraldToItem*,Item*,Villager::PriceRange const&,Item*,Villager::PriceRange const&))0x02A7134C)(this, arg1, arg2, arg3, arg4);
        }
        void addMerchantRecipe(mc_boost::shared_ptr<Merchant> arg1, MerchantRecipeList *arg2, Random *arg3)
        {
            ((void(*)(ItemAndEmeraldToItem*,mc_boost::shared_ptr<Merchant>,MerchantRecipeList*,Random*))0x02A805AC)(this, arg1, arg2, arg3);
        }
    };
    class EnchantedItemForEmeralds
    {
    public:
        EnchantedItemForEmeralds(Item *arg1, Villager::PriceRange const &arg2)
        {
            ((void(*)(EnchantedItemForEmeralds*,Item*,Villager::PriceRange const&))0x02A7142C)(this, arg1, arg2);
        }
        void addMerchantRecipe(mc_boost::shared_ptr<Merchant> arg1, MerchantRecipeList *arg2, Random *arg3)
        {
            ((void(*)(EnchantedItemForEmeralds*,mc_boost::shared_ptr<Merchant>,MerchantRecipeList*,Random*))0x02A7E5BC)(this, arg1, arg2, arg3);
        }
    };
    class EnchantBookForEmeralds
    {
    public:
        EnchantBookForEmeralds()
        {
            ((void(*)(EnchantBookForEmeralds*))0x02A72154)(this);
        }
        void addMerchantRecipe(mc_boost::shared_ptr<Merchant> arg1, MerchantRecipeList *arg2, Random *arg3)
        {
            ((void(*)(EnchantBookForEmeralds*,mc_boost::shared_ptr<Merchant>,MerchantRecipeList*,Random*))0x02A7F084)(this, arg1, arg2, arg3);
        }
    };
    class TreasureMapForEmeralds
    {
    public:
        TreasureMapForEmeralds(Villager::PriceRange const &arg1, const mstd::wstring &arg2, MC_UNDEFINED_TYPE(MapDecoration::TYPE) const *arg3)
        {
            ((void(*)(TreasureMapForEmeralds*,Villager::PriceRange const&,const mstd::wstring&,MC_UNDEFINED_TYPE(MapDecoration::TYPE) const*))0x02A721A0)(this, arg1, arg2, arg3);
        }
        void addMerchantRecipe(mc_boost::shared_ptr<Merchant> arg1, MerchantRecipeList *arg2, Random *arg3)
        {
            ((void(*)(TreasureMapForEmeralds*,mc_boost::shared_ptr<Merchant>,MerchantRecipeList*,Random*))0x02A7F984)(this, arg1, arg2, arg3);
        }
    };
    
    unsigned int field_0x748; // 多分vtableGhs*
    unsigned int field_0x74C;
    unsigned int field_0x750;
    unsigned int field_0x754; // shared_ptr<?>
    unsigned int field_0x758;
    unsigned int field_0x75C; // shared_ptr<?>
    unsigned int field_0x760;
    MerchantRecipeList *merchantRecipeList;
    unsigned int field_0x768;
    unsigned int field_0x76C;
    unsigned int field_0x770;
    unsigned int field_0x774;
    unsigned int field_0x778;
    unsigned int field_0x77C;
    unsigned int field_0x780;
    unsigned int field_0x784;
    unsigned int field_0x788;
    unsigned int field_0x78C;
    unsigned int field_0x790;
    unsigned int field_0x794;
    unsigned int field_0x798;
    unsigned int field_0x79C;

    static Villager *__ct(void *ptr, Level *arg1)
    {
        return ((Villager*(*)(void*,Level*))0x02A4B90C)(ptr, arg1);
    }
    static void create(Level *arg1)
    {
        ((void(*)(Level*))0x023E68A0)(arg1);
    }
    void getProfession()
    {
        ((void(*)(Villager*))0x02A1BCB8)(this);
    }
    void getCareer()
    {
        ((void(*)(Villager*))0x02A1BD60)(this);
    }
    void getDisplayName()
    {
        ((void(*)(Villager*))0x02A1BDE0)(this);
    }
    void setTrading(int arg1)
    {
        ((void(*)(Villager*,int))0x02A1C34C)(this, arg1);
    }
    void setTradingPlayer(mc_boost::shared_ptr<Player> const &arg1)
    {
        ((void(*)(Villager*,mc_boost::shared_ptr<Player> const&))0x02A1C3DC)(this, arg1);
    }
    void getTradingPlayer()
    {
        ((void(*)(Villager*))0x02A1C5D0)(this);
    }
    void setCareer(int arg1)
    {
        ((void(*)(Villager*,int))0x02A1C678)(this, arg1);
    }
    void increaseMerchantCareer()
    {
        ((void(*)(Villager*))0x02A1C708)(this);
    }
    void getOffers(mc_boost::shared_ptr<Player> const &arg1)
    {
        ((void(*)(Villager*,mc_boost::shared_ptr<Player> const&))0x02A1CB5C)(this, arg1);
    }
    void overrideOffers(MerchantRecipeList *arg1)
    {
        ((void(*)(Villager*,MerchantRecipeList*))0x02A1CBBC)(this, arg1);
    }
    void notifyTrade(MerchantRecipe *arg1)
    {
        ((void(*)(Villager*,MerchantRecipe*))0x02A1CBD4)(this, arg1);
    }
    void notifyTradeUpdated(mc_boost::shared_ptr<ItemInstance> const &arg1)
    {
        ((void(*)(Villager*,mc_boost::shared_ptr<ItemInstance> const&))0x02A1D530)(this, arg1);
    }
    bool isAvailableToTrade()
    {
        return ((bool(*)(Villager*))0x02A1D6F8)(this);
    }
    void getLevel()
    {
        ((void(*)(Villager*))0x02A1D71C)(this);
    }
    void getPosition()
    {
        ((void(*)(Villager*))0x02A1D738)(this);
    }
    void setProfession(int arg1)
    {
        ((void(*)(Villager*,int))0x02A4B554)(this, arg1);
    }
    void _init(int arg1)
    {
        ((void(*)(Villager*,int))0x02A4B5E4)(this, arg1);
    }
    void finalizeMobSpawn(DifficultyInstance const &arg1, MobGroupData *arg2, bool arg3, const mstd::wstring &arg4)
    {
        ((void(*)(Villager*,DifficultyInstance const&,MobGroupData*,bool,const mstd::wstring&))0x02A4BA24)(this, arg1, arg2, arg3, arg4);
    }
    void setRewardPlayersInVillage()
    {
        ((void(*)(Villager*))0x02A4BB60)(this);
    }
    void countFood(int arg1)
    {
        ((void(*)(Villager*,int))0x02A4E61C)(this, arg1);
    }
    bool hasExcessFood()
    {
        return ((bool(*)(Villager*))0x02A4EC28)(this);
    }
    void wantsMoreFood()
    {
        ((void(*)(Villager*))0x02A4EC3C)(this);
    }
    void getInventory()
    {
        ((void(*)(Villager*))0x02A4F14C)(this);
    }
    static void staticCtor()
    {
        ((void(*)())0x02A72274)();
    }
    void loadPersonalAiGoals()
    {
        ((void(*)(Villager*))0x02A75E84)(this);
    }
    void grewUp()
    {
        ((void(*)(Villager*))0x02A75F84)(this);
    }
    void registerAttributes()
    {
        ((void(*)(Villager*))0x02A76018)(this);
    }
    void registerGoals()
    {
        ((void(*)(Villager*))0x02A76084)(this);
    }
    bool isTrading()
    {
        return ((bool(*)(Villager*))0x02A765BC)(this);
    }
    void customServerAiStep()
    {
        ((void(*)(Villager*))0x02A766CC)(this);
    }
    void mobInteract(mc_boost::shared_ptr<Player> const &arg1, InteractionHand::EInteractionHand arg2)
    {
        ((void(*)(Villager*,mc_boost::shared_ptr<Player> const&,InteractionHand::EInteractionHand))0x02A7726C)(this, arg1, arg2);
    }
    void hurt(DamageSource const *arg1, float arg2)
    {
        ((void(*)(Villager*,DamageSource const*,float))0x02A77EA8)(this, arg1, arg2);
    }
    void GetInteractTooltip(EntityTooltipDataHolder const &arg1)
    {
        ((void(*)(Villager*,EntityTooltipDataHolder const&))0x02A785F0)(this, arg1);
    }
    void HideUseTooltips()
    {
        ((void(*)(Villager*))0x02A788B8)(this);
    }
    void defineSynchedData()
    {
        ((void(*)(Villager*))0x02A788F0)(this);
    }
    static void addDataWalkers(DataFixerUpper *arg1)
    {
        ((void(*)(DataFixerUpper*))0x02A78A30)(arg1);
    }
    void addAdditonalSaveData(CompoundTag *arg1)
    {
        ((void(*)(Villager*,CompoundTag*))0x02A78B9C)(this, arg1);
    }
    void readAdditionalSaveData(CompoundTag *arg1)
    {
        ((void(*)(Villager*,CompoundTag*))0x02A79210)(this, arg1);
    }
    void removeWhenFarAway()
    {
        ((void(*)(Villager*))0x02A79CA8)(this);
    }
    void getAmbientSound()
    {
        ((void(*)(Villager*))0x02A79CB0)(this);
    }
    void getHurtSound(DamageSource const *arg1)
    {
        ((void(*)(Villager*,DamageSource const*))0x02A79D04)(this, arg1);
    }
    void getDeathSound()
    {
        ((void(*)(Villager*))0x02A79D10)(this);
    }
    void getTrading()
    {
        ((void(*)(Villager*))0x02A79D1C)(this);
    }
    bool isInLove()
    {
        return ((bool(*)(Villager*))0x02A79D9C)(this);
    }
    void setInLove(bool arg1)
    {
        ((void(*)(Villager*,bool))0x02A79DA4)(this, arg1);
    }
    void setChasing(bool arg1)
    {
        ((void(*)(Villager*,bool))0x02A79DAC)(this, arg1);
    }
    bool isChasing()
    {
        return ((bool(*)(Villager*))0x02A79DB4)(this);
    }
    void setLastHurtByMob(mc_boost::shared_ptr<LivingEntity> arg1)
    {
        ((void(*)(Villager*,mc_boost::shared_ptr<LivingEntity>))0x02A79DBC)(this, arg1);
    }
    void die(DamageSource const *arg1)
    {
        ((void(*)(Villager*,DamageSource const*))0x02A7A380)(this, arg1);
    }
    bool hasEnoughFoodToBreed()
    {
        return ((bool(*)(Villager*))0x02A7A98C)(this);
    }
    bool isWillingToBreed(bool arg1)
    {
        return ((bool(*)(Villager*,bool))0x02A7A9A0)(this, arg1);
    }
    void setWillingToBreed(bool arg1)
    {
        ((void(*)(Villager*,bool))0x02A7B098)(this, arg1);
    }
    void getDefaultLootTable()
    {
        ((void(*)(Villager*))0x02A7B0A0)(this);
    }
    void getEyeHeight()
    {
        ((void(*)(Villager*))0x02A7B0AC)(this);
    }
    void addParticlesAroundSelf(ParticleType const *arg1)
    {
        ((void(*)(Villager*,ParticleType const*))0x02A7B100)(this, arg1);
    }
    void handleEntityEvent(unsigned char arg1, int arg2)
    {
        ((void(*)(Villager*,unsigned char,int))0x02A7B57C)(this, arg1, arg2);
    }
    void finalizeMobSpawn(DifficultyInstance const &arg1, MobGroupData *arg2, const mstd::wstring &arg3)
    {
        ((void(*)(Villager*,DifficultyInstance const&,MobGroupData*,const mstd::wstring&))0x02A7B600)(this, arg1, arg2, arg3);
    }
    void getBreedOffspring(mc_boost::shared_ptr<AgeableMob> arg1)
    {
        ((void(*)(Villager*,mc_boost::shared_ptr<AgeableMob>))0x02A7B618)(this, arg1);
    }
    bool canBeLeashed(mc_boost::shared_ptr<Player> const &arg1)
    {
        return ((bool(*)(Villager*,mc_boost::shared_ptr<Player> const&))0x02A7BBE4)(this, arg1);
    }
    void thunderHit(LightningBolt const *arg1)
    {
        ((void(*)(Villager*,LightningBolt const*))0x02A7BBEC)(this, arg1);
    }
    void wantsItem(Item *arg1)
    {
        ((void(*)(Villager*,Item*))0x02A7C468)(this, arg1);
    }
    void pickUpItem(mc_boost::shared_ptr<ItemEntity> arg1)
    {
        ((void(*)(Villager*,mc_boost::shared_ptr<ItemEntity>))0x02A7C4E8)(this, arg1);
    }
    bool hasFarmSeeds()
    {
        return ((bool(*)(Villager*))0x02A7C8D8)(this);
    }
    void setSlot(int arg1, mc_boost::shared_ptr<ItemInstance> const &arg2)
    {
        ((void(*)(Villager*,int,mc_boost::shared_ptr<ItemInstance> const&))0x02A7CC44)(this, arg1, arg2);
    }
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x02ACF760)();
    }
};
MC_CHECK_SIZE(Villager, 0x7A0);

} // namespace mc
