#pragma once

#include <libs/mc/util/BlockPos.hpp>
#include <libs/mc/util/InteractionHand.hpp>
#include <libs/mc/util/not_null_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/UseInternalAllocator.hpp>

#include <vector>

namespace mc
{

class Block;
class BlockState;
class CompoundTag;
class Direction;
class EquipmentSlot;
class HtmlString;
class IconRegister;
class InteractionResultHolder;
class Item;
class ItemInstance;
class ItemPropertyFunction;
class ItemTooltipDataHolder;
class Level;
class LivingEntity;
class Player;
class ResourceLocation;
class TextureAtlasSprite;

} // namespace mc

namespace mc_vtbl
{

struct VTable_Item_Functions
{
public:
    MC_VFUNC(void, mc::Item, getDefaultInstance__Fv);
    MC_VFUNC(void, mc::Item, verifyTagAfterLoad__FP11CompoundTag, MC_UNDEFINED_TYPE(mc::CompoundTag*));
    MC_VFUNC(void, mc::Item, GetUseTooltip__FRC21ItemTooltipDataHolder, MC_UNDEFINED_TYPE(const mc::ItemToolTipDataHolder&));
    MC_VFUNC(void, mc::Item, __dt__Fv, bool);
    MC_VFUNC(void, mc::Item, useOn__FQ2_5boost25shared_ptr__tm__8_6PlayerP5LevelRC8BlockPosQ2_15InteractionHand16EInteractionHandPC9DirectionfN26b, mc_boost::shared_ptr<mc::Player>, mc::Level*, mc::BlockPos const&, mc::InteractionHand::EInteractionHand, mc::Direction const*, float, float, float, bool);
    MC_VFUNC(void, mc::Item, getDestroySpeed__F35not_null_ptr__tm__15_12ItemInstancePC10BlockState);
    MC_VFUNC(void, mc::Item, TestUse__FP5LevelQ2_5boost25shared_ptr__tm__8_6PlayerQ2_15InteractionHand16EInteractionHand);
    MC_VFUNC(void, mc::Item, use__FP5LevelQ2_5boost25shared_ptr__tm__8_6PlayerQ2_15InteractionHand16EInteractionHand, mc::InteractionResultHolder&, mc::Level*, mc_boost::shared_ptr<mc::Player>, mc::InteractionHand::EInteractionHand);
    MC_VFUNC(void, mc::Item, finishUsingItem__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost33shared_ptr__tm__15_12LivingEntity);
    MC_VFUNC(void, mc::Item, getMaxStackSize__Fv);
    MC_VFUNC(void, mc::Item, getLevelDataForAuxValue__Fi);
    MC_VFUNC(void, mc::Item, hurtEnemy__F35not_null_ptr__tm__15_12ItemInstanceQ2_5boost33shared_ptr__tm__15_12LivingEntityT2, mc_boost::shared_ptr<mc::ItemInstance>, mc_boost::shared_ptr<mc::LivingEntity>, mc_boost::shared_ptr<mc::LivingEntity>);
    MC_VFUNC(void, mc::Item, mineBlock__F35not_null_ptr__tm__15_12ItemInstanceP5LevelPC10BlockStateRC8BlockPosQ2_5boost33shared_ptr__tm__15_12LivingEntity, mc_boost::shared_ptr<mc::ItemInstance>, mc::Level*, mc::BlockState const*, mc::BlockPos const&, mc_boost::shared_ptr<mc::LivingEntity>);
    MC_VFUNC(void, mc::Item, getAttackDamage__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Item, canDestroySpecial__FPC10BlockState);
    MC_VFUNC(void, mc::Item, interactEnemy__F35not_null_ptr__tm__15_12ItemInstanceQ2_5boost25shared_ptr__tm__8_6PlayerQ2_5boost33shared_ptr__tm__15_12LivingEntityQ2_15InteractionHand16EInteractionHand);
    MC_VFUNC(bool, mc::Item, isHandEquipped__Fv);
    MC_VFUNC(bool, mc::Item, isMirroredArt__Fv);
    MC_VFUNC(void, mc::Item, getDescriptionId__Fi);
    MC_VFUNC(void, mc::Item, getDescriptionId__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Item, getUseDescriptionId__Fv);
    MC_VFUNC(void, mc::Item, getUseDescriptionId__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Item, shouldOverrideMultiplayerNBT__Fv);
    MC_VFUNC(void, mc::Item, getColor__F35not_null_ptr__tm__15_12ItemInstancei);
    MC_VFUNC(void, mc::Item, inventoryTick__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost25shared_ptr__tm__8_6Entityib);
    MC_VFUNC(void, mc::Item, onCraftedBy__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(bool, mc::Item, isComplex__Fv);
    MC_VFUNC(void, mc::Item, getUseAnimation__CF36not_null_ptr__tm__16_C12ItemInstance);
    MC_VFUNC(void, mc::Item, getUseDuration__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Item, releaseUsing__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost33shared_ptr__tm__15_12LivingEntityi, mc_boost::shared_ptr<mc::ItemInstance>, mc::Level*, mc_boost::shared_ptr<mc::LivingEntity>, int);
    MC_VFUNC(void, mc::Item, appendHoverText__F35not_null_ptr__tm__15_12ItemInstanceQ2_5boost25shared_ptr__tm__8_6PlayerPQ2_3std66vector__tm__52_10HtmlStringQ2_3std30allocator__tm__13_10HtmlStringb);
    MC_VFUNC(void, mc::Item, getName__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(bool, mc::Item, isFoil__F35not_null_ptr__tm__15_12ItemInstance, mc::not_null_ptr<mc::ItemInstance>);
    MC_VFUNC(void, mc::Item, getRarity__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(bool, mc::Item, isEnchantable__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Item, getEnchantmentValue__Fv);
    MC_VFUNC(void, mc::Item, mayBePlacedInAdventureMode__Fv);
    MC_VFUNC(bool, mc::Item, isValidRepairItem__F35not_null_ptr__tm__15_12ItemInstanceT1);
    MC_VFUNC(void, mc::Item, getDefaultAttributeModifiers__FPC13EquipmentSlot);
    MC_VFUNC(void, mc::Item, registerIcons__FP12IconRegister, mc::IconRegister*);
    MC_VFUNC(void, mc::Item, hasMultipleSpriteLayers__Fv);
    MC_VFUNC(void, mc::Item, getLayerIcon__FiT135not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(int, mc::Item, getIconType__Fv);
    MC_VFUNC(mc::TextureAtlasSprite*, mc::Item, getIcon__Fi, int);
    MC_VFUNC(mc::TextureAtlasSprite*, mc::Item, getIcon__F35not_null_ptr__tm__15_12ItemInstance, mc_boost::shared_ptr<mc::ItemInstance>);
    MC_VFUNC(void, mc::Item, GetArmorType__Fv);
    MC_VFUNC(void, mc::Item, GetOverrideCount__Fv);
    MC_VFUNC(void, mc::Item, GetOverrideCountColour__Fv);
    MC_VFUNC(mc::TextureAtlasSprite*, mc::Item, GetOverrideCountIcon__F35not_null_ptr__tm__15_12ItemInstance, mc_boost::shared_ptr<mc::ItemInstance>);
};

struct VTable_Item : public mc_ghs::VTable, public VTable_Item_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class Item : public UseInternalAllocator
{
public:
    class Tier
    {
    public:
        int level;
        int uses;
        float speed;
        float damage;
        int enchantmentValue;
        int id;

        int getUses()
        {
            return ((int(*)(Tier*))0x024B6AC8)(this);
        }
        float getAttackDamageBonus()
        {
            return ((float(*)(Tier*))0x024B6AD0)(this);
        }
        static Tier *__ct(Tier *ptr, int level, int uses, float speed, float damage, int enchantmentValue, int id)
        {
            return ((Tier*(*)(Tier*,int,int,float,float,int,int))0x024D098C)(ptr, level, uses, speed, damage, enchantmentValue, id);
        }
        float getSpeed()
        {
            return ((float(*)(Tier*))0x024D0A48)(this);
        }
        int getLevel()
        {
            return ((int(*)(Tier*))0x024D0A50)(this);
        }
        int getEnchantmentValue()
        {
            return ((int(*)(Tier*))0x024D0A58)(this);
        }
        Item *getTierItem()
        {
            return ((Item*(*)(Tier*))0x024D0A60)(this);
        }
    };
    MC_CHECK_SIZE(Tier, 0x18);

    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    int maxStack;
    int maxDamage;
    TextureAtlasSprite* defaultIcon;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    bool field_0x20;
    bool field_0x21;
    bool allowOffhand_;
    bool field_0x23;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    int descriptionId;
    unsigned int useDescriptionId;
    mstd::wstring iconName;
    unsigned int field_0x70;
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_Item *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_Item*>(vtable);
    }
    
    void GetUseTooltip(ItemTooltipDataHolder const &arg1)
    {
        ((void(*)(Item*,ItemTooltipDataHolder const&))0x020B179C)(this, arg1);
    }
    static Item *byBlock(Block *arg1)
    {
        return ((Item*(*)(Block*))0x02485CE4)(arg1);
    }
    static Item *byId(int arg1)
    {
        return ((Item*(*)(int))0x02486698)(arg1);
    }
    static Item *byString(const mstd::wstring &arg1)
    {
        return ((Item*(*)(const mstd::wstring&))0x02486710)(arg1);
    }
    static int VALIDgetId(Item *arg1)
    {
        return ((int(*)(Item*))0x024874C0)(arg1);
    }
    int VALIDgetId()
    {
        return VALIDgetId(this);
    }
    int getMaxDamage()
    {
        return ((int(*)(Item*))0x02488858)(this);
    }
    bool isStackedByData()
    {
        return ((bool(*)(Item*))0x02488AD8)(this);
    }
    void getDescription(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>))0x0248B5D8)(this, arg1);
    }
    static int getId(Item *arg1)
    {
        return ((int(*)(Item*))0x02492100)(arg1);
    }
    int getId()
    {
        return ((int(*)(Item*))0x02492100)(this);
    }
    void PreferInventory()
    {
        ((void(*)(Item*))0x024A3160)(this);
    }
    void setDescriptionId(int arg1)
    {
        ((void(*)(Item*,int))0x024B2B14)(this, arg1);
    }
    void setUseDescriptionId(int arg1)
    {
        ((void(*)(Item*,int))0x024B2B1C)(this, arg1);
    }
    void setDescriptionId(int arg1, int arg2)
    {
        ((void(*)(Item*,int,int))0x024B2B24)(this, arg1, arg2);
    }
    void setBaseItemTypeAndMaterial(int arg1, int arg2)
    {
        ((void(*)(Item*,int,int))0x024B2B84)(this, arg1, arg2);
    }
    void setIconName(const mstd::wstring &arg1)
    {
        ((void(*)(Item*,const mstd::wstring&))0x024B2B90)(this, arg1);
    }
    void setMaxStackSize(int arg1)
    {
        ((void(*)(Item*,int))0x024B2BD8)(this, arg1);
    }
    static void registerItem(int arg1, ResourceLocation const &arg2, Item *arg3)
    {
        ((void(*)(int, ResourceLocation const&,Item*))0x024B3D60)(arg1, arg2, arg3);
    }
    static void registerBlock(Block *arg1, Item *arg2)
    {
        ((void(*)(Block*,Item*))0x024B4978)(arg1, arg2);
    }
    static void registerBlock(Block *arg1)
    {
        ((void(*)(Block*))0x024B4A40)(arg1);
    }
    static void StoneBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B4A98)(arg1);
    }
    static void StoneBlockDescResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B4B2C)(arg1);
    }
    static void DirtBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B4BC0)(arg1);
    }
    static void DirtBlockDescResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B4C54)(arg1);
    }
    static void PlanksBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B4CE8)(arg1);
    }
    static void SaplingBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B4D7C)(arg1);
    }
    static void SandBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B4E30)(arg1);
    }
    static void SandBlockDescResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B4EC4)(arg1);
    }
    static void Log1BlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B4F58)(arg1);
    }
    static void Log2BlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5070)(arg1);
    }
    static void SpongeBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5188)(arg1);
    }
    static void SpongeBlockDescResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5298)(arg1);
    }
    static void SandstoneBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B53A8)(arg1);
    }
    static void WoolBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B543C)(arg1);
    }
    static void FlowerBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B54E0)(arg1);
    }
    static void FlowerBlockDescResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5624)(arg1);
    }
    static void MonsterEggBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5768)(arg1);
    }
    static void StoneBrickBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B57FC)(arg1);
    }
    static void CobblestoneWallBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5890)(arg1);
    }
    static void QuartzBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5924)(arg1);
    }
    static void ClayBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B59B4)(arg1);
    }
    static void WoolCarpetBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5A58)(arg1);
    }
    static void DoublePlantBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5AFC)(arg1);
    }
    static void DoublePlantBlockDescResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5B90)(arg1);
    }
    static void GlassBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5C24)(arg1);
    }
    static void GlassPaneBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5CC8)(arg1);
    }
    static void PrismarineBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5D6C)(arg1);
    }
    static void PrismarineBlockDescResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5E00)(arg1);
    }
    static void RedSandstoneBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5E94)(arg1);
    }
    static void ConcreteBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5F28)(arg1);
    }
    static void ConcretePowderBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B5FCC)(arg1);
    }
    static void CoralBlockNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B6070)(arg1);
    }
    static void CoralBlockDescResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B6124)(arg1);
    }
    static void CoralBushNameResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B61D8)(arg1);
    }
    static void CoralBushDescResolver(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x024B628C)(arg1);
    }
    static void registerItem(int arg1, const mstd::wstring &arg2, Item *arg3)
    {
        ((void(*)(int,const mstd::wstring&,Item*))0x024B6340)(arg1, arg2, arg3);
    }
    void setAllowOffhand(bool arg1)
    {
        ((void(*)(Item*,bool))0x024B63BC)(this, arg1);
    }
    void SetPreferInventory(bool arg1)
    {
        ((void(*)(Item*,bool))0x024B63C4)(this, arg1);
    }
    void addProperty(MC_UNDEFINED_TYPE(ResourceLocation) arg1, ItemPropertyFunction const *arg2)
    {
        ((void(*)(Item*,MC_UNDEFINED_TYPE(ResourceLocation),ItemPropertyFunction const*))0x024B6554)(this, arg1, arg2);
    }
    static Item *__ct(Item *ptr)
    {
        return ((Item*(*)(Item*))0x024B65D8)(ptr);
    }
    bool handEquipped()
    {
        return ((bool(*)(Item*))0x024B6904)(this);
    }
    void setMaxDamage(int arg1)
    {
        ((void(*)(Item*,int))0x024B6910)(this, arg1);
    }
    void setCraftingRemainingItem(Item *arg1)
    {
        ((void(*)(Item*,Item*))0x024B6C40)(this, arg1);
    }
    void setStackedByData(bool arg1)
    {
        ((void(*)(Item*,bool))0x024B6C48)(this, arg1);
    }
    static void staticCtor()
    {
        ((void(*)())0x024BC224)();
    }
    static void staticInit()
    {
        ((void(*)())0x024CF828)();
    }
    static bool isItemABlock(int itemId)
    {
        return ((bool(*)(int))0x024CF838)(itemId);
    }
    static bool isItemABlock(mc::Item *item)
    {
        return ((bool(*)(int))0x024CF838)(item->getId());
    }
    bool isItemABlock()
    {
        return isItemABlock(this);
    }
    static int getBlockId(Item *arg1)
    {
        return ((int(*)(Item*))0x024CF85C)(arg1);
    }
    int getBlockId()
    {
        return ((int(*)(Item*))0x024CF85C)(this);
    }
    static bool existsWithId(int arg1)
    {
        return ((bool(*)(int))0x024CF8D4)(arg1);
    }
    void getDefaultInstance()
    {
        ((void(*)(Item*))0x024CF918)(this);
    }
    void getProperty(MC_UNDEFINED_TYPE(ResourceLocation) arg1)
    {
        ((void(*)(Item*,MC_UNDEFINED_TYPE(ResourceLocation)))0x024CFC64)(this, arg1);
    }
    bool hasProperties()
    {
        return ((bool(*)(Item*))0x024CFCE0)(this);
    }
    void verifyTagAfterLoad(CompoundTag *arg1)
    {
        ((void(*)(Item*,CompoundTag*))0x024CFD1C)(this, arg1);
    }
    void getBaseItemType()
    {
        ((void(*)(Item*))0x024CFD24)(this);
    }
    void useOn(mc_boost::shared_ptr<Player> arg1, Level *arg2, BlockPos const &arg3, InteractionHand::EInteractionHand arg4, Direction const *arg5, float arg6, float arg7, float arg8, bool arg9)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<Player>,Level*,BlockPos const&,InteractionHand::EInteractionHand,Direction const*,float,float,float,bool))0x024CFD2C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void getDestroySpeed(mc_boost::shared_ptr<ItemInstance> arg1, BlockState const *arg2)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>,BlockState const*))0x024CFD34)(this, arg1, arg2);
    }
    void TestUse(Level *arg1, mc_boost::shared_ptr<Player> arg2, InteractionHand::EInteractionHand arg3)
    {
        ((void(*)(Item*,Level*,mc_boost::shared_ptr<Player>,InteractionHand::EInteractionHand))0x024CFD40)(this, arg1, arg2, arg3);
    }
    void use(InteractionResultHolder &result, Level *arg1, mc_boost::shared_ptr<Player> arg2, InteractionHand::EInteractionHand arg3)
    {
        ((void(*)(Item*,InteractionResultHolder&,Level*,mc_boost::shared_ptr<Player>,InteractionHand::EInteractionHand))0x024CFD48)(this, result, arg1, arg2, arg3);
    }
    void finishUsingItem(mc_boost::shared_ptr<ItemInstance> arg1, Level *arg2, mc_boost::shared_ptr<LivingEntity> arg3)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>,Level*,mc_boost::shared_ptr<LivingEntity>))0x024CFF00)(this, arg1, arg2, arg3);
    }
    void getMaxStackSize()
    {
        ((void(*)(Item*))0x024CFFC4)(this);
    }
    void getLevelDataForAuxValue(int arg1)
    {
        ((void(*)(Item*,int))0x024CFFCC)(this, arg1);
    }
    bool canBeDepleted()
    {
        return ((bool(*)(Item*))0x024CFFD4)(this);
    }
    void hurtEnemy(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<LivingEntity> arg2, mc_boost::shared_ptr<LivingEntity> arg3)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<LivingEntity>,mc_boost::shared_ptr<LivingEntity>))0x024D0008)(this, arg1, arg2, arg3);
    }
    void mineBlock(mc_boost::shared_ptr<ItemInstance> arg1, Level *arg2, BlockState const *arg3, BlockPos const &arg4, mc_boost::shared_ptr<LivingEntity> arg5)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>,Level*,BlockState const*,BlockPos const&,mc_boost::shared_ptr<LivingEntity>))0x024D0010)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void getAttackDamage(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<Entity>))0x024D0018)(this, arg1);
    }
    bool canDestroySpecial(BlockState const *arg1)
    {
        return ((bool(*)(Item*,BlockState const*))0x024D0020)(this, arg1);
    }
    void interactEnemy(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<Player> arg2, mc_boost::shared_ptr<LivingEntity> arg3, InteractionHand::EInteractionHand arg4)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<Player>,mc_boost::shared_ptr<LivingEntity>,InteractionHand::EInteractionHand))0x024D0028)(this, arg1, arg2, arg3, arg4);
    }
    bool isHandEquipped()
    {
        return ((bool(*)(Item*))0x024D0030)(this);
    }
    bool isMirroredArt()
    {
        return ((bool(*)(Item*))0x024D0038)(this);
    }
    void getDescription()
    {
        ((void(*)(Item*))0x024D0040)(this);
    }
    void getDescriptionId(int arg1)
    {
        ((void(*)(Item*,int))0x024D0080)(this, arg1);
    }
    void getDescriptionId(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>))0x024D0088)(this, arg1);
    }
    void getUseDescriptionId()
    {
        ((void(*)(Item*))0x024D0090)(this);
    }
    void getUseDescriptionId(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>))0x024D0098)(this, arg1);
    }
    bool shouldOverrideMultiplayerNBT()
    {
        return ((bool(*)(Item*))0x024D00A0)(this);
    }
    void getCraftingRemainingItem()
    {
        ((void(*)(Item*))0x024D00A8)(this);
    }
    bool hasCraftingRemainingItem()
    {
        return ((bool(*)(Item*))0x024D00B0)(this);
    }
    void getColor(mc_boost::shared_ptr<ItemInstance> arg1, int arg2)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>,int))0x024D00C0)(this, arg1, arg2);
    }
    void inventoryTick(mc_boost::shared_ptr<ItemInstance> arg1, Level *arg2, mc_boost::shared_ptr<Entity> arg3, int arg4, bool arg5)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>,Level*,mc_boost::shared_ptr<Entity>,int,bool))0x024D00CC)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void onCraftedBy(mc_boost::shared_ptr<ItemInstance> arg1, Level *arg2, mc_boost::shared_ptr<Player> arg3)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>,Level*,mc_boost::shared_ptr<Player>))0x024D00D0)(this, arg1, arg2, arg3);
    }
    bool isComplex()
    {
        return ((bool(*)(Item*))0x024D00D4)(this);
    }
    void getUseAnimation(mc_boost::shared_ptr<ItemInstance const> arg1)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance const>))0x024D00DC)(this, arg1);
    }
    void getUseDuration(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>))0x024D00E4)(this, arg1);
    }
    void releaseUsing(mc_boost::shared_ptr<ItemInstance> arg1, Level *arg2, mc_boost::shared_ptr<LivingEntity> arg3, int arg4)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>,Level*,mc_boost::shared_ptr<LivingEntity>,int))0x024D00EC)(this, arg1, arg2, arg3, arg4);
    }
    void appendHoverText(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<Player> arg2, std::vector<HtmlString, std::allocator<HtmlString>> *arg3, bool arg4)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<Player>,std::vector<HtmlString, std::allocator<HtmlString>>*,bool))0x024D00F0)(this, arg1, arg2, arg3, arg4);
    }
    void getName(const mstd::wstring &name, mc_boost::shared_ptr<ItemInstance> itemInstance)
    {
        ((void(*)(Item*,const mstd::wstring&,mc_boost::shared_ptr<ItemInstance>))0x024D00F4)(this, name, itemInstance);
    }
    bool isFoil(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        return ((bool(*)(Item*,mc_boost::shared_ptr<ItemInstance>))0x024D0268)(this, arg1);
    }
    void getRarity(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(Item*,mc_boost::shared_ptr<ItemInstance>))0x024D02DC)(this, arg1);
    }
    bool isEnchantable(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        return ((bool(*)(Item*,mc_boost::shared_ptr<ItemInstance>))0x024D037C)(this, arg1);
    }
    void getPlayerPOVHitResult(Level *arg1, mc_boost::shared_ptr<Player> arg2, bool arg3)
    {
        ((void(*)(Item*,Level*,mc_boost::shared_ptr<Player>,bool))0x024D03EC)(this, arg1, arg2, arg3);
    }
    void getEnchantmentValue()
    {
        ((void(*)(Item*))0x024D0738)(this);
    }
    void mayBePlacedInAdventureMode()
    {
        ((void(*)(Item*))0x024D0740)(this);
    }
    bool isValidRepairItem(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        return ((bool(*)(Item*,mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<ItemInstance>))0x024D0748)(this, arg1, arg2);
    }
    void getDefaultAttributeModifiers(EquipmentSlot const *arg1)
    {
        ((void(*)(Item*,EquipmentSlot const*))0x024D0750)(this, arg1);
    }
    void getIconName()
    {
        ((void(*)(Item*))0x024D07A8)(this);
    }
    void registerIcons(IconRegister *arg1)
    {
        ((void(*)(Item*,IconRegister*))0x024D0820)(this, arg1);
    }
    void allowOffhand()
    {
        ((void(*)(Item*))0x024D0864)(this);
    }
    bool hasMultipleSpriteLayers()
    {
        return ((bool(*)(Item*))0x024D086C)(this);
    }
    void getLayerIcon(int arg1, int arg2, mc_boost::shared_ptr<ItemInstance> arg3)
    {
        ((void(*)(Item*,int,int,mc_boost::shared_ptr<ItemInstance>))0x024D0874)(this, arg1, arg2, arg3);
    }
    int getIconType()
    {
        return ((int(*)(Item*))0x024D0884)(this);
    }
    TextureAtlasSprite *getIcon(int unk_i0 = 0)
    {
        return ((TextureAtlasSprite*(*)(Item*,int))0x024D088C)(this, unk_i0);
    }
    TextureAtlasSprite *getIcon(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        return ((TextureAtlasSprite*(*)(Item*,mc_boost::shared_ptr<ItemInstance>))0x024D0894)(this, arg1);
    }
    void GetArmorType()
    {
        ((void(*)(Item*))0x024D0938)(this);
    }
    bool IsArmor()
    {
        return ((bool(*)(Item*))0x024D0940)(this);
    }
    int GetOverrideCount()
    {
        return ((int(*)(Item*))0x024D0974)(this);
    }
    void GetOverrideCountColour()
    {
        ((void(*)(Item*))0x024D097C)(this);
    }
    mc::TextureAtlasSprite *GetOverrideCountIcon(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        return ((mc::TextureAtlasSprite*(*)(Item*,mc_boost::shared_ptr<ItemInstance>))0x024D0984)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Item*,bool))0x0252CA30)(this, disposing);
    }

    void invoke_getDefaultInstance() { getVTable()->getDefaultInstance__Fv(this); }
    void invoke_verifyTagAfterLoad(MC_UNDEFINED_TYPE(CompoundTag *) arg1) { getVTable()->verifyTagAfterLoad__FP11CompoundTag(this, arg1); }
    void invoke_GetUseTooltip(MC_UNDEFINED_TYPE(const ItemToolTipDataHolder &) arg1) { getVTable()->GetUseTooltip__FRC21ItemTooltipDataHolder(this, arg1); }
    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    void invoke_useOn(mc_boost::shared_ptr<Player> arg1, Level *arg2, BlockPos const &arg3, InteractionHand::EInteractionHand arg4, Direction const *arg5, float arg6, float arg7, float arg8, bool arg9) { getVTable()->useOn__FQ2_5boost25shared_ptr__tm__8_6PlayerP5LevelRC8BlockPosQ2_15InteractionHand16EInteractionHandPC9DirectionfN26b(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9); }
    void invoke_getDestroySpeed() { getVTable()->getDestroySpeed__F35not_null_ptr__tm__15_12ItemInstancePC10BlockState(this); }
    void invoke_TestUse() { getVTable()->TestUse__FP5LevelQ2_5boost25shared_ptr__tm__8_6PlayerQ2_15InteractionHand16EInteractionHand(this); }
    void invoke_use(InteractionResultHolder &arg1, Level *arg2, mc_boost::shared_ptr<Player> arg3, InteractionHand::EInteractionHand arg4) { getVTable()->use__FP5LevelQ2_5boost25shared_ptr__tm__8_6PlayerQ2_15InteractionHand16EInteractionHand(this, arg1, arg2, arg3, arg4); }
    void invoke_finishUsingItem() { getVTable()->finishUsingItem__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost33shared_ptr__tm__15_12LivingEntity(this); }
    void invoke_getMaxStackSize() { getVTable()->getMaxStackSize__Fv(this); }
    void invoke_getLevelDataForAuxValue() { getVTable()->getLevelDataForAuxValue__Fi(this); }
    void invoke_hurtEnemy(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<LivingEntity> arg2, mc_boost::shared_ptr<LivingEntity> arg3) { getVTable()->hurtEnemy__F35not_null_ptr__tm__15_12ItemInstanceQ2_5boost33shared_ptr__tm__15_12LivingEntityT2(this, arg1, arg2, arg3); }
    void invoke_mineBlock(mc_boost::shared_ptr<ItemInstance> arg1, Level *arg2, BlockState const *arg3, BlockPos const &arg4, mc_boost::shared_ptr<LivingEntity> arg5) { getVTable()->mineBlock__F35not_null_ptr__tm__15_12ItemInstanceP5LevelPC10BlockStateRC8BlockPosQ2_5boost33shared_ptr__tm__15_12LivingEntity(this, arg1, arg2, arg3, arg4, arg5); }
    void invoke_getAttackDamage() { getVTable()->getAttackDamage__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_canDestroySpecial() { getVTable()->canDestroySpecial__FPC10BlockState(this); }
    void invoke_interactEnemy() { getVTable()->interactEnemy__F35not_null_ptr__tm__15_12ItemInstanceQ2_5boost25shared_ptr__tm__8_6PlayerQ2_5boost33shared_ptr__tm__15_12LivingEntityQ2_15InteractionHand16EInteractionHand(this); }
    bool invoke_isHandEquipped() { return getVTable()->isHandEquipped__Fv(this); }
    bool invoke_isMirroredArt() { return getVTable()->isMirroredArt__Fv(this); }
    // void invoke_getDescriptionId() { getVTable()->getDescriptionId__Fi(this); }
    // void invoke_getDescriptionId() { getVTable()->getDescriptionId__F35not_null_ptr__tm__15_12ItemInstance(this); }
    // void invoke_getUseDescriptionId() { getVTable()->getUseDescriptionId__Fv(this); }
    // void invoke_getUseDescriptionId() { getVTable()->getUseDescriptionId__F35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_shouldOverrideMultiplayerNBT() { getVTable()->shouldOverrideMultiplayerNBT__Fv(this); }
    void invoke_getColor() { getVTable()->getColor__F35not_null_ptr__tm__15_12ItemInstancei(this); }
    void invoke_inventoryTick() { getVTable()->inventoryTick__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost25shared_ptr__tm__8_6Entityib(this); }
    void invoke_onCraftedBy() { getVTable()->onCraftedBy__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost25shared_ptr__tm__8_6Player(this); }
    bool invoke_isComplex() { return getVTable()->isComplex__Fv(this); }
    void invoke_getUseAnimation() { getVTable()->getUseAnimation__CF36not_null_ptr__tm__16_C12ItemInstance(this); }
    void invoke_getUseDuration() { getVTable()->getUseDuration__F35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_releaseUsing(mc_boost::shared_ptr<ItemInstance> arg1, Level *arg2, mc_boost::shared_ptr<LivingEntity> arg3, int arg4) { getVTable()->releaseUsing__F35not_null_ptr__tm__15_12ItemInstanceP5LevelQ2_5boost33shared_ptr__tm__15_12LivingEntityi(this, arg1, arg2, arg3, arg4); }
    void invoke_appendHoverText() { getVTable()->appendHoverText__F35not_null_ptr__tm__15_12ItemInstanceQ2_5boost25shared_ptr__tm__8_6PlayerPQ2_3std66vector__tm__52_10HtmlStringQ2_3std30allocator__tm__13_10HtmlStringb(this); }
    void invoke_getName() { getVTable()->getName__F35not_null_ptr__tm__15_12ItemInstance(this); }
    bool invoke_isFoil(not_null_ptr<ItemInstance> arg1) { return getVTable()->isFoil__F35not_null_ptr__tm__15_12ItemInstance(this, arg1); }
    void invoke_getRarity() { getVTable()->getRarity__F35not_null_ptr__tm__15_12ItemInstance(this); }
    bool invoke_isEnchantable() { return getVTable()->isEnchantable__F35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_getEnchantmentValue() { getVTable()->getEnchantmentValue__Fv(this); }
    void invoke_mayBePlacedInAdventureMode() { getVTable()->mayBePlacedInAdventureMode__Fv(this); }
    bool invoke_isValidRepairItem() { return getVTable()->isValidRepairItem__F35not_null_ptr__tm__15_12ItemInstanceT1(this); }
    void invoke_getDefaultAttributeModifiers() { getVTable()->getDefaultAttributeModifiers__FPC13EquipmentSlot(this); }
    void invoke_registerIcons(IconRegister *arg1) { getVTable()->registerIcons__FP12IconRegister(this, arg1); }
    void invoke_hasMultipleSpriteLayers() { getVTable()->hasMultipleSpriteLayers__Fv(this); }
    void invoke_getLayerIcon() { getVTable()->getLayerIcon__FiT135not_null_ptr__tm__15_12ItemInstance(this); }
    int invoke_getIconType() { return getVTable()->getIconType__Fv(this); }
    TextureAtlasSprite *invoke_getIcon(int arg1) { return getVTable()->getIcon__Fi(this, arg1); }
    TextureAtlasSprite *invoke_getIcon(mc_boost::shared_ptr<ItemInstance> arg1) { return getVTable()->getIcon__F35not_null_ptr__tm__15_12ItemInstance(this, arg1); }
    void invoke_GetArmorType() { getVTable()->GetArmorType__Fv(this); }
    void invoke_GetOverrideCount() { getVTable()->GetOverrideCount__Fv(this); }
    void invoke_GetOverrideCountColour() { getVTable()->GetOverrideCountColour__Fv(this); }
    TextureAtlasSprite *invoke_GetOverrideCountIcon(mc_boost::shared_ptr<ItemInstance> arg1) { return getVTable()->GetOverrideCountIcon__F35not_null_ptr__tm__15_12ItemInstance(this, arg1); }
};
MC_CHECK_SIZE(Item, 0x78);

} // namespace mc
