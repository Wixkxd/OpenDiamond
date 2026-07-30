#pragma once

#include <libs/mc/internal/std/string.hpp>

#include "Container.hpp"

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc
{

class AbstractContainerMenu;
class ItemInstance;
class Player;

class CraftingContainer : public Container
{
public:
    unsigned int containerSize;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;

    void getName(mstd::wstring &name)
    {
        ((void(*)(CraftingContainer*,mstd::wstring&))0x0220C6D4)(this, name);
    }
    void getCustomName(mstd::wstring &name)
    {
        ((void(*)(CraftingContainer*,mstd::wstring&))0x0220C780)(this, name);
    }
    bool hasCustomName()
    {
        return ((bool(*)(CraftingContainer*))0x0220C82C)(this);
    }
    void getDisplayName(mstd::wstring &name)
    {
        ((void(*)(CraftingContainer*,mstd::wstring&))0x0220C848)(this, name);
    }
    static CraftingContainer *__ct(CraftingContainer *ptr, AbstractContainerMenu *arg2, unsigned int arg3, unsigned int arg4)
    {
        return ((CraftingContainer*(*)(CraftingContainer*,AbstractContainerMenu*,unsigned int,unsigned int))0x02231F0C)(ptr, arg2, arg3, arg4);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(CraftingContainer*,bool))0x02232038)(this, disposing);
    }
    void getContainerSize()
    {
        ((void(*)(CraftingContainer*))0x0223218C)(this); // return this->containerSize;
    }
    bool isEmpty()
    {
        return ((bool(*)(CraftingContainer*))0x02232194)(this);
    }
    void getItem(mc_boost::shared_ptr<ItemInstance> &result, unsigned int arg1)
    {
        ((void(*)(CraftingContainer*,mc_boost::shared_ptr<ItemInstance>&,unsigned int))0x0223238C)(this, result, arg1);
    }
    void getItem(mc_boost::shared_ptr<ItemInstance> &result, unsigned int arg1, unsigned int arg2)
    {
        ((void(*)(CraftingContainer*,mc_boost::shared_ptr<ItemInstance>&,unsigned int,unsigned int))0x02232544)(this, result, arg1, arg2);
    }
    void removeItemNoUpdate(int arg1)
    {
        ((void(*)(CraftingContainer*,int))0x02232988)(this, arg1);
    }
    void removeItem(unsigned int arg1, int arg2)
    {
        ((void(*)(CraftingContainer*,unsigned int,int))0x02232D4C)(this, arg1, arg2);
    }
    void setItem(unsigned int arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        ((void(*)(CraftingContainer*,unsigned int,mc_boost::shared_ptr<ItemInstance>))0x02232FE8)(this, arg1, arg2);
    }
    unsigned int getMaxStackSize()
    {
        return ((unsigned int(*)(CraftingContainer*))0x02233114)(this); // return 0x40;
    }
    void setChanged()
    {
        ((void(*)(CraftingContainer*))0x0223311C)(this);
    }
    void stillValid(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(CraftingContainer*,mc_boost::shared_ptr<Player>))0x02233120)(this, arg1);
    }
    void startOpen(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(CraftingContainer*,mc_boost::shared_ptr<Player>))0x02233128)(this, arg1);
    }
    void stopOpen(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(CraftingContainer*,mc_boost::shared_ptr<Player>))0x0223312C)(this, arg1);
    }
    bool canPlaceItem(int arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        return ((bool(*)(CraftingContainer*,int,mc_boost::shared_ptr<ItemInstance>))0x02233130)(this, arg1, arg2);
    }
    void getContainerData(int arg1)
    {
        ((void(*)(CraftingContainer*,int))0x02233138)(this, arg1);
    }
    void setContainerData(int arg1, int arg2)
    {
        ((void(*)(CraftingContainer*,int,int))0x02233140)(this, arg1, arg2);
    }
    int getContainerDataCount()
    {
        return ((int(*)(CraftingContainer*))0x02233144)(this);
    }
    void clearContent()
    {
        ((void(*)(CraftingContainer*))0x0223314C)(this);
    }
    void getHeight()
    {
        ((void(*)(CraftingContainer*))0x02233290)(this);
    }
    void getWidth()
    {
        ((void(*)(CraftingContainer*))0x02233298)(this);
    }
};
MC_CHECK_SIZE(CraftingContainer, 0x28);

} // namespace mc
