#include "Recipes.hpp"

#include <utils/InstanceAddress.h>

#include <libs/mc/item/ItemInstance.hpp>
#include "recipe/Recipe.hpp"

namespace mc
{

Recipes *&Recipes::instance = *(Recipes **) IA(0x109C5F30);

Recipe *Recipes::byId(int recipeId, ERecipeCategory category)
{
    if (!instance || recipeId < 0)
        return nullptr;

    mstd::vector<Recipe*> &recipes = *instance->getRecipes(category);
    if (static_cast<size_t>(recipeId) < recipes.size())
        return recipes[recipeId];
    
    return nullptr;
}

std::vector<Recipe*> Recipes::getRecipesByItem(not_null_ptr<ItemInstance> targetItem, ERecipeCategory category)
{
    std::vector<Recipe*> result;
    
    if (!instance || !targetItem)
        return result;

    mstd::vector<Recipe*> &recipes = *instance->getRecipes(category);
    for (Recipe *recipe : recipes)
    {
        if (!recipe)
            continue;
        
        if (ItemInstance *resultItem = recipe->invoke_getResultItem();
            resultItem->sameItemIgnoreDurability(targetItem))
            result.push_back(recipe);
    }

    return result;
}

std::vector<int> Recipes::getRecipeIdsByItem(not_null_ptr<ItemInstance> targetItem, ERecipeCategory category)
{
    std::vector<int> result;
    
    if (!instance || !targetItem)
        return result;

    mstd::vector<Recipe*> &recipes = *instance->getRecipes(category);
    for (size_t i = 0; i < recipes.size(); i++)
    {
        Recipe *recipe = recipes[i];
        if (!recipe)
            continue;
        
        if (ItemInstance *resultItem = recipe->invoke_getResultItem();
            resultItem->sameItemIgnoreDurability(targetItem))
            result.push_back(static_cast<int>(i));
    }

    return result;
}

not_null_ptr<ItemInstance> Recipes::getItemFor(mc_boost::shared_ptr<CraftingContainer> &container, Level *level, Recipe *recipe, ERecipeCategory category)
{
    not_null_ptr<ItemInstance> result;
    getItemFor(result, container, level, recipe, category);
    return result;
}

not_null_ptr<ItemInstance> Recipes::getItemForRecipe(Recipe *recipe)
{
    not_null_ptr<ItemInstance> result;
    getItemForRecipe(result, recipe);
    return result;
}

} // namespace mc
