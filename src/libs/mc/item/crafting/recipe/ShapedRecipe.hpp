#pragma once

#include "Recipe.hpp"

namespace mc
{

class ShapedRecipe : public Recipe
{
public:
    unsigned int width;
    unsigned int height;
    _eGroupType groupType;
    ItemInstance **field_0x20;
    ItemInstance *resultItem;
    unsigned int field_0x28;

    static ShapedRecipe *__ct(ShapedRecipe *ptr, int arg2, int arg3, ItemInstance **arg4, ItemInstance *arg5, int arg6)
    {
        return ((ShapedRecipe*(*)(ShapedRecipe*,int,int,ItemInstance**,ItemInstance*,int))0x028B6BC0)(ptr, arg2, arg3, arg4, arg5, arg6);
    }
    ItemInstance *getResultItem()
    {
        return ((ItemInstance*(*)(ShapedRecipe*))0x028B6D88)(this);
    }
    ItemInstance *getIngredientItem(int x, int y)
    {
        return ((ItemInstance*(*)(ShapedRecipe*,int,int))0x028B6D90)(this, x, y);
    }
    void getRemainingItems(NonNullList<mc_boost::shared_ptr<ItemInstance>> &result, mc_boost::shared_ptr<CraftingContainer> container)
    {
        ((void(*)(ShapedRecipe*,NonNullList<mc_boost::shared_ptr<ItemInstance>>&,mc_boost::shared_ptr<CraftingContainer>))0x028B6DAC)(this, result, container);
    }
    _eGroupType getGroup()
    {
        return ((_eGroupType(*)(ShapedRecipe*))0x028B7548)(this);
    }
    bool matches(mc_boost::shared_ptr<CraftingContainer> container, int arg2, int arg3, bool arg4)
    {
        return ((bool(*)(ShapedRecipe*,mc_boost::shared_ptr<CraftingContainer>,int,int,bool))0x028B7550)(this, container, arg2, arg3, arg4);
    }
    bool matches(mc_boost::shared_ptr<CraftingContainer> container, Level *arg2)
    {
        return ((bool(*)(ShapedRecipe*,mc_boost::shared_ptr<CraftingContainer>,Level*))0x028B7BA4)(this, container, arg2);
    }
    void assemble(mc_boost::shared_ptr<mc::ItemInstance> &result, mc_boost::shared_ptr<CraftingContainer> container)
    {
        ((void(*)(ShapedRecipe*,mc_boost::shared_ptr<mc::ItemInstance>&,mc_boost::shared_ptr<CraftingContainer>))0x028B7DFC)(this, result, container);
    }
    size_t size()
    {
        return ((size_t(*)(ShapedRecipe*))0x028B81F8)(this); // return this->width * this->height;
    }
    bool recipeRequires(int arg1)
    {
        return ((bool(*)(ShapedRecipe*,int))0x028B8208)(this, arg1);
    }
    void recipeRequires(Recipe::INGREDIENTS_REQUIRED *arg1)
    {
        ((void(*)(ShapedRecipe*,Recipe::INGREDIENTS_REQUIRED*))0x028B840C)(this, arg1);
    }
    void generateExpectedCraftSlots()
    {
        ((void(*)(ShapedRecipe*))0x028B8BD0)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ShapedRecipe*,bool))0x028D0E48)(this, disposing);
    }
};
MC_CHECK_SIZE(ShapedRecipe, 0x2C);

} // namespace mc
