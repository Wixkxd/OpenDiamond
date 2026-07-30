#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/vector.hpp>
#include <libs/mc/internal/ghs/VTable.hpp>

#include <unordered_set>

namespace mc
{

class AbstractContainerMenu;
class BlockEntity;
class Container;
class Inventory;
class ItemInstance;
class Level;
class Player;
class Slot;

} // namespace mc

namespace mc_vtbl
{

struct VTable_AbstractContainerMenu_Functions
{
    MC_VFUNC(void, mc::AbstractContainerMenu, __dt__Fv, bool);
    MC_VFUNC(void, mc::AbstractContainerMenu, addSlotListener__FPQ2_29net_minecraft_world_inventory17ContainerListener);
    MC_VFUNC(void, mc::AbstractContainerMenu, removeSlotListener__FPQ2_29net_minecraft_world_inventory17ContainerListener);
    MC_VFUNC(mstd::vector<mc_boost::shared_ptr<mc::ItemInstance>>*, mc::AbstractContainerMenu, getItems__Fv);
    MC_VFUNC(void, mc::AbstractContainerMenu, sendData__FiT1, int, int);
    MC_VFUNC(void, mc::AbstractContainerMenu, broadcastChanges__Fv);
    MC_VFUNC(void, mc::AbstractContainerMenu, needsRendered__Fv);
    MC_VFUNC(void, mc::AbstractContainerMenu, clickMenuButton__FQ2_5boost25shared_ptr__tm__8_6Playeri, mc_boost::shared_ptr<mc::Player>, int);
    MC_VFUNC(void, mc::AbstractContainerMenu, getSlotFor__FQ2_5boost29shared_ptr__tm__11_9Containeri, mc_boost::shared_ptr<mc::Container>, int);
    MC_VFUNC(void, mc::AbstractContainerMenu, getSlot__Fi, int);
    MC_VFUNC(void, mc::AbstractContainerMenu, getAllItems__FiT1, int, int);
    MC_VFUNC(void, mc::AbstractContainerMenu, takeAll__FQ2_5boost25shared_ptr__tm__8_6PlayeriN22, mc_boost::shared_ptr<mc::Player>, int, int, int);
    MC_VFUNC(void, mc::AbstractContainerMenu, quickMoveStack__FQ2_5boost25shared_ptr__tm__8_6Playeri, mc_boost::shared_ptr<mc::Player>, int);
    MC_VFUNC(void, mc::AbstractContainerMenu, clicked__FiT1Q2_9ClickType10eClickTypeQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::AbstractContainerMenu, mayCombine__FP4Slot35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::AbstractContainerMenu, canTakeItemForPickAll__F35not_null_ptr__tm__15_12ItemInstanceP4Slot);
    MC_VFUNC(void, mc::AbstractContainerMenu, doQuickMoveLoop__Fv);
    MC_VFUNC(void, mc::AbstractContainerMenu, clearContainer__FQ2_5boost25shared_ptr__tm__8_6PlayerP5LevelQ2_5boost29shared_ptr__tm__11_9Container);
    MC_VFUNC(void, mc::AbstractContainerMenu, removed__FQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::AbstractContainerMenu, slotsChanged__Fv);
    MC_VFUNC(void, mc::AbstractContainerMenu, setData__FiT1);
    MC_VFUNC(void, mc::AbstractContainerMenu, __pure_virtual_called);
    MC_VFUNC(void, mc::AbstractContainerMenu, isOverrideResultClick__FiT1);
    MC_VFUNC(void, mc::AbstractContainerMenu, isValidIngredient__F35not_null_ptr__tm__15_12ItemInstancei);
};

struct VTable_AbstractContainerMenu : public mc_ghs::VTable, public VTable_AbstractContainerMenu_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class AbstractContainerMenu
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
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
    unsigned int field_0x6C;
    unsigned int field_0x70;
    unsigned int field_0x74;
    unsigned int field_0x78;
    unsigned int field_0x7C;
    unsigned int field_0x80;
    unsigned int field_0x84;
    unsigned int field_0x88;
    unsigned int field_0x8C;
    unsigned int field_0x90;
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_AbstractContainerMenu *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_AbstractContainerMenu*>(vtable);
    }

    static AbstractContainerMenu *__ct(AbstractContainerMenu *ptr)
    {
        return ((AbstractContainerMenu*(*)(AbstractContainerMenu*))0x0200A11C)(ptr);
    }
    void addSlot(Slot *arg1)
    {
        ((void(*)(AbstractContainerMenu*,Slot*))0x0200B5F0)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(AbstractContainerMenu*,bool))0x02033610)(this, disposing);
    }
    // void addSlotListener(net_minecraft_world_inventory::ContainerListener *arg1)
    // {
    //     ((void(*)(AbstractContainerMenu*,net_minecraft_world_inventory::ContainerListener*))0x02033D04)(this, arg1);
    // }
    // void removeSlotListener(net_minecraft_world_inventory::ContainerListener *arg1)
    // {
    //     ((void(*)(AbstractContainerMenu*,net_minecraft_world_inventory::ContainerListener*))0x02033E38)(this, arg1);
    // }
    mstd::vector<mc_boost::shared_ptr<ItemInstance>> *getItems()
    {
        if (uint32_t val = *(uint32_t *) (*(uint32_t *) (this->field_0x14) + 0x18);
            val < (1u << 28))
            return nullptr;
        
        return ((mstd::vector<mc_boost::shared_ptr<ItemInstance>>*(*)(AbstractContainerMenu*))0x02033EA0)(this);
    }
    void sendData(int arg1, int arg2)
    {
        ((void(*)(AbstractContainerMenu*,int,int))0x02033FE8)(this, arg1, arg2);
    }
    void broadcastChanges()
    {
        ((void(*)(AbstractContainerMenu*))0x020341D0)(this);
    }
    void needsRendered()
    {
        ((void(*)(AbstractContainerMenu*))0x020348A8)(this);
    }
    void clickMenuButton(mc_boost::shared_ptr<Player> arg1, int arg2)
    {
        ((void(*)(AbstractContainerMenu*,mc_boost::shared_ptr<Player>,int))0x02034E94)(this, arg1, arg2);
    }
    void getSlotFor(mc_boost::shared_ptr<Container> arg1, int arg2)
    {
        ((void(*)(AbstractContainerMenu*,mc_boost::shared_ptr<Container>,int))0x02034E9C)(this, arg1, arg2);
    }
    void getSlot(int arg1)
    {
        ((void(*)(AbstractContainerMenu*,int))0x02034FCC)(this, arg1);
    }
    void getAllItems(int arg1, int arg2)
    {
        ((void(*)(AbstractContainerMenu*,int,int))0x020355A8)(this, arg1, arg2);
    }
    void takeAll(mc_boost::shared_ptr<Player> arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(AbstractContainerMenu*,mc_boost::shared_ptr<Player>,int,int,int))0x020358D8)(this, arg1, arg2, arg3, arg4);
    }
    void quickMoveStack(mc_boost::shared_ptr<Player> arg1, int arg2)
    {
        ((void(*)(AbstractContainerMenu*,mc_boost::shared_ptr<Player>,int))0x02035E0C)(this, arg1, arg2);
    }
    static void getQuickcraftHeader(int arg1)
    {
        ((void(*)(int))0x02035F20)(arg1);
    }
    void resetQuickCraft()
    {
        ((void(*)(AbstractContainerMenu*))0x02035FBC)(this);
    }
    static void getQuickcraftType(int arg1)
    {
        ((void(*)(int))0x02035FD8)(arg1);
    }
    static bool isValidQuickcraftType(int arg1, mc_boost::shared_ptr<Player> arg2)
    {
        return ((bool(*)(int,mc_boost::shared_ptr<Player>))0x02035FE0)(arg1, arg2);
    }
    static bool canItemQuickReplace(Slot *arg1, mc_boost::shared_ptr<ItemInstance> arg2, bool arg3)
    {
        return ((bool(*)(Slot*,mc_boost::shared_ptr<ItemInstance>,bool))0x02036084)(arg1, arg2, arg3);
    }
    bool canDragTo(Slot *arg1)
    {
        return ((bool(*)(AbstractContainerMenu*,Slot*))0x020364DC)(this, arg1);
    }
    static int getQuickCraftSlotCount(std::unordered_set<Slot*> *arg1, int arg2, mc_boost::shared_ptr<ItemInstance> arg3, int arg4)
    {
        return ((int(*)(std::unordered_set<Slot*>*,int,mc_boost::shared_ptr<ItemInstance>,int))0x020370A4)(arg1, arg2, arg3, arg4);
    }
    void clicked(int arg1, int arg2, MC_UNDEFINED_TYPE(ClickType::eClickType) arg3, mc_boost::shared_ptr<Player> arg4)
    {
        ((void(*)(AbstractContainerMenu*,int,int,MC_UNDEFINED_TYPE(ClickType::eClickType),mc_boost::shared_ptr<Player>))0x0203733C)(this, arg1, arg2, arg3, arg4);
    }
    void mayCombine(Slot *arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        ((void(*)(AbstractContainerMenu*,Slot*,mc_boost::shared_ptr<ItemInstance>))0x0203EBDC)(this, arg1, arg2);
    }
    bool canTakeItemForPickAll(mc_boost::shared_ptr<ItemInstance> arg1, Slot *arg2)
    {
        return ((bool(*)(AbstractContainerMenu*,mc_boost::shared_ptr<ItemInstance>,Slot*))0x0203EBE4)(this, arg1, arg2);
    }
    void clearContainer(mc_boost::shared_ptr<Player> arg1, Level *arg2, mc_boost::shared_ptr<Container> arg3)
    {
        ((void(*)(AbstractContainerMenu*,mc_boost::shared_ptr<Player>,Level*,mc_boost::shared_ptr<Container>))0x0203EBEC)(this, arg1, arg2, arg3);
    }
    void removed(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(AbstractContainerMenu*,mc_boost::shared_ptr<Player>))0x0203F5E8)(this, arg1);
    }
    void slotsChanged()
    {
        ((void(*)(AbstractContainerMenu*))0x0203FABC)(this);
    }
    void setItem(unsigned int arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        ((void(*)(AbstractContainerMenu*,unsigned int,mc_boost::shared_ptr<ItemInstance>))0x0203FACC)(this, arg1, arg2);
    }
    // void setAll(NonNullList<mc_boost::shared_ptr<ItemInstance>> arg1)
    // {
    //     ((void(*)(AbstractContainerMenu*,NonNullList<mc_boost::shared_ptr<ItemInstance>>))0x0203FBCC)(this, arg1);
    // }
    void setData(int arg1, int arg2)
    {
        ((void(*)(AbstractContainerMenu*,int,int))0x0203FD10)(this, arg1, arg2);
    }
    void backup(mc_boost::shared_ptr<Inventory> arg1)
    {
        ((void(*)(AbstractContainerMenu*,mc_boost::shared_ptr<Inventory>))0x0203FD14)(this, arg1);
    }
    bool isSynched(mc_boost::shared_ptr<Player> arg1)
    {
        return ((bool(*)(AbstractContainerMenu*,mc_boost::shared_ptr<Player>))0x0204013C)(this, arg1);
    }
    void setSynched(mc_boost::shared_ptr<Player> arg1, bool arg2)
    {
        ((void(*)(AbstractContainerMenu*,mc_boost::shared_ptr<Player>,bool))0x02041014)(this, arg1, arg2);
    }
    static void stackAsdAsd(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<ItemInstance>))0x020410A8)(arg1, arg2);
    }
    void moveItemStackTo(mc_boost::shared_ptr<ItemInstance> arg1, int arg2, int arg3, bool arg4, bool arg5, bool arg6)
    {
        ((void(*)(AbstractContainerMenu*,mc_boost::shared_ptr<ItemInstance>,int,int,bool,bool,bool))0x0204127C)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    bool isOverrideResultClick(int arg1, int arg2)
    {
        return ((bool(*)(AbstractContainerMenu*,int,int))0x02042064)(this, arg1, arg2);
    }
    static void getQuickcraftMask(int arg1, int arg2)
    {
        ((void(*)(int,int))0x0204206C)(arg1, arg2);
    }
    static void getRedstoneSignalFromContainer(mc_boost::shared_ptr<Container> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<Container>))0x02042078)(arg1);
    }
    static void getRedstoneSignalFromBlockEntity(mc_boost::shared_ptr<BlockEntity> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<BlockEntity>))0x02042508)(arg1);
    }
    bool isValidIngredient(mc_boost::shared_ptr<ItemInstance> arg1, int arg2)
    {
        return ((bool(*)(AbstractContainerMenu*,mc_boost::shared_ptr<ItemInstance>,int))0x02042674)(this, arg1, arg2);
    }
    void GetQuickCraftItem(int arg1, int arg2)
    {
        ((void(*)(AbstractContainerMenu*,int,int))0x0204267C)(this, arg1, arg2);
    }
    bool IsSmallInventory()
    {
        return ((bool(*)(AbstractContainerMenu*))0x02043780)(this);
    }
    static void matches(AbstractContainerMenu *arg1, AbstractContainerMenu *arg2)
    {
        ((void(*)(AbstractContainerMenu*,AbstractContainerMenu*))0x0204380C)(arg1, arg2);
    }
    void doQuickMoveLoop()
    {
        ((void(*)(AbstractContainerMenu*))0x020B1D3C)(this);
    }

    
    //     mcTable.new_usertype<AbstractContainerMenu>
    //     (
    //         "AbstractContainerMenu",
    //         "getItems", [](AbstractContainerMenu *this__, int index) -> ItemInstance*
    //         {
    //             if(this__->getItems() && index > int(this__->getItems()->size()) - 1) return (*this__->getItems())[index].get(); else return nullptr;
    //         },
    //         "setItem", [](AbstractContainerMenu *this__, int index, ItemInstance *Item){ this__->setItem(index, Item); },
    //         "IsSmallInventory", &AbstractContainerMenu::IsSmallInventory
    //     );
    // }
};
MC_CHECK_SIZE(AbstractContainerMenu, 0x98);

} // namespace mc
