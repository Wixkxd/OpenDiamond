#pragma once

#include "Container.hpp"
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/util/not_null_ptr.hpp>

#include <cstdint>

namespace mc
{

class CompoundTag;
class ListTag;
class Block;
class Player;
class Item;
class BlockState;
class Level;

class Inventory : public Container
{
public:
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    not_null_ptr<ItemInstance> *armor;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;
    not_null_ptr<ItemInstance> *offHand_;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    unsigned int field_0x54;
    unsigned int field_0x58;
    unsigned int field_0x5C;
    unsigned int field_0x60;
    unsigned int field_0x64;
    unsigned int field_0x68;
    unsigned int currentItem;
    unsigned int field_0x70;
    unsigned int field_0x74;
    unsigned int field_0x78;
    unsigned int field_0x7C;
    unsigned int field_0x80;
    unsigned int updateCount;
    unsigned int field_0x88;
    unsigned int field_0x8C;

    not_null_ptr<ItemInstance> offHand();
    not_null_ptr<ItemInstance> offHand_OB();
    
    void getName(const mstd::wstring &name)
    {
        ((void(*)(Inventory*,const mstd::wstring&))0x02477AFC)(this, name);
    }
    void getCustomName(const mstd::wstring &name)
    {
        ((void(*)(Inventory*,const mstd::wstring&))0x02477BC4)(this, name);
    }
    bool hasCustomName()
    {
        return ((bool(*)(Inventory*))0x02477C70)(this);
    }
    void getDisplayName(const mstd::wstring &name)
    {
        ((void(*)(Inventory*,const mstd::wstring&))0x02477C8C)(this, name);
    }
    static Inventory *__ct(Inventory *ptr, Player *arg2)
    {
        return ((Inventory*(*)(Inventory*,Player*))0x0249701C)(ptr, arg2);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Inventory*,bool))0x02497B48)(this, disposing);
    }
    static bool isHotbarSlot(int slot)
    {
        return ((bool(*)(int))0x02497F5C)(slot);
    }
    not_null_ptr<ItemInstance> getSelected()
    {
        return ((not_null_ptr<ItemInstance>(*)(Inventory*))0x02497F7C)(this);
    }
    static int getSelectionSize()
    {
        return ((int(*)())0x02497FEC)();
    }
    bool isSameItem(not_null_ptr<ItemInstance> arg1, not_null_ptr<ItemInstance> arg2, bool arg3)
    {
        return ((bool(*)(Inventory*,not_null_ptr<ItemInstance>,not_null_ptr<ItemInstance>,bool))0x02497FF4)(this, arg1, arg2, arg3);
    }
    bool hasRemainingSpaceForItem(not_null_ptr<ItemInstance> arg1, not_null_ptr<ItemInstance> arg2, bool arg3)
    {
        return ((bool(*)(Inventory*,not_null_ptr<ItemInstance>,not_null_ptr<ItemInstance>,bool))0x024981D4)(this, arg1, arg2, arg3);
    }
    int getFreeSlot()
    {
        return ((int(*)(Inventory*))0x0249855C)(this);
    }
    bool hasPickedItem()
    {
        return ((bool(*)(Inventory*))0x02498A20)(this);
    }
    int findSlotMatchingItem(not_null_ptr<ItemInstance> arg1, bool arg2)
    {
        return ((int(*)(Inventory*,not_null_ptr<ItemInstance>,bool))0x02498A34)(this, arg1, arg2);
    }
    int getSuitableHotbarSlot()
    {
        return ((int(*)(Inventory*))0x02498CB4)(this);
    }
    void pickSlot(int slot)
    {
        ((void(*)(Inventory*,int))0x024991F8)(this, slot);
    }
    void setPickedItem(not_null_ptr<ItemInstance> arg1)
    {
        ((void(*)(Inventory*,not_null_ptr<ItemInstance>))0x024994CC)(this, arg1);
    }
    int findSlotMatchingUnusedItem(not_null_ptr<ItemInstance> arg1)
    {
        return ((int(*)(Inventory*,not_null_ptr<ItemInstance>))0x024998E0)(this, arg1);
    }
    void swapPaint(int arg1)
    {
        ((void(*)(Inventory*,int))0x02499D98)(this, arg1);
    }
    void clearInventory(Item *arg1, int arg2, int arg3, CompoundTag *arg4)
    {
        ((void(*)(Inventory*,Item*,int,int,CompoundTag*))0x02499DF0)(this, arg1, arg2, arg3, arg4);
    }
    void getSlotWithRemainingSpace(not_null_ptr<ItemInstance> arg1)
    {
        ((void(*)(Inventory*,not_null_ptr<ItemInstance>))0x0249A7A8)(this, arg1);
    }
    void addResource(int arg1, not_null_ptr<ItemInstance> arg2)
    {
        ((void(*)(Inventory*,int,not_null_ptr<ItemInstance>))0x0249ACBC)(this, arg1, arg2);
    }
    void addResource(not_null_ptr<ItemInstance> arg1)
    {
        ((void(*)(Inventory*,not_null_ptr<ItemInstance>))0x0249B898)(this, arg1);
    }
    void tick()
    {
        ((void(*)(Inventory*))0x0249BBF4)(this);
    }
    bool add(int arg1, not_null_ptr<ItemInstance> arg2)
    {
        return ((bool(*)(Inventory*,int,not_null_ptr<ItemInstance>))0x0249C0D4)(this, arg1, arg2);
    }
    bool add(not_null_ptr<ItemInstance> arg1)
    {
        return ((bool(*)(Inventory*,not_null_ptr<ItemInstance>))0x0249D300)(this, arg1);
    }
    void placeItemBackInInventory(Level *arg1, not_null_ptr<ItemInstance> arg2)
    {
        ((void(*)(Inventory*,Level*,not_null_ptr<ItemInstance>))0x0249D3FC)(this, arg1, arg2);
    }
    void removeItem(unsigned int arg1, int slot)
    {
        ((void(*)(Inventory*,unsigned int,int))0x0249DE20)(this, arg1, slot);
    }
    void removeItem(not_null_ptr<ItemInstance> arg1, unsigned int slot)
    {
        ((void(*)(Inventory*,not_null_ptr<ItemInstance>, unsigned int))0x0249E468)(this, arg1, slot);
    }
    void removeItemNoUpdate(int arg1)
    {
        ((void(*)(Inventory*,int))0x0249E84C)(this, arg1);
    }
    void setItem(unsigned int arg1, not_null_ptr<ItemInstance> arg2)
    {
        ((void(*)(Inventory*,unsigned int,not_null_ptr<ItemInstance>))0x0249EFAC)(this, arg1, arg2);
    }
    void getDestroySpeed(BlockState const *arg1)
    {
        ((void(*)(Inventory*,BlockState const*))0x0249F4D8)(this, arg1);
    }
    void save(ListTag *arg1)
    {
        ((void(*)(Inventory*,ListTag*))0x0249F5FC)(this, arg1);
    }
    void load(ListTag *arg1)
    {
        ((void(*)(Inventory*,ListTag*))0x0249FB30)(this, arg1);
    }
    int getContainerSize()
    {
        return ((int(*)(Inventory*))0x024A0600)(this);
    }
    bool isEmpty()
    {
        return ((bool(*)(Inventory*))0x024A0618)(this);
    }
    void getItem(not_null_ptr<ItemInstance> &item, unsigned int slot)
    {
        ((void(*)(Inventory*,not_null_ptr<ItemInstance>&,int))0x024A0B9C)(this, item, slot);
    }
    void getItem_OB(not_null_ptr<ItemInstance> &item, unsigned int slot);
    not_null_ptr<ItemInstance> getItem(unsigned int slot)
    {
        not_null_ptr<ItemInstance> item;
        getItem(item, slot);
        return item;
    }
    not_null_ptr<ItemInstance> getItem_OB(unsigned int slot);
    int getMaxStackSize()
    {
        return ((int(*)(Inventory*))0x024A100C)(this);
    }
    bool canDestroy(BlockState const *arg1)
    {
        return ((bool(*)(Inventory*,BlockState const*))0x024A1014)(this, arg1);
    }
    void getArmor(not_null_ptr<ItemInstance> &item, int slot)
    {
        ((void(*)(Inventory*,not_null_ptr<ItemInstance>&,int))0x024A1270)(this, item, slot);
    }
    void getArmor_OB(not_null_ptr<ItemInstance> &item, int slot);
    not_null_ptr<ItemInstance> getArmor(int slot)
    {
        not_null_ptr<ItemInstance> item;
        getArmor(item, slot);
        return item;
    }
    not_null_ptr<ItemInstance> getArmor_OB(int slot);
    void hurtArmor(float arg1)
    {
        ((void(*)(Inventory*,float))0x024A133C)(this, arg1);
    }
    void dropAll()
    {
        ((void(*)(Inventory*))0x024A1878)(this);
    }
    void setChanged()
    {
        ((void(*)(Inventory*))0x024A20E8)(this);
    }
    void setCarried(not_null_ptr<ItemInstance> arg1)
    {
        ((void(*)(Inventory*,not_null_ptr<ItemInstance>))0x024A20F8)(this, arg1);
    }
    void getCarried()
    {
        ((void(*)(Inventory*))0x024A22D8)(this);
    }
    void stillValid(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(Inventory*,mc_boost::shared_ptr<Player>))0x024A2398)(this, arg1);
    }
    void startOpen(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(Inventory*,mc_boost::shared_ptr<Player>))0x024A24C0)(this, arg1);
    }
    void stopOpen(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(Inventory*,mc_boost::shared_ptr<Player>))0x024A24C4)(this, arg1);
    }
    bool canPlaceItem(int arg1, not_null_ptr<ItemInstance> arg2)
    {
        return ((bool(*)(Inventory*,int,not_null_ptr<ItemInstance>))0x024A24C8)(this, arg1, arg2);
    }
    void replaceWith(mc_boost::shared_ptr<Inventory> arg1)
    {
        ((void(*)(Inventory*,mc_boost::shared_ptr<Inventory>))0x024A24D0)(this, arg1);
    }
    void replaceWith_NONRECURSIVE(mc_boost::shared_ptr<Inventory> arg1)
    {
        ((void(*)(Inventory*,mc_boost::shared_ptr<Inventory>))0x024A2674)(this, arg1);
    }
    void getContainerData(int arg1)
    {
        ((void(*)(Inventory*,int))0x024A2C80)(this, arg1);
    }
    void setContainerData(int arg1, int arg2)
    {
        ((void(*)(Inventory*,int,int))0x024A2C88)(this, arg1, arg2);
    }
    int getContainerDataCount()
    {
        return ((int(*)(Inventory*))0x024A2C8C)(this);
    }
    void clearContent()
    {
        ((void(*)(Inventory*))0x024A2C94)(this);
    }
    int countMatches(not_null_ptr<ItemInstance> item)
    {
        return ((int(*)(Inventory*,not_null_ptr<ItemInstance>))0x024A2FF0)(this, item);
    }
    int countMatchesWithTags(not_null_ptr<ItemInstance> item);
    void OnRemove(int arg1)
    {
        ((void(*)(Inventory*,int))0x024A31BC)(this, arg1);
    }
    void PrintContents()
    {
        ((void(*)(Inventory*))0x024A34D8)(this);
    }
    int getSlot(Item *arg1, int arg2, CompoundTag *arg3)
    {
        return ((int(*)(Inventory*,Item*,int,CompoundTag*))0x024A360C)(this, arg1, arg2, arg3);
    }
    bool removeResource(Item *arg1, bool arg2)
    {
        return ((bool(*)(Inventory*,Item*,bool))0x024A3C9C)(this, arg1, arg2);
    }
    bool removeResource(Item *arg1, int arg2, bool arg3)
    {
        return ((bool(*)(Inventory*,Item*,int,bool))0x024A3DA0)(this, arg1, arg2, arg3);
    }
    bool removeResources(not_null_ptr<ItemInstance> arg1)
    {
        return ((bool(*)(Inventory*,not_null_ptr<ItemInstance>))0x024A3EA0)(this, arg1);
    }
    bool removeResourcesWithTags(not_null_ptr<ItemInstance> arg1)
    {
        return ((bool(*)(Inventory*,not_null_ptr<ItemInstance>))0x024A42C4)(this, arg1);
    }
    void getResourceItem(Item *arg1)
    {
        ((void(*)(Inventory*,Item*))0x024A452C)(this, arg1);
    }
    void getResourceItem(Item *arg1, int arg2)
    {
        ((void(*)(Inventory*,Item*,int))0x024A4650)(this, arg1, arg2);
    }
    void getResourceItem(Item *arg1, int arg2, CompoundTag *arg3)
    {
        ((void(*)(Inventory*,Item*,int,CompoundTag*))0x024A4778)(this, arg1, arg2, arg3);
    }
    bool hasResource(Item *arg1)
    {
        return ((bool(*)(Inventory*,Item*))0x024A489C)(this, arg1);
    }


    //     mcTable.new_usertype<Inventory>
    //     (
    //         "Inventory",
    //         "getOffHandItem", [](Inventory *this__){ return this__->offHand().get(); },
    //         "getSelected", [](Inventory *this__){ return this__->getSelected().get(); },
    //         "getFreeSlot", &Inventory::getFreeSlot,
    //         "hasPickedItem", &Inventory::hasPickedItem,
    //         "pickSlot", &Inventory::pickSlot,
    //         "isEmpty", &Inventory::isEmpty,
    //         "getItem", [](Inventory *this__, int slot){ not_null_ptr<ItemInstance> item = nullptr; this__->getItem(item, slot); return item.get(); },
    //         "getArmor", [](Inventory *this__, int slot){ not_null_ptr<ItemInstance> item = nullptr; this__->getArmor(item, slot); return item.get(); },
    //         "dropAll", &Inventory::dropAll,
    //         "getCarried", [](Inventory *this__){ not_null_ptr<ItemInstance> item = nullptr; this__->getCarried(item); return item.get(); },
    //         "setCarried", [](Inventory *this__, ItemInstance *item){ this__->setCarried(item); },
    //         "clearContent", &Inventory::clearContent,
    //         "add_index", [](Inventory *this__, int slot, ItemInstance *item){ not_null_ptr<ItemInstance> i = item; this__->add(slot, i); },
    //         "add", [](Inventory *this__, ItemInstance *item){ not_null_ptr<ItemInstance> i = item; this__->add(i); },
    //         "setItem", [](Inventory *this__, int slot, ItemInstance *item){ not_null_ptr<ItemInstance> i = item; this__->setItem(slot, &i); },
    //         "selectedSlot", &Inventory::currentItem
    //     );
    // }
};

} // namespace mc
