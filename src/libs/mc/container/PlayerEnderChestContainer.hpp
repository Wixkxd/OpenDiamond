#pragma once

#include "SimpleContainer.hpp"

namespace mc
{

class PlayerEnderChestContainer : public SimpleContainer
{
public:
    unsigned int field_0x64;
    unsigned int field_0x68;

    void __dt(bool disposing = true)
    {
        ((void(*)(PlayerEnderChestContainer*,bool))0x026D2038)(this, disposing);
    }
    void stillValid(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(PlayerEnderChestContainer*,mc_boost::shared_ptr<Player>))0x026D2240)(this, arg1);
    }
    void startOpen(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(PlayerEnderChestContainer*,mc_boost::shared_ptr<Player>))0x026D2484)(this, arg1);
    }
    void stopOpen(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(PlayerEnderChestContainer*,mc_boost::shared_ptr<Player>))0x026D2584)(this, arg1);
    }
    static PlayerEnderChestContainer *__ct(PlayerEnderChestContainer *ptr)
    {
        return ((PlayerEnderChestContainer*(*)(PlayerEnderChestContainer*))0x02708C28)(ptr);
    }
    void getContainerType()
    {
        ((void(*)(PlayerEnderChestContainer*))0x02708EC8)(this);
    }
    void setActiveChest(mc_boost::shared_ptr<EnderChestBlockEntity> arg1)
    {
        ((void(*)(PlayerEnderChestContainer*,mc_boost::shared_ptr<EnderChestBlockEntity>))0x02708ED0)(this, arg1);
    }
    void setItemsByTag(ListTag *arg1)
    {
        ((void(*)(PlayerEnderChestContainer*,ListTag*))0x02708FC8)(this, arg1);
    }
    void createTag()
    {
        ((void(*)(PlayerEnderChestContainer*))0x02709588)(this);
    }
    void GetNetworkNameData()
    {
        ((void(*)(PlayerEnderChestContainer*))0x0270985C)(this);
    }
};
MC_CHECK_SIZE(PlayerEnderChestContainer, 0x6C);

} // namespace mc
