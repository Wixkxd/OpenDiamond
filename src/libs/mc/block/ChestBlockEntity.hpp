#pragma once

#include "RandomizableLockableContainerBlockEntity.hpp"

namespace mc
{

template <typename T> class NonNullList;

class ChestBlockEntity : public RandomizableLockableContainerBlockEntity
{
public:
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
    unsigned int field_0x94;
    unsigned int field_0x98;
    unsigned int field_0x9C;
    unsigned int field_0xA0;
    unsigned int field_0xA4;
    unsigned int field_0xA8;
    unsigned int field_0xAC;
    unsigned int field_0xB0;
    unsigned int field_0xB4;

    static void create()
    {
        ((void(*)())0x021A4894)();
    }
    void _init(bool arg1)
    {
        ((void(*)(ChestBlockEntity*,bool))0x021B26A0)(this, arg1);
    }
    static ChestBlockEntity *__ct(ChestBlockEntity *ptr, bool arg2)
    {
        return ((ChestBlockEntity*(*)(ChestBlockEntity*,bool))0x021B289C)(ptr, arg2);
    }
    void getName(mstd::wstring &result)
    {
        ((void(*)(ChestBlockEntity*,mstd::wstring&))0x021B2FAC)(this, result);
    }
    mstd::wstring getName()
    {
        mstd::wstring result;
        getName(result);
        return result;
    }
    void getCustomName()
    {
        ((void(*)(ChestBlockEntity*))0x021B30E0)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ChestBlockEntity*,bool))0x021B34A8)(this, disposing);
    }
    void getContainerSize()
    {
        ((void(*)(ChestBlockEntity*))0x021B37A0)(this);
    }
    bool isEmpty()
    {
        return ((bool(*)(ChestBlockEntity*))0x021B37BC)(this);
    }
    void getMaxStackSize()
    {
        ((void(*)(ChestBlockEntity*))0x021B3A18)(this);
    }
    void setChanged()
    {
        ((void(*)(ChestBlockEntity*))0x021B3A34)(this);
    }
    void stillValid(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(ChestBlockEntity*,mc_boost::shared_ptr<Player>))0x021B3A58)(this, arg1);
    }
    void startOpen(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(ChestBlockEntity*,mc_boost::shared_ptr<Player>))0x021B3B90)(this, arg1);
    }
    void stopOpen(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(ChestBlockEntity*,mc_boost::shared_ptr<Player>))0x021B3D24)(this, arg1);
    }
    bool canPlaceItem(int arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        return ((bool(*)(ChestBlockEntity*,int,mc_boost::shared_ptr<ItemInstance>))0x021B3EF8)(this, arg1, arg2);
    }
    void createMenu(mc_boost::shared_ptr<Inventory> arg1, mc_boost::shared_ptr<Player> arg2)
    {
        ((void(*)(ChestBlockEntity*,mc_boost::shared_ptr<Inventory>,mc_boost::shared_ptr<Player>))0x021B4B68)(this, arg1, arg2);
    }
    void getTypeId(bool arg1)
    {
        ((void(*)(ChestBlockEntity*,bool))0x021B5044)(this, arg1);
    }
    static ChestBlockEntity *__ct(ChestBlockEntity *ptr, MC_UNDEFINED_TYPE(ChestBlock::Type) arg2, bool arg3)
    {
        return ((ChestBlockEntity*(*)(ChestBlockEntity*,MC_UNDEFINED_TYPE(ChestBlock::Type),bool))0x021F09A0)(ptr, arg2, arg3);
    }
    static void addDataWalkers(DataFixerUpper *arg1)
    {
        ((void(*)(DataFixerUpper*))0x021F0C18)(arg1);
    }
    void load(CompoundTag *arg1)
    {
        ((void(*)(ChestBlockEntity*,CompoundTag*))0x021F0CF8)(this, arg1);
    }
    void save(CompoundTag *arg1)
    {
        ((void(*)(ChestBlockEntity*,CompoundTag*))0x021F10E0)(this, arg1);
    }
    void clearCache()
    {
        ((void(*)(ChestBlockEntity*))0x021F1300)(this);
    }
    void heyImYourNeighbor(mc_boost::shared_ptr<ChestBlockEntity> arg1, Direction const *arg2)
    {
        ((void(*)(ChestBlockEntity*,mc_boost::shared_ptr<ChestBlockEntity>,Direction const*))0x021F13CC)(this, arg1, arg2);
    }
    void getNeighbour()
    {
        ((void(*)(ChestBlockEntity*))0x021F18D8)(this);
    }
    void removeNeighbour()
    {
        ((void(*)(ChestBlockEntity*))0x021F1F70)(this);
    }
    bool isSameChest(BlockPos const &arg1)
    {
        return ((bool(*)(ChestBlockEntity*,BlockPos const&))0x021F1F7C)(this, arg1);
    }
    void findAndGreetChestEntity(Direction const *arg1)
    {
        ((void(*)(ChestBlockEntity*,Direction const*))0x021F2068)(this, arg1);
    }
    void checkNeighbors()
    {
        ((void(*)(ChestBlockEntity*))0x021F263C)(this);
    }
    void tickRefilledAnimation()
    {
        ((void(*)(ChestBlockEntity*))0x021F2AE0)(this);
    }
    void tick()
    {
        ((void(*)(ChestBlockEntity*))0x021F2D18)(this);
    }
    void triggerEvent(int arg1, int arg2)
    {
        ((void(*)(ChestBlockEntity*,int,int))0x021F4050)(this, arg1, arg2);
    }
    void setRemoved()
    {
        ((void(*)(ChestBlockEntity*))0x021F4084)(this);
    }
    void getType()
    {
        ((void(*)(ChestBlockEntity*))0x021F4188)(this);
    }
    NonNullList<mc_boost::shared_ptr<ItemInstance>> *getItems()
    {
        return ((NonNullList<mc_boost::shared_ptr<ItemInstance>>*(*)(ChestBlockEntity*))0x021F424C)(this);
    }
    void setItems(NonNullList<mc_boost::shared_ptr<ItemInstance>> arg1)
    {
        ((void(*)(ChestBlockEntity*,NonNullList<mc_boost::shared_ptr<ItemInstance>>))0x021F431C)(this, arg1);
    }
    void clone()
    {
        ((void(*)(ChestBlockEntity*))0x021F4464)(this);
    }
    void startRefilledAnimation()
    {
        ((void(*)(ChestBlockEntity*))0x021F4D64)(this);
    }
    void getUpdateTagForPistonMovement()
    {
        ((void(*)(ChestBlockEntity*))0x021F4D70)(this);
    }
    void getDisplayName()
    {
        ((void(*)(ChestBlockEntity*))0x02204EB4)(this);
    }
    void GetType()
    {
        ((void(*)(ChestBlockEntity*))0x02207104)(this);
    }
};
MC_CHECK_SIZE(ChestBlockEntity, 0xB8);

} // namespace mc
