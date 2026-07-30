#pragma once

#include <libs/mc/internal/std/vector.hpp>
#include <libs/mc/internal/common.h>
#include <libs/mc/util/not_null_ptr.hpp>

#include <cstdarg>
#include <vector>

namespace mc
{

typedef std::va_list *_va_struct;

class CraftingContainer;
class ItemInstance;
class Level;
class Recipe;

class Recipes
{
public:
    enum ERecipeCategory
    {
        ERecipeCategory_GENERAL,
        ERecipeCategory_BANNERS,
        ERecipeCategory_2,
        ERecipeCategory_3,
        ERecipeCategory_4,
    };

    mstd::vector<Recipe*> recipes[5];
    mstd::vector<void*> *ingredientsArrays[5]; // なんの型の配列かわからない

    static Recipes *&instance;

    static Recipe *byId(int recipeId, ERecipeCategory category = ERecipeCategory_GENERAL);
    static std::vector<Recipe*> getRecipesByItem(not_null_ptr<ItemInstance> targetItem, ERecipeCategory category = ERecipeCategory_GENERAL);
    static std::vector<int> getRecipeIdsByItem(not_null_ptr<ItemInstance> targetItem, ERecipeCategory category = ERecipeCategory_GENERAL);

    void addShapedRecipe(ItemInstance *item, int index, _va_struct *arg3)
    {
        ((void(*)(Recipes*,ItemInstance*,int,_va_struct*))0x02837AB4)(this, item, index, arg3);
    }
    void addShapedRecipe(ItemInstance *item, ...)
    {
        std::va_list args;
        va_start(args, item);
        ((void(*)(Recipes*,ItemInstance*,int,_va_struct*))0x0283841C)(this, item, 0, (_va_struct*)&args);
        va_end(args);
    }
    void addShapelessRecipe(ItemInstance *item, int index, _va_struct *arg3)
    {
        ((void(*)(Recipes*,ItemInstance*,int,_va_struct*))0x02838C20)(this, item, index, arg3);
    }
    void addShapelessRecipe(ItemInstance *item, ...)
    {
        std::va_list args;
        va_start(args, item);
        ((void(*)(Recipes*,ItemInstance*,int,_va_struct*))0x0283902C)(this, item, 0, (_va_struct*)&args);
        va_end(args);
    }
    void addShapedRecipe(ItemInstance *item, int index, ...)
    {
        std::va_list args;
        va_start(args, index);
        ((void(*)(Recipes*,ItemInstance*,int,_va_struct*))0x028390C0)(this, item, index, (_va_struct*)&args);
        va_end(args);
    }
    void buildRecipeIngredientsArray()
    {
        ((void(*)(Recipes*))0x02839154)(this);
    }
    static Recipes *__ct(Recipes *ptr)
    {
        return ((Recipes*(*)(Recipes*))0x02839314)(ptr);
    }
    static void staticCtor()
    {
        ((void(*)())0x0284013C)();
    }
    void addShapelessRecipe(ItemInstance *item, int index, ...)
    {
        std::va_list args;
        va_start(args, index);
        ((void(*)(Recipes*,ItemInstance*,int,_va_struct*))0x0284018C)(this, item, index, (_va_struct *) &args);
        va_end(args);
    }
    void addCustomRecipe(Recipe *recipe, ERecipeCategory category)
    {
        ((void(*)(Recipes*,Recipe*,ERecipeCategory))0x02840220)(this, recipe, category);
    }
    void getItemFor(not_null_ptr<ItemInstance> &result, mc_boost::shared_ptr<CraftingContainer> &container, Level *level, Recipe *recipe, ERecipeCategory category)
    {
        ((void(*)(Recipes*,not_null_ptr<ItemInstance>&,mc_boost::shared_ptr<CraftingContainer>&,Level*,Recipe*,ERecipeCategory))0x0284025C)(this, result, container, level, recipe, category);
    }
    not_null_ptr<ItemInstance> getItemFor(mc_boost::shared_ptr<CraftingContainer> &container, Level *level, Recipe *recipe, ERecipeCategory category);
    bool hasAchievementAttachedToRecipe(mc_boost::shared_ptr<CraftingContainer> &container, Level *level, Recipe *recipe, ERecipeCategory category)
    {
        return ((bool(*)(Recipes*,mc_boost::shared_ptr<CraftingContainer>&,Level*,Recipe*,ERecipeCategory))0x028414C4)(this, container, level, recipe, category);
    }
    void getRemainingItemsFor(mc_boost::shared_ptr<CraftingContainer> &container, Level *level, ERecipeCategory category)
    {
        ((void(*)(Recipes*,mc_boost::shared_ptr<CraftingContainer>&,Level*,ERecipeCategory))0x02842068)(this, container, level, category);
    }
    mstd::vector<Recipe*> *getRecipes(ERecipeCategory category)
    {
        return ((mstd::vector<Recipe*>*(*)(Recipes*,ERecipeCategory))0x028425FC)(this, category);
    }
    void getItemForRecipe(not_null_ptr<ItemInstance> &result, Recipe *recipe)
    {
        ((void(*)(Recipes*,not_null_ptr<ItemInstance>&,Recipe*))0x02842608)(this, result, recipe);
    }
    not_null_ptr<ItemInstance> getItemForRecipe(Recipe *recipe);
    mstd::vector<void*> *getRecipeIngredientsArray(ERecipeCategory category)
    {
        return ((mstd::vector<void*>*(*)(Recipes*,ERecipeCategory))0x028426D4)(this, category);
    }
};
MC_CHECK_SIZE(Recipes, 0x64);

} // namespace mc
