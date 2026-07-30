#pragma once

#include <vector>

#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/util/not_null_ptr.hpp>
#include <libs/mc/util/InteractionHand.hpp>

namespace mstd { template <typename T> class vector; }

namespace mc
{

class Block;
class BlockPos;
class BlockState;
class CompoundTag;
class DataFixerUpper;
class Direction;
class Enchantment;
class Entity;
class EquipmentSlot;
class Item;
class ItemFrame;
class Level;
class LivingEntity;
class Player;
class Random;
class Tag;

class ItemInstance
{
public:
    static not_null_ptr<ItemInstance> &EMPTY;

    char field_0x0[0x8]; // smart ptr
    int count;
    unsigned int popTime;
    Item *base;
    CompoundTag *tag;
    bool noItem;
    unsigned int damage;
    unsigned int field_0x20;
    char field_0x24[0x8]; // smart ptr
    char field_0x2C[0x8]; // smart ptr
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;

    void getName(const mstd::wstring &name);
    int getItemId();

    bool isEmpty()
    {
        return ((bool(*)(ItemInstance*))0x02479AC8)(this);
    }
    int getCount()
    {
        return ((int(*)(ItemInstance*))0x02479E14)(this);
    }
    void updateEmptyCacheFlag()
    {
        ((void(*)(ItemInstance*))0x02479E30)(this);
    }
    void setCount(int count)
    {
        ((void(*)(ItemInstance*,int))0x02479E6C)(this, count);
    }
    Item *getItem()
    {
        return ((Item*(*)(ItemInstance*))0x0247B718)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ItemInstance*,bool))0x0247FE50)(this, disposing);
    }
    void _init(Item *item, int count, int damage)
    {
        ((void(*)(ItemInstance*,Item*,int,int))0x02485718)(this, item, count, damage);
    }
    static ItemInstance *__ct(ItemInstance *ptr, Block *block)
    {
        return ((ItemInstance*(*)(ItemInstance*,Block*))0x02485D44)(ptr, block);
    }
    static ItemInstance *__ct(ItemInstance *ptr, Block *block, int count)
    {
        return ((ItemInstance*(*)(ItemInstance*,Block*,int))0x02485E60)(ptr, block, count);
    }
    static ItemInstance *__ct(ItemInstance *ptr, Block *block, int count, int damage)
    {
        return ((ItemInstance*(*)(ItemInstance*,Block*,int,int))0x02485FA0)(ptr, block, count, damage);
    }
    static ItemInstance *__ct(ItemInstance *ptr, Item *item)
    {
        return ((ItemInstance*(*)(ItemInstance*,Item*))0x024860B4)(ptr, item);
    }
    static ItemInstance *__ct(ItemInstance *ptr, Item *item, int count)
    {
        return ((ItemInstance*(*)(ItemInstance*,Item*,int))0x024861BC)(ptr, item, count);
    }
    static ItemInstance *__ct(ItemInstance *ptr, Item *item, int count, int damage)
    {
        return ((ItemInstance*(*)(ItemInstance*,Item*,int,int))0x024862D0)(ptr, item, count, damage);
    }
    static ItemInstance *__ct(ItemInstance *ptr, CompoundTag *tag)
    {
        return ((ItemInstance*(*)(ItemInstance*,CompoundTag*))0x024868F8)(ptr, tag);
    }
    static void addDataWalkers(DataFixerUpper *dataFixUpper)
    {
        ((void(*)(DataFixerUpper*))0x02486D78)(dataFixUpper);
    }
    void copy(not_null_ptr<ItemInstance> &result)
    {
        ((void(*)(ItemInstance*,not_null_ptr<ItemInstance>&))0x02486E20)(this, result);
    }
    not_null_ptr<ItemInstance> copy()
    {
        not_null_ptr<ItemInstance> result;
        copy(result);
        return result;
    }
    void grow(int arg1)
    {
        ((void(*)(ItemInstance*,int))0x02487294)(this, arg1);
    }
    void shrink(int arg1)
    {
        ((void(*)(ItemInstance*,int))0x024872AC)(this, arg1);
    }
    void split(int arg1)
    {
        ((void(*)(ItemInstance*,int))0x024872C0)(this, arg1);
    }
    void useOn(mc_boost::shared_ptr<Player> arg1, Level *arg2, BlockPos const &arg3, InteractionHand::EInteractionHand arg4, Direction const *arg5, float arg6, float arg7, float arg8, bool arg9)
    {
        ((void(*)(ItemInstance*,mc_boost::shared_ptr<Player>,Level*,BlockPos const&,InteractionHand::EInteractionHand,Direction const*,float,float,float,bool))0x0248752C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    float getDestroySpeed(BlockState const *arg1)
    {
        return ((float(*)(ItemInstance*,BlockState const*))0x02487A6C)(this, arg1);
    }
    void TestUse(Level *arg1, mc_boost::shared_ptr<Player> arg2, InteractionHand::EInteractionHand arg3)
    {
        ((void(*)(ItemInstance*,Level*,mc_boost::shared_ptr<Player>,InteractionHand::EInteractionHand))0x02487D3C)(this, arg1, arg2, arg3);
    }
    void use(Level *arg1, mc_boost::shared_ptr<Player> arg2, InteractionHand::EInteractionHand arg3)
    {
        ((void(*)(ItemInstance*,Level*,mc_boost::shared_ptr<Player>,InteractionHand::EInteractionHand))0x02487E64)(this, arg1, arg2, arg3);
    }
    void finishUsingItem(Level *arg1, mc_boost::shared_ptr<Player> arg2)
    {
        ((void(*)(ItemInstance*,Level*,mc_boost::shared_ptr<Player>))0x02487F94)(this, arg1, arg2);
    }
    CompoundTag *save(CompoundTag *arg1)
    {
        return ((CompoundTag*(*)(ItemInstance*,CompoundTag*))0x024884F8)(this, arg1);
    }
    int getMaxStackSize()
    {
        return ((int(*)(ItemInstance*))0x0248881C)(this);
    }
    bool hasTag()
    {
        return ((bool(*)(ItemInstance*))0x02488860)(this);
    }
    CompoundTag *getTag()
    {
        return ((CompoundTag*(*)(ItemInstance*))0x02488888)(this);
    }
    bool isDamageableItem()
    {
        return ((bool(*)(ItemInstance*))0x02488890)(this);
    }
    bool isDamaged()
    {
        return ((bool(*)(ItemInstance*))0x024889EC)(this);
    }
    bool isStackable()
    {
        return ((bool(*)(ItemInstance*))0x02488A4C)(this);
    }
    bool isStackedByData()
    {
        return ((bool(*)(ItemInstance*))0x02488AE0)(this);
    }
    void getDamageValue()
    {
        ((void(*)(ItemInstance*))0x02488B1C)(this);
    }
    int getAuxValue()
    {
        return ((int(*)(ItemInstance*))0x02488B24)(this);
    }
    void setAuxValue(int auxValue)
    {
        ((void(*)(ItemInstance*,int))0x02488B2C)(this, auxValue);
    }
    int getMaxDamage()
    {
        return ((int(*)(ItemInstance*))0x02488B40)(this);
    }
    void hurt(int damage, Random *random)
    {
        ((void(*)(ItemInstance*,int,Random*))0x02488B7C)(this, damage, random);
    }
    void hurtAndBreak(int damage, mc_boost::shared_ptr<LivingEntity> entity)
    {
        ((void(*)(ItemInstance*,int,mc_boost::shared_ptr<LivingEntity>))0x024890F8)(this, damage, entity);
    }
    void hurtEnemy(mc_boost::shared_ptr<LivingEntity> arg1, mc_boost::shared_ptr<Player> arg2)
    {
        ((void(*)(ItemInstance*,mc_boost::shared_ptr<LivingEntity>,mc_boost::shared_ptr<Player>))0x02489720)(this, arg1, arg2);
    }
    void mineBlock(Level *arg1, BlockState const *arg2, BlockPos const &arg3, mc_boost::shared_ptr<Player> arg4)
    {
        ((void(*)(ItemInstance*,Level*,BlockState const*,BlockPos const&,mc_boost::shared_ptr<Player>))0x02489B20)(this, arg1, arg2, arg3, arg4);
    }
    bool canDestroySpecial(BlockState const *arg1)
    {
        return ((bool(*)(ItemInstance*,BlockState const*))0x02489E80)(this, arg1);
    }
    void interactEnemy(mc_boost::shared_ptr<Player> arg1, mc_boost::shared_ptr<LivingEntity> arg2, InteractionHand::EInteractionHand arg3)
    {
        ((void(*)(ItemInstance*,mc_boost::shared_ptr<Player>,mc_boost::shared_ptr<LivingEntity>,InteractionHand::EInteractionHand))0x02489ECC)(this, arg1, arg2, arg3);
    }
    ItemInstance *copy_not_shared()
    {
        return ((ItemInstance*(*)(ItemInstance*))0x0248A2DC)(this);
    }
    static bool tagMatches(not_null_ptr<ItemInstance> const &arg1, not_null_ptr<ItemInstance> const &arg2)
    {
        return ((bool(*)(not_null_ptr<ItemInstance> const&,not_null_ptr<ItemInstance> const&))0x0248A350)(arg1, arg2);
    }
    bool matches(not_null_ptr<ItemInstance> const &arg1, bool arg2)
    {
        return ((bool(*)(ItemInstance*,not_null_ptr<ItemInstance> const&,bool))0x0248A5CC)(this, arg1, arg2);
    }
    static bool matches(not_null_ptr<ItemInstance> const &arg1, not_null_ptr<ItemInstance> const &arg2, bool arg3)
    {
        return ((bool(*)(not_null_ptr<ItemInstance> const&,not_null_ptr<ItemInstance> const&,bool))0x0248A7A8)(arg1, arg2, arg3);
    }
    bool sameItem(not_null_ptr<ItemInstance> const &arg1)
    {
        return ((bool(*)(ItemInstance*,not_null_ptr<ItemInstance> const&))0x0248A994)(this, arg1);
    }
    static bool isSame(not_null_ptr<ItemInstance> const &arg1, not_null_ptr<ItemInstance> const &arg2)
    {
        return ((bool(*)(not_null_ptr<ItemInstance> const&,not_null_ptr<ItemInstance> const&))0x0248AA9C)(arg1, arg2);
    }
    bool sameItemIgnoreDurability(not_null_ptr<ItemInstance> const &arg1)
    {
        return ((bool(*)(ItemInstance*,not_null_ptr<ItemInstance> const&))0x0248ABE4)(this, arg1);
    }
    static bool isSameIgnoreDurability(not_null_ptr<ItemInstance> const &arg1, not_null_ptr<ItemInstance> const &arg2)
    {
        return ((bool(*)(not_null_ptr<ItemInstance> const&,not_null_ptr<ItemInstance> const&))0x0248ACF4)(arg1, arg2);
    }
    bool sameItemWithTags(not_null_ptr<ItemInstance> const &arg1, mstd::vector<mstd::wstring> *arg2 = nullptr)
    {
        return ((bool(*)(ItemInstance*,not_null_ptr<ItemInstance> const&,mstd::vector<mstd::wstring>*))0x0248AE3C)(this, arg1, arg2);
    }
    bool sameItem_not_shared(ItemInstance *arg1)
    {
        return ((bool(*)(ItemInstance*,ItemInstance*))0x0248B008)(this, arg1);
    }
    int getUseDescriptionId()
    {
        return ((int(*)(ItemInstance*))0x0248B088)(this);
    }
    void getDescriptionId(int descriptionId)
    {
        ((void(*)(ItemInstance*,int))0x0248B330)(this, descriptionId);
    }
    void toString()
    {
        ((void(*)(ItemInstance*))0x0248B6E4)(this);
    }
    void inventoryTick(Level *arg1, mc_boost::shared_ptr<Entity> arg2, int arg3, bool arg4)
    {
        ((void(*)(ItemInstance*,Level*,mc_boost::shared_ptr<Entity>,int,bool))0x0248BA60)(this, arg1, arg2, arg3, arg4);
    }
    void onCraftedBy(Level *arg1, mc_boost::shared_ptr<Player> arg2, int arg3)
    {
        ((void(*)(ItemInstance*,Level*,mc_boost::shared_ptr<Player>,int))0x0248BDCC)(this, arg1, arg2, arg3);
    }
    int getUseDuration()
    {
        return ((int(*)(ItemInstance*))0x0248D7D8)(this);
    }
    int getUseAnimation()
    {
        return ((int(*)(ItemInstance*))0x0248DA80)(this);
    }
    void releaseUsing(Level *arg1, mc_boost::shared_ptr<LivingEntity> arg2, int arg3)
    {
        ((void(*)(ItemInstance*,Level*,mc_boost::shared_ptr<LivingEntity>,int))0x0248DD28)(this, arg1, arg2, arg3);
    }
    void setTag(CompoundTag *tag)
    {
        ((void(*)(ItemInstance*,CompoundTag*))0x0248E080)(this, tag);
    }
    void addTagElement(mstd::wstring &arg1, Tag *arg2)
    {
        ((void(*)(ItemInstance*,std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>,Tag*))0x0248E0D8)(this, arg1, arg2);
    }
    void getOrCreateTagElement(const mstd::wstring &arg1)
    {
        ((void(*)(ItemInstance*,const mstd::wstring&))0x0248E20C)(this, arg1);
    }
    void getTagElement(const mstd::wstring &arg1)
    {
        ((void(*)(ItemInstance*,const mstd::wstring&))0x0248E348)(this, arg1);
    }
    void getEnchantmentTags()
    {
        ((void(*)(ItemInstance*))0x0248E3DC)(this);
    }
    void wasCreatedByRestrictedPlayer()
    {
        ((void(*)(ItemInstance*))0x0248E580)(this);
    }
    void getHoverNameUnfiltered()
    {
        ((void(*)(ItemInstance*))0x0248E704)(this);
    }
    void getHoverName(mstd::wstring &name)
    {
        ((void(*)(ItemInstance*, mstd::wstring&))0x0248ED38)(this, name);
    }
    void setTranslatableName(int arg1)
    {
        ((void(*)(ItemInstance*,int))0x0248F584)(this, arg1);
    }
    void setHoverName(const mstd::wstring &arg1)
    {
        ((void(*)(ItemInstance*,void*,const mstd::wstring&))0x0248F904)(this, nullptr, arg1);
    }
    void setCensorshipInfo(const mstd::wstring &arg1, bool arg2)
    {
        ((void(*)(ItemInstance*,const mstd::wstring&,bool))0x0248FC80)(this, arg1, arg2);
    }
    void getOwnerUUID()
    {
        ((void(*)(ItemInstance*))0x024901A0)(this);
    }
    void wasCreatedOnHost()
    {
        ((void(*)(ItemInstance*))0x0249039C)(this);
    }
    void resetHoverName()
    {
        ((void(*)(ItemInstance*))0x02490528)(this);
    }
    bool hasCustomHoverName()
    {
        return ((bool(*)(ItemInstance*))0x024907E8)(this);
    }
    void getAttributeModifiers(EquipmentSlot const *arg1)
    {
        ((void(*)(ItemInstance*,EquipmentSlot const*))0x02491894)(this, arg1);
    }
    void getTooltipLines(mc_boost::shared_ptr<Player> arg1, bool arg2)
    {
        ((void(*)(ItemInstance*,mc_boost::shared_ptr<Player>,bool))0x02492B30)(this, arg1, arg2);
    }
    void getHoverTextOnly(mc_boost::shared_ptr<Player> arg1, bool arg2)
    {
        ((void(*)(ItemInstance*,mc_boost::shared_ptr<Player>,bool))0x02495008)(this, arg1, arg2);
    }
    bool hasFoil()
    {
        return ((bool(*)(ItemInstance*))0x0249565C)(this);
    }
    void getRarity()
    {
        ((void(*)(ItemInstance*))0x02495904)(this);
    }
    bool isEnchanted()
    {
        return ((bool(*)(ItemInstance*))0x02495BAC)(this);
    }
    bool isEnchantable()
    {
        return ((bool(*)(ItemInstance*))0x02495D60)(this);
    }
    void enchant(Enchantment *arg1, int arg2)
    {
        ((void(*)(ItemInstance*,Enchantment*,int))0x02496058)(this, arg1, arg2);
    }
    void mayBePlacedInAdventureMode()
    {
        ((void(*)(ItemInstance*))0x02496464)(this);
    }
    bool isFramed()
    {
        return ((bool(*)(ItemInstance*))0x024964A0)(this);
    }
    void setFramed(mc_boost::shared_ptr<ItemFrame> arg1)
    {
        ((void(*)(ItemInstance*,mc_boost::shared_ptr<ItemFrame>))0x024964CC)(this, arg1);
    }
    void getFrame()
    {
        ((void(*)(ItemInstance*))0x02496610)(this);
    }
    void getBaseRepairCost()
    {
        ((void(*)(ItemInstance*))0x02496700)(this);
    }
    void setRepairCost(int arg1)
    {
        ((void(*)(ItemInstance*,int))0x024968A8)(this, arg1);
    }
    bool hasAdventureModeBreakTagForBlock(Block *arg1)
    {
        return ((bool(*)(ItemInstance*,Block*))0x024969B4)(this, arg1);
    }
    bool hasAdventureModePlaceTagForBlock(Block *arg1)
    {
        return ((bool(*)(ItemInstance*,Block*))0x02496AB4)(this, arg1);
    }
    unsigned int getPopTime()
    {
        return ((unsigned int(*)(ItemInstance*))0x02496B4C)(this);
    }
    void setPopTime(int arg1)
    {
        ((void(*)(ItemInstance*,int))0x02496B54)(this, arg1);
    }
    void set4JData(int arg1)
    {
        ((void(*)(ItemInstance*,int))0x02496BD8)(this, arg1);
    }
    void get4JData()
    {
        ((void(*)(ItemInstance*))0x02496E34)(this);
    }
    bool hasPotionStrengthBar()
    {
        return ((bool(*)(ItemInstance*))0x02496FC4)(this);
    }
    void GetPotionStrength()
    {
        ((void(*)(ItemInstance*))0x02496FF4)(this);
    }
    static ItemInstance *__ct(ItemInstance *ptr, ItemInstance const &arg2)
    {
        return ((ItemInstance*(*)(ItemInstance*,ItemInstance const&))0x02A331BC)(ptr, arg2);
    }
    ItemInstance &operator=(ItemInstance const &arg1)
    {
        return ((ItemInstance&(*)(ItemInstance*,ItemInstance const&))0x02E56B14)(this, arg1);
    }
};
MC_CHECK_SIZE(ItemInstance, 0x44);
    
} // namespace mc
