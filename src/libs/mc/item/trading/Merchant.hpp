#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/common.h>
#include <libs/mc/internal/ghs/VTable.hpp>

namespace mc
{

class Merchant;
class MerchantRecipe;
class MerchantRecipeList;
class Player;
class Villager;

} // namespace mc

namespace mc_vtbl
{

struct VTable_GHS_Merchant_Functions
{
    MC_VFUNC(void, mc::Merchant, __ghs_thunk__xfffff8b8____dt__8VillagerFv);
    MC_VFUNC(void, mc::Merchant, __ghs_thunk__xfffff8b8__setTradingPlayer__8VillagerFRCQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::Merchant, __ghs_thunk__xfffff8b8__getTradingPlayer__8VillagerFv);
    MC_VFUNC(mc::MerchantRecipeList*, mc::Merchant, __ghs_thunk__xfffff8b8__getOffers__8VillagerFRCQ2_5boost25shared_ptr__tm__8_6Player, mc_boost::shared_ptr<mc::Player> const&);
    MC_VFUNC(void, mc::Merchant, __ghs_thunk__xfffff8b8__overrideOffers__8VillagerFP18MerchantRecipeList);
    MC_VFUNC(void, mc::Merchant, __ghs_thunk__xfffff8b8__notifyTrade__8VillagerFP14MerchantRecipe, mc::MerchantRecipe*);
    MC_VFUNC(void, mc::Merchant, __ghs_thunk__xfffff8b8__notifyTradeUpdated__8VillagerFRC35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Merchant, __ghs_thunk__xfffff8b8__getDisplayName__8VillagerFv);
    MC_VFUNC(void, mc::Merchant, __ghs_thunk__xfffff8b8__isAvailableToTrade__8VillagerFv);
    MC_VFUNC(void, mc::Merchant, __ghs_thunk__xfffff8b8__getLevel__8VillagerFv);
    MC_VFUNC(void, mc::Merchant, __ghs_thunk__xfffff8b8__getPosition__8VillagerFv);
};

struct VTable_GHS_Merchant : public mc_ghs::VTable, public VTable_GHS_Merchant_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class Merchant
{
public:
    mc_ghs::VTable *vtableGhs;
    unsigned int field_0x4;

    mc_vtbl::VTable_GHS_Merchant *getVTableGhs()
    {
        return reinterpret_cast<mc_vtbl::VTable_GHS_Merchant*>(vtableGhs);
    }
    
    void __dt(bool disposing = true)
    {
        ((void(*)(Merchant*,bool))0x02281704)(this, disposing);
    }

    void invoke___dt() { getVTableGhs()->__ghs_thunk__xfffff8b8____dt__8VillagerFv(this); }
    void invoke_setTradingPlayer() { getVTableGhs()->__ghs_thunk__xfffff8b8__setTradingPlayer__8VillagerFRCQ2_5boost25shared_ptr__tm__8_6Player(this); }
    void invoke_getTradingPlayer() { getVTableGhs()->__ghs_thunk__xfffff8b8__getTradingPlayer__8VillagerFv(this); }
    MerchantRecipeList *invoke_getOffers(mc_boost::shared_ptr<Player> const &arg1) { return getVTableGhs()->__ghs_thunk__xfffff8b8__getOffers__8VillagerFRCQ2_5boost25shared_ptr__tm__8_6Player(this, arg1); }
    void invoke_overrideOffers() { getVTableGhs()->__ghs_thunk__xfffff8b8__overrideOffers__8VillagerFP18MerchantRecipeList(this); }
    void invoke_notifyTrade(MerchantRecipe *arg1) { getVTableGhs()->__ghs_thunk__xfffff8b8__notifyTrade__8VillagerFP14MerchantRecipe(this, arg1); }
    void invoke_notifyTradeUpdated() { getVTableGhs()->__ghs_thunk__xfffff8b8__notifyTradeUpdated__8VillagerFRC35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_getDisplayName() { getVTableGhs()->__ghs_thunk__xfffff8b8__getDisplayName__8VillagerFv(this); }
    void invoke_isAvailableToTrade() { getVTableGhs()->__ghs_thunk__xfffff8b8__isAvailableToTrade__8VillagerFv(this); }
    void invoke_getLevel() { getVTableGhs()->__ghs_thunk__xfffff8b8__getLevel__8VillagerFv(this); }
    void invoke_getPosition() { getVTableGhs()->__ghs_thunk__xfffff8b8__getPosition__8VillagerFv(this); }
};
MC_CHECK_SIZE(Merchant, 0x8);

} // namespace mc
