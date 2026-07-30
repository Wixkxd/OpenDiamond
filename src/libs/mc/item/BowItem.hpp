#pragma once

#include <utils/InstanceAddress.h>

#include <libs/mc/internal/common.h>
#include <libs/mc/item/Item.hpp>

namespace mc
{

class Player;
class ItemInstance;

} // namespace mc

namespace mc
{

class BowItem : public Item
{
public:
    unsigned int field_0x78;
    unsigned int field_0x7C;
    unsigned int field_0x80;

    static BowItem *__ct(BowItem *ptr)
    {
        return ((BowItem*(*)(BowItem*))0x02162460)(ptr);
    }
    bool isValidProjectile(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        return ((bool(*)(BowItem*,mc_boost::shared_ptr<ItemInstance>))0x021626CC)(this, arg1);
    }
    unsigned int findProjectile(mc_boost::shared_ptr<Player> arg1)
    {
        return ((unsigned int(*)(BowItem*,mc_boost::shared_ptr<Player>))0x021627CC)(this, arg1);
    }
    static void GetMaxBowDuration()
    {
        ((void(*)())0x02162EE8)();
    }
    static void getPowerForTime(int arg1)
    {
        ((void(*)(int))0x02162F50)(arg1);
    }
    void fjReleaseUsingWithProjectile(mc_boost::shared_ptr<ItemInstance> arg1, Level *arg2, mc_boost::shared_ptr<LivingEntity> arg3, int arg4, mc_boost::shared_ptr<ItemInstance> arg5)
    {
        ((void(*)(BowItem*,mc_boost::shared_ptr<ItemInstance>,Level*,mc_boost::shared_ptr<LivingEntity>,int,mc_boost::shared_ptr<ItemInstance>))0x0216300C)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void releaseUsing(mc_boost::shared_ptr<ItemInstance> arg1, Level *arg2, mc_boost::shared_ptr<LivingEntity> arg3, int arg4)
    {
        ((void(*)(BowItem*,mc_boost::shared_ptr<ItemInstance>,Level*,mc_boost::shared_ptr<LivingEntity>,int))0x02164810)(this, arg1, arg2, arg3, arg4);
    }
    void getUseDuration(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(BowItem*,mc_boost::shared_ptr<ItemInstance>))0x02164CCC)(this, arg1);
    }
    void getUseAnimation(mc_boost::shared_ptr<ItemInstance const> arg1)
    {
        ((void(*)(BowItem*,mc_boost::shared_ptr<ItemInstance const>))0x02164CD8)(this, arg1);
    }
    void fjUseWithProjectile(Level *arg1, mc_boost::shared_ptr<Player> arg2, InteractionHand::EInteractionHand arg3, mc_boost::shared_ptr<ItemInstance> arg4)
    {
        ((void(*)(BowItem*,Level*,mc_boost::shared_ptr<Player>,InteractionHand::EInteractionHand,mc_boost::shared_ptr<ItemInstance>))0x02164CE0)(this, arg1, arg2, arg3, arg4);
    }
    void use(Level *arg1, mc_boost::shared_ptr<Player> arg2, InteractionHand::EInteractionHand arg3)
    {
        ((void(*)(BowItem*,Level*,mc_boost::shared_ptr<Player>,InteractionHand::EInteractionHand))0x021650A8)(this, arg1, arg2, arg3);
    }
    void getEnchantmentValue()
    {
        ((void(*)(BowItem*))0x02165308)(this);
    }
    void registerIcons(IconRegister *arg1)
    {
        ((void(*)(BowItem*,IconRegister*))0x02165310)(this, arg1);
    }
    TextureAtlasSprite *getDrawnIcon(int arg1)
    {
        return ((TextureAtlasSprite*(*)(BowItem*,int))0x021653B8)(this, arg1);
    }
    int GetOverrideCount()
    {
        return ((int(*)(BowItem*))0x021653C8)(this);
    }
    void GetOverrideCountColour()
    {
        ((void(*)(BowItem*))0x021653D0)(this);
    }
    void GetOverrideCountIcon(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(BowItem*,mc_boost::shared_ptr<ItemInstance>))0x021653E0)(this, arg1);
    }
    void GetUseTooltip(ItemTooltipDataHolder const &arg1)
    {
        ((void(*)(BowItem*,ItemTooltipDataHolder const&))0x0216572C)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(BowItem*,bool))0x021A5CD4)(this, disposing);
    }
};
MC_CHECK_SIZE(BowItem, 0x84);

} // namespace mc
