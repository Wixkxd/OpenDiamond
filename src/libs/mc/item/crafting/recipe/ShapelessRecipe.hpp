#pragma once

#include "Recipe.hpp"

namespace mstd { template <typename T> class vector; }

namespace mc
{

class ShapelessRecipe : public Recipe
{
public:
    _eGroupType groupType;
    ItemInstance *resultItem;
    unsigned int field_0x1C;

    static ShapelessRecipe *__ct(ShapelessRecipe *ptr, ItemInstance *arg2, mstd::vector<ItemInstance*> *arg3, _eGroupType arg4)
    {
        return ((ShapelessRecipe*(*)(ShapelessRecipe*,ItemInstance*,mstd::vector<ItemInstance*>*,_eGroupType))0x028B9100)(ptr, arg2, arg3, arg4);
    }
    ItemInstance *getResultItem()
    {
        return ((unsigned int(*)(ShapelessRecipe*))0x028B91D0)(this);
    }
    ItemInstance *getIngredientItem(int x, int y)
    {
        return ((ItemInstance*(*)(ShapelessRecipe*,int,int))0x028B91D8)(this, x, y);
    }
    void getRemainingItems(NonNullList<mc_boost::shared_ptr<ItemInstance>> &result, mc_boost::shared_ptr<CraftingContainer> container)
    {
        ((void(*)(ShapelessRecipe*,NonNullList<mc_boost::shared_ptr<ItemInstance>>&,mc_boost::shared_ptr<CraftingContainer>))0x028B91E4)(this, result, container);
    }
    _eGroupType getGroup()
    {
        return ((_eGroupType(*)(ShapelessRecipe*))0x028B9980)(this);
    }
    bool matches(mc_boost::shared_ptr<CraftingContainer> container, Level *level)
    {
        return ((bool(*)(ShapelessRecipe*,mc_boost::shared_ptr<CraftingContainer>,Level*))0x028B9D28)(this, container, level);
    }
    void assemble(mc_boost::shared_ptr<mc::ItemInstance> &result, mc_boost::shared_ptr<CraftingContainer> container)
    {
        ((void(*)(ShapelessRecipe*,mc_boost::shared_ptr<mc::ItemInstance>&,mc_boost::shared_ptr<CraftingContainer>))0x028BA19C)(this, result, container);
    }
    size_t size()
    {
        return ((size_t(*)(ShapelessRecipe*))0x028BA1B0)(this);
    }
    bool recipeRequires(int arg1)
    {
        return ((bool(*)(ShapelessRecipe*,int))0x028BA3D4)(this, arg1);
    }
    void recipeRequires(Recipe::INGREDIENTS_REQUIRED *arg1)
    {
        ((void(*)(ShapelessRecipe*,Recipe::INGREDIENTS_REQUIRED*))0x028BA4C8)(this, arg1);
    }
    void generateExpectedCraftSlots()
    {
        ((void(*)(ShapelessRecipe*))0x028BAC44)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ShapelessRecipe*,bool))0x028D0E68)(this, disposing);
    }
};
MC_CHECK_SIZE(ShapelessRecipe, 0x20);

} // namespace mc
