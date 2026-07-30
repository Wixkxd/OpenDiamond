#pragma once

#include "AbstractContainerMenu.hpp"

namespace mc
{

class Merchant;

class MerchantMenu : public AbstractContainerMenu
{
public:
    mc_boost::shared_ptr<Merchant> merchant;
    unsigned int field_0xA0;
    unsigned int field_0xA4;
    unsigned int field_0xA8;

    static MerchantMenu *__ct(MerchantMenu *ptr, mc_boost::shared_ptr<Inventory> arg2, mc_boost::shared_ptr<Merchant> arg3, Level *arg4)
    {
        return ((MerchantMenu*(*)(MerchantMenu*,mc_boost::shared_ptr<Inventory>,mc_boost::shared_ptr<Merchant>,Level*))0x026260A8)(ptr, arg2, arg3, arg4);
    }
    void *getTradeContainer() // returns mc_boost::shared_ptr<MerchantContainer>
    {
        return ((void*(*)(MerchantMenu*))0x026270A4)(this);
    }
    void slotsChanged()
    {
        ((void(*)(MerchantMenu*))0x02627FC8)(this);
    }
    void setSelectionHint(int arg1)
    {
        ((void(*)(MerchantMenu*,int))0x02628064)(this, arg1);
    }
    void stillValid(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(MerchantMenu*,mc_boost::shared_ptr<Player>))0x026280E8)(this, arg1);
    }
    void quickMoveStack(mc_boost::shared_ptr<Player> arg1, int arg2)
    {
        ((void(*)(MerchantMenu*,mc_boost::shared_ptr<Player>,int))0x02628208)(this, arg1, arg2);
    }
    void removed(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(MerchantMenu*,mc_boost::shared_ptr<Player>))0x026297F4)(this, arg1);
    }
    void getMerchant(mc_boost::shared_ptr<Merchant> &result)
    {
        ((void(*)(MerchantMenu*,mc_boost::shared_ptr<Merchant>&))0x0262A0BC)(this, result);
    }
    mc_boost::shared_ptr<Merchant> getMerchant()
    {
        mc_boost::shared_ptr<Merchant> result;
        getMerchant(result);
        return result;
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(MerchantMenu*,bool))0x026C2F94)(this, disposing);
    }
};
MC_CHECK_SIZE(MerchantMenu, 0xAC);

} // namespace mc
