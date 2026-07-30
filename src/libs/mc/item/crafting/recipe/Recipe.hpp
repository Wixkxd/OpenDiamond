#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mc_vtbl { struct VTable_Pecipe; }

namespace mc
{

template <typename T> class NonNullList;
template <typename T> class not_null_ptr;
class CompoundTag;
class CraftingContainer;
class ItemInstance;
class Level;
class Recipe;

class Recipe
{
public:
    struct INGREDIENTS_REQUIRED
    {
        unsigned int ingredientCount;
        unsigned int flags;
        int *requiredItemIds;
        int *requiredCounts;
        int *requiredAuxValues;
        CompoundTag **requiredTags;
        void *recipePtr;
        unsigned int field_0x1C;
        void *fullItemSlotData;
    };
    MC_CHECK_SIZE(INGREDIENTS_REQUIRED, 0x24);

    enum _eGroupType
    {
    };

    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    bool displayInSimpleCrafting_;
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_Pecipe *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_Pecipe*>(vtable);
    }

    void __dt(bool disposing = true)
    {
        ((void(*)(Recipe*,bool))0x020B3CEC)(this, disposing);
    }
    bool displayInSimpleCrafting()
    {
        return ((bool(*)(Recipe*))0x020B3D0C)(this); // return this->field_0xC;
    }

    inline void invoke___dt(bool arg1);
    inline void invoke_matches(mc_boost::shared_ptr<CraftingContainer> arg1, Level *arg2);
    inline void invoke_assemble(mc_boost::shared_ptr<CraftingContainer> arg1);
    inline size_t invoke_size();
    inline ItemInstance *invoke_getResultItem();
    inline ItemInstance *invoke_getIngredientItem(int arg1, int arg2);
    inline void invoke_getRemainingItems(NonNullList<mc_boost::shared_ptr<ItemInstance>> &arg1, mc_boost::shared_ptr<CraftingContainer> arg2);
    inline Recipe::_eGroupType invoke_getGroup();
    inline void invoke_recipeRequires(int arg1);
    inline void invoke_recipeRequires(Recipe::INGREDIENTS_REQUIRED *arg1);
    inline void invoke_generateExpectedCraftSlots();
    inline unsigned int invoke_displayInSimpleCrafting();
};
MC_CHECK_SIZE(Recipe, 0x14);

} // namespace mc

namespace mc_vtbl
{

struct VTable_Pecipe_Functions
{
    MC_VFUNC(void, mc::Recipe, __dt__Fv, bool);
    MC_VFUNC(void, mc::Recipe, matches__FQ2_5boost38shared_ptr__tm__20_17CraftingContainerP5Level, mc_boost::shared_ptr<mc::CraftingContainer>, mc::Level*);
    MC_VFUNC(void, mc::Recipe, assemble__FQ2_5boost38shared_ptr__tm__20_17CraftingContainer, mc_boost::shared_ptr<mc::CraftingContainer>);
    MC_VFUNC(size_t, mc::Recipe, size__Fv);
    MC_VFUNC(mc::ItemInstance*, mc::Recipe, getResultItem__Fv);
    MC_VFUNC(mc::ItemInstance*, mc::Recipe, getIngredientItem__FiT1, int, int);
    MC_VFUNC(void, mc::Recipe, getRemainingItems__FQ2_5boost38shared_ptr__tm__20_17CraftingContainer, mc::NonNullList<mc_boost::shared_ptr<mc::ItemInstance>>&, mc_boost::shared_ptr<mc::CraftingContainer>);
    MC_VFUNC(mc::Recipe::_eGroupType, mc::Recipe, getGroup__Fv);
    MC_VFUNC(void, mc::Recipe, recipeRequires__Fi, int);
    MC_VFUNC(void, mc::Recipe, recipeRequires__FPQ2_6Recipe20INGREDIENTS_REQUIRED, mc::Recipe::INGREDIENTS_REQUIRED*);
    MC_VFUNC(void, mc::Recipe, generateExpectedCraftSlots__Fv);
    MC_VFUNC(unsigned int, mc::Recipe, displayInSimpleCrafting__Fv);
};

struct VTable_Pecipe : public mc_ghs::VTable, public VTable_Pecipe_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

void Recipe::invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
void Recipe::invoke_matches(mc_boost::shared_ptr<CraftingContainer> arg1, Level *arg2) { getVTable()->matches__FQ2_5boost38shared_ptr__tm__20_17CraftingContainerP5Level(this, arg1, arg2); }
void Recipe::invoke_assemble(mc_boost::shared_ptr<CraftingContainer> arg1) { getVTable()->assemble__FQ2_5boost38shared_ptr__tm__20_17CraftingContainer(this, arg1); }
size_t Recipe::invoke_size() { return getVTable()->size__Fv(this); }
ItemInstance *Recipe::invoke_getResultItem() { return getVTable()->getResultItem__Fv(this); }
ItemInstance *Recipe::invoke_getIngredientItem(int arg1, int arg2) { return getVTable()->getIngredientItem__FiT1(this, arg1, arg2); }
void Recipe::invoke_getRemainingItems(NonNullList<mc_boost::shared_ptr<ItemInstance>> &arg1, mc_boost::shared_ptr<CraftingContainer> arg2) { getVTable()->getRemainingItems__FQ2_5boost38shared_ptr__tm__20_17CraftingContainer(this, arg1, arg2); }
Recipe::_eGroupType Recipe::invoke_getGroup() { return getVTable()->getGroup__Fv(this); }
void Recipe::invoke_recipeRequires(int arg1) { getVTable()->recipeRequires__Fi(this, arg1); }
void Recipe::invoke_recipeRequires(Recipe::INGREDIENTS_REQUIRED *arg1) { getVTable()->recipeRequires__FPQ2_6Recipe20INGREDIENTS_REQUIRED(this, arg1); }
void Recipe::invoke_generateExpectedCraftSlots() { getVTable()->generateExpectedCraftSlots__Fv(this); }
unsigned int Recipe::invoke_displayInSimpleCrafting() { return getVTable()->displayInSimpleCrafting__Fv(this); }

} // namespace mc
