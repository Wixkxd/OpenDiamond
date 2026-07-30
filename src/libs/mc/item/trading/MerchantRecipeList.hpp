#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/vector.hpp>

namespace mc
{

class CompoundTag;
class DataInputStream;
class DataOutputStream;
class ItemInstance;
class MerchantRecipe;

class MerchantRecipeList : public mstd::vector<MerchantRecipe*>
{
public:
    static MerchantRecipeList *__ct(MerchantRecipeList *ptr)
    {
        return ((MerchantRecipeList*(*)(MerchantRecipeList*))0x0261EC5C)(ptr);
    }
    void load(CompoundTag *arg1)
    {
        ((void(*)(MerchantRecipeList*,CompoundTag*))0x0261F260)(this, arg1);
    }
    static MerchantRecipeList *__ct(MerchantRecipeList *ptr, CompoundTag *arg2)
    {
        return ((MerchantRecipeList*(*)(MerchantRecipeList*,CompoundTag*))0x0261F3CC)(ptr, arg2);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(MerchantRecipeList*,bool))0x0261F4A8)(this, disposing);
    }
    bool isRequiredItem(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        return ((bool(*)(MerchantRecipeList*,mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<ItemInstance>))0x0261F870)(this, arg1, arg2);
    }
    MerchantRecipe *getRecipeFor(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<ItemInstance> arg2, int arg3)
    {
        return ((MerchantRecipe*(*)(MerchantRecipeList*,mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<ItemInstance>,int))0x0261F888)(this, arg1, arg2, arg3);
    }
    void addIfNewOrBetter(MerchantRecipe *arg1)
    {
        ((void(*)(MerchantRecipeList*,MerchantRecipe*))0x026205BC)(this, arg1);
    }
    void getMatchingRecipeFor(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<ItemInstance> arg2, mc_boost::shared_ptr<ItemInstance> arg3)
    {
        ((void(*)(MerchantRecipeList*,mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<ItemInstance>))0x02620894)(this, arg1, arg2, arg3);
    }
    void writeToStream(DataOutputStream *arg1)
    {
        ((void(*)(MerchantRecipeList*,DataOutputStream*))0x02620FE8)(this, arg1);
    }
    void push_back(MerchantRecipe *arg1)
    {
        ((void(*)(MerchantRecipeList*,MerchantRecipe*))0x026214A8)(this, arg1);
    }
    static void createFromStream(DataInputStream *arg1)
    {
        ((void(*)(DataInputStream*))0x026214DC)(arg1);
    }
    void createTag()
    {
        ((void(*)(MerchantRecipeList*))0x02621B8C)(this);
    }
    MerchantRecipe *at(unsigned int index)
    {
        return ((MerchantRecipe*(*)(MerchantRecipeList*,unsigned int))0x02621D2C)(this, index);
    }
    MerchantRecipe *begin()
    {
        return ((MerchantRecipe*(*)(MerchantRecipeList*))0x02621D5C)(this);
    }
    MerchantRecipe *end()
    {
        return ((MerchantRecipe*(*)(MerchantRecipeList*))0x02621D64)(this);
    }
    size_t size()
    {
        return ((size_t(*)(MerchantRecipeList*))0x02621D6C)(this);
    }
    bool empty()
    {
        return ((bool(*)(MerchantRecipeList*))0x02621D8C)(this);
    }
};
MC_CHECK_SIZE(MerchantRecipeList, 0x10);

} // namespace mc
