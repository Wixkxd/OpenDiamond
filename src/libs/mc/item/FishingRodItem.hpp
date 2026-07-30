#pragma once

#include "Item.hpp"


namespace mc_boost { template<typename T> class shared_ptr; }

namespace mc
{

class LivingEntity;
class Player;
class MultiplayerLocalPlayer;
class ItemInstance;
class Level;
class IconRegister;
class ItemTooltipDataHolder;

class FishingRodItem : public Item
{
public:
    class FishingRodItem_ItemPropertyFunction
    {
    public:
        void call(mc_boost::shared_ptr<ItemInstance> arg1, Level *arg2, mc_boost::shared_ptr<LivingEntity> arg3)
        {
            ((void(*)(FishingRodItem_ItemPropertyFunction*,mc_boost::shared_ptr<ItemInstance>,Level*,mc_boost::shared_ptr<LivingEntity>))0x02418C54)(this, arg1, arg2, arg3);
        }
    };

    static FishingRodItem *__ct(void *ptr)
    {
        return ((FishingRodItem*(*)(void*))0x0241509C)(ptr);
    }
    bool isHandEquipped()
    {
        return ((bool(*)(FishingRodItem*))0x0241521C)(this);
    }
    bool isMirroredArt()
    {
        return ((bool(*)(FishingRodItem*))0x02415224)(this);
    }
    void use(Level *arg1, mc_boost::shared_ptr<Player> arg2, InteractionHand::EInteractionHand arg3)
    {
        ((void(*)(FishingRodItem*,Level*,mc_boost::shared_ptr<Player>,InteractionHand::EInteractionHand))0x02417588)(this, arg1, arg2, arg3);
    }
    void getEnchantmentValue()
    {
        ((void(*)(FishingRodItem*))0x02418658)(this);
    }
    void registerIcons(IconRegister *arg1)
    {
        ((void(*)(FishingRodItem*,IconRegister*))0x02418A9C)(this, arg1);
    }
    void getEmptyIcon()
    {
        ((void(*)(FishingRodItem*))0x02418C40)(this);
    }
    void GetUseTooltip(ItemTooltipDataHolder const &arg1)
    {
        ((void(*)(FishingRodItem*,ItemTooltipDataHolder const&))0x02418C48)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(FishingRodItem*,bool))0x0246CE64)(this, disposing);
    }
};

} // namespace mc
