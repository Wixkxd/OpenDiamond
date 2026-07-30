#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mc
{

class ItemInstance;
class CompoundTag;
class Item;
class Block;

class MerchantRecipe
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    int uses;
    int maxUses;
    unsigned int field_0x20;

    void _init(not_null_ptr<ItemInstance> arg1, not_null_ptr<ItemInstance> arg2, not_null_ptr<ItemInstance> arg3)
    {
        ((void(*)(MerchantRecipe*,not_null_ptr<ItemInstance>,not_null_ptr<ItemInstance>,not_null_ptr<ItemInstance>))0x0261B3C8)(this, arg1, arg2, arg3);
    }
    void load(CompoundTag *arg1)
    {
        ((void(*)(MerchantRecipe*,CompoundTag*))0x0261B6A4)(this, arg1);
    }
    static MerchantRecipe *__ct(MerchantRecipe *ptr, CompoundTag *arg2)
    {
        return ((MerchantRecipe*(*)(MerchantRecipe*,CompoundTag*))0x0261C910)(ptr, arg2);
    }
    static MerchantRecipe *__ct(MerchantRecipe *ptr, not_null_ptr<ItemInstance> arg2, not_null_ptr<ItemInstance> arg3, not_null_ptr<ItemInstance> arg4, int arg5, int arg6)
    {
        return ((MerchantRecipe*(*)(MerchantRecipe*,not_null_ptr<ItemInstance>,not_null_ptr<ItemInstance>,not_null_ptr<ItemInstance>,int,int))0x0261CAF4)(ptr, arg2, arg3, arg4, arg5, arg6);
    }
    static MerchantRecipe *__ct(MerchantRecipe *ptr, not_null_ptr<ItemInstance> arg2, not_null_ptr<ItemInstance> arg3)
    {
        return ((MerchantRecipe*(*)(MerchantRecipe*,not_null_ptr<ItemInstance>,not_null_ptr<ItemInstance>))0x0261CE14)(ptr, arg2, arg3);
    }
    static MerchantRecipe *__ct(MerchantRecipe *ptr, not_null_ptr<ItemInstance> arg2, Item *arg3)
    {
        return ((MerchantRecipe*(*)(MerchantRecipe*,not_null_ptr<ItemInstance>,Item*))0x0261D13C)(ptr, arg2, arg3);
    }
    static MerchantRecipe *__ct(MerchantRecipe *ptr, not_null_ptr<ItemInstance> arg2, Block *arg3)
    {
        return ((MerchantRecipe*(*)(MerchantRecipe*,not_null_ptr<ItemInstance>,Block*))0x0261D6E0)(ptr, arg2, arg3);
    }
    void getBuyAItem(not_null_ptr<ItemInstance> &result)
    {
        ((void(*)(MerchantRecipe*,not_null_ptr<ItemInstance>&))0x0261DC84)(this, result);
    }
    not_null_ptr<ItemInstance> getBuyAItem()
    {
        not_null_ptr<ItemInstance> result;
        getBuyAItem(result);
        return result;
    }
    void getBuyBItem(not_null_ptr<ItemInstance> &result)
    {
        ((void(*)(MerchantRecipe*,not_null_ptr<ItemInstance>&))0x0261DD44)(this, result);
    }
    not_null_ptr<ItemInstance> getBuyBItem()
    {
        not_null_ptr<ItemInstance> result;
        getBuyBItem(result);
        return result;
    }
    bool hasSecondaryBuyItem()
    {
        return ((bool(*)(MerchantRecipe*))0x0261DE04)(this);
    }
    void getSellItem(not_null_ptr<ItemInstance> &result)
    {
        ((void(*)(MerchantRecipe*,not_null_ptr<ItemInstance>&))0x0261DE80)(this, result);
    }
    not_null_ptr<ItemInstance> getSellItem()
    {
        not_null_ptr<ItemInstance> result;
        getSellItem(result);
        return result;
    }
    bool isSame(MerchantRecipe *arg1)
    {
        return ((bool(*)(MerchantRecipe*,MerchantRecipe*))0x0261DF40)(this, arg1);
    }
    bool isSameSameButBetter(MerchantRecipe *arg1)
    {
        return ((bool(*)(MerchantRecipe*,MerchantRecipe*))0x0261E284)(this, arg1);
    }
    int getUses()
    {
        return ((int(*)(MerchantRecipe*))0x0261E454)(this);
    }
    int getMaxUses()
    {
        return ((int(*)(MerchantRecipe*))0x0261E45C)(this);
    }
    void increaseUses()
    {
        ((void(*)(MerchantRecipe*))0x0261E464)(this);
    }
    void increaseMaxUses(int arg1)
    {
        ((void(*)(MerchantRecipe*,int))0x0261E474)(this, arg1);
    }
    bool isDeprecated()
    {
        return ((bool(*)(MerchantRecipe*))0x0261E484)(this);
    }
    void enforceDeprecated()
    {
        ((void(*)(MerchantRecipe*))0x0261E524)(this);
    }
    bool shouldRewardExp()
    {
        return ((bool(*)(MerchantRecipe*))0x0261E530)(this);
    }
    void createTag()
    {
        ((void(*)(MerchantRecipe*))0x0261E538)(this);
    }
};
MC_CHECK_SIZE(MerchantRecipe, 0x24);

} // namespace mc
