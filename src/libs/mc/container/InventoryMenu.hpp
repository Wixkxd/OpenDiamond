#pragma once
#include "../internal/boost/shared_ptr.hpp"
#include "AbstractContainerMenu.hpp"
#include "../container/Container.hpp"

namespace mc
{

class ItemInstance;
class Inventory;
class Player;
class Slot;

class InventoryMenu : public AbstractContainerMenu {
public:
    class OffhandSlot {
    public:
        static OffhandSlot *__ct(void *ptr, mc_boost::shared_ptr<Container> arg2, int arg3, int arg4, int arg5) {
            return ((OffhandSlot*(*)(void*,mc_boost::shared_ptr<Container>,int,int,int))0x024F83F8)(ptr, arg2, arg3, arg4, arg5);
        }
        OffhandSlot(mc_boost::shared_ptr<Container> arg1, int arg2, int arg3, int arg4) {
            ((void(*)(OffhandSlot*,mc_boost::shared_ptr<Container>,int,int,int))0x024F83F8)(this, arg1, arg2, arg3, arg4);
        }
        void mayPlace(mc_boost::shared_ptr<ItemInstance> arg1) {
            return ((void(*)(OffhandSlot*,mc_boost::shared_ptr<ItemInstance>))0x024FD6DC)(this, arg1);
        }
        void __dt(bool disposing = false) {
            ((void(*)(OffhandSlot*,bool))0x0252E744)(this, disposing);
        }
        ~OffhandSlot() {
            ((void(*)(OffhandSlot*))0x0252E744)(this);
        }
    };

    static void staticCtor() {
        return ((void(*)())0x024F820C)();
    }
    void _init(mc_boost::shared_ptr<Inventory> arg1, bool arg2) {
        return ((void(*)(InventoryMenu*,mc_boost::shared_ptr<Inventory>,bool))0x024F8534)(this, arg1, arg2);
    }
    static InventoryMenu *__ct(void *ptr, mc_boost::shared_ptr<Inventory> arg2, bool arg3, Player *arg4) {
        return ((InventoryMenu*(*)(void*,mc_boost::shared_ptr<Inventory>,bool,Player*))0x024F9594)(ptr, arg2, arg3, arg4);
    }
    InventoryMenu(mc_boost::shared_ptr<Inventory> arg1, bool arg2, Player *arg3) {
        ((void(*)(InventoryMenu*,mc_boost::shared_ptr<Inventory>,bool,Player*))0x024F9594)(this, arg1, arg2, arg3);
    }
    void slotsChanged() {
        return ((void(*)(InventoryMenu*))0x024F9738)(this);
    }
    void removed(mc_boost::shared_ptr<Player> arg1) {
        return ((void(*)(InventoryMenu*,mc_boost::shared_ptr<Player>))0x024F9F04)(this, arg1);
    }
    void stillValid(mc_boost::shared_ptr<Player> arg1) {
        return ((void(*)(InventoryMenu*,mc_boost::shared_ptr<Player>))0x024FA29C)(this, arg1);
    }
    void quickMoveStack(mc_boost::shared_ptr<Player> arg1, int arg2) {
        return ((void(*)(InventoryMenu*,mc_boost::shared_ptr<Player>,int))0x024FA2A4)(this, arg1, arg2);
    }
    void mayCombine(Slot *arg1, mc_boost::shared_ptr<ItemInstance> arg2) {
        return ((void(*)(InventoryMenu*,Slot*,mc_boost::shared_ptr<ItemInstance>))0x024FCF14)(this, arg1, arg2);
    }
    bool canTakeItemForPickAll(mc_boost::shared_ptr<ItemInstance> arg1, Slot *arg2) {
        return ((bool(*)(InventoryMenu*,mc_boost::shared_ptr<ItemInstance>,Slot*))0x024FD014)(this, arg1, arg2);
    }
    //void clicked(int arg1, int arg2, ClickType::eClickType arg3, mc_boost::shared_ptr<Player> arg4) {
    //    return ((void(*)(InventoryMenu*,int,int,ClickType::eClickType,mc_boost::shared_ptr<Player>))0x024FD13C)(this, arg1, arg2, arg3, arg4);
    //}
    void __dt(bool disposing = false) {
        ((void(*)(InventoryMenu*,bool))0x0252E5B0)(this, disposing);
    }
    ~InventoryMenu() {
        ((void(*)(InventoryMenu*))0x0252E5B0)(this);
    }

};

}