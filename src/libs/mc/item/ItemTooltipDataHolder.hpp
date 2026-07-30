#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/item/InteractionResultHolder.hpp>


// Forward declaration
namespace mc {

class ItemInstance;
class MultiPlayerLevel;
class MultiplayerLocalPlayer;

}

namespace mc {

class ItemTooltipDataHolder {
public:
    static ItemTooltipDataHolder *__ct(void *ptr, mc_boost::shared_ptr<MultiplayerLocalPlayer> arg2, mc_boost::shared_ptr<ItemInstance> arg3, MultiPlayerLevel *arg4, InteractionResult::EInteractionResult arg5) {
        return ((ItemTooltipDataHolder*(*)(void*,mc_boost::shared_ptr<MultiplayerLocalPlayer>,mc_boost::shared_ptr<ItemInstance>,MultiPlayerLevel*,InteractionResult::EInteractionResult))0x0339952C)(ptr, arg2, arg3, arg4, arg5);
    }
    ItemTooltipDataHolder(mc_boost::shared_ptr<MultiplayerLocalPlayer> arg1, mc_boost::shared_ptr<ItemInstance> arg2, MultiPlayerLevel *arg3, InteractionResult::EInteractionResult arg4) {
        ((void(*)(ItemTooltipDataHolder*,mc_boost::shared_ptr<MultiplayerLocalPlayer>,mc_boost::shared_ptr<ItemInstance>,MultiPlayerLevel*,InteractionResult::EInteractionResult))0x0339952C)(this, arg1, arg2, arg3, arg4);
    }
    void __dt(bool disposing = false) {
        ((void(*)(ItemTooltipDataHolder*,bool))0x033DA1DC)(this, disposing);
    }
    ~ItemTooltipDataHolder() {
        ((void(*)(ItemTooltipDataHolder*))0x033DA1DC)(this);
    }
};

}