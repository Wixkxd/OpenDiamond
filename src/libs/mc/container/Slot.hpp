#pragma once
#include "../internal/boost/shared_ptr.hpp"
#include "../item/ItemInstance.hpp"
#include "../container/Container.hpp"

namespace mc
{

class BlockEntity;
class ItemInstance;
class Player;

class Slot {
public:
    static Slot *__ct(void *ptr, mc_boost::shared_ptr<Container> arg2, int arg3, int arg4, int arg5) {
        return ((Slot*(*)(void*,mc_boost::shared_ptr<Container>,int,int,int))0x028F4D44)(ptr, arg2, arg3, arg4, arg5);
    }
    Slot(mc_boost::shared_ptr<Container> arg1, int arg2, int arg3, int arg4) {
        ((void(*)(Slot*,mc_boost::shared_ptr<Container>,int,int,int))0x028F4D44)(this, arg1, arg2, arg3, arg4);
    }
    void onQuickCraft(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<ItemInstance> arg2) {
        return ((void(*)(Slot*,mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<ItemInstance>))0x028F69D4)(this, arg1, arg2);
    }
    void onQuickCraft(mc_boost::shared_ptr<ItemInstance> arg1, int arg2) {
        return ((void(*)(Slot*,mc_boost::shared_ptr<ItemInstance>,int))0x028F6B7C)(this, arg1, arg2);
    }
    void onSwapCraft(int arg1) {
        return ((void(*)(Slot*,int))0x028F6B80)(this, arg1);
    }
    void checkTakeAchievements(mc_boost::shared_ptr<ItemInstance> arg1) {
        return ((void(*)(Slot*,mc_boost::shared_ptr<ItemInstance>))0x028F6B84)(this, arg1);
    }
    void swap(Slot *arg1) {
        return ((void(*)(Slot*,Slot*))0x028F6B88)(this, arg1);
    }
    void onTake(mc_boost::shared_ptr<Player> arg1, mc_boost::shared_ptr<ItemInstance> arg2) {
        return ((void(*)(Slot*,mc_boost::shared_ptr<Player>,mc_boost::shared_ptr<ItemInstance>))0x028F7A98)(this, arg1, arg2);
    }
    void mayPlace(mc_boost::shared_ptr<ItemInstance> arg1) {
        return ((void(*)(Slot*,mc_boost::shared_ptr<ItemInstance>))0x028F7B78)(this, arg1);
    }
    ItemInstance *getItem() {
        return ((ItemInstance*(*)(Slot*))0x028F7B80)(this);
    }
    bool hasItem() {
        return ((bool(*)(Slot*))0x028F7C08)(this);
    }
    void set(mc_boost::shared_ptr<ItemInstance> arg1) {
        return ((void(*)(Slot*,mc_boost::shared_ptr<ItemInstance>))0x028F7D24)(this, arg1);
    }
    void setChanged() {
        return ((void(*)(Slot*))0x028F7E7C)(this);
    }
    void getMaxStackSize() {
        return ((void(*)(Slot*))0x028F7EF0)(this);
    }
    void getMaxStackSize(mc_boost::shared_ptr<ItemInstance> arg1) {
        return ((void(*)(Slot*,mc_boost::shared_ptr<ItemInstance>))0x028F7F64)(this, arg1);
    }
    void getNoItemIcon() {
        return ((void(*)(Slot*))0x028F7F74)(this);
    }
    void remove(int arg1) {
        return ((void(*)(Slot*,int))0x028F8004)(this, arg1);
    }
    bool isAt(mc_boost::shared_ptr<Container> arg1, int arg2) {
        return ((bool(*)(Slot*,mc_boost::shared_ptr<Container>,int))0x028F809C)(this, arg1, arg2);
    }
    void mayPickup(mc_boost::shared_ptr<Player> arg1) {
        return ((void(*)(Slot*,mc_boost::shared_ptr<Player>))0x028F80C8)(this, arg1);
    }
    bool isActive() {
        return ((bool(*)(Slot*))0x028F80D0)(this);
    }
    void mayCombine(mc_boost::shared_ptr<ItemInstance> arg1) {
        return ((void(*)(Slot*,mc_boost::shared_ptr<ItemInstance>))0x028F80D8)(this, arg1);
    }
    void combine(mc_boost::shared_ptr<ItemInstance> arg1) {
        return ((void(*)(Slot*,mc_boost::shared_ptr<ItemInstance>))0x028F887C)(this, arg1);
    }
    void __dt(bool disposing = false) {
        ((void(*)(Slot*,bool))0x0297B3AC)(this, disposing);
    }
    ~Slot() {
        ((void(*)(Slot*))0x0297B3AC)(this);
    }
};

}