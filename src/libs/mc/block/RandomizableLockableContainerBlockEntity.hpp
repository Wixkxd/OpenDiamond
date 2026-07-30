#pragma once

#include "BlockEntity.hpp"

namespace mc
{

class ItemInstance;

class RandomizableLockableContainerBlockEntity : public BlockEntity
{
public:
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

    void __dt(bool disposing = true)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,bool))0x021B333C)(this, disposing);
    }
    bool hasCustomName()
    {
        return ((bool(*)(RandomizableLockableContainerBlockEntity*))0x027DC6B4)(this);
    }
    void unpackLootTable(mc_boost::shared_ptr<Player> const &arg1)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,mc_boost::shared_ptr<Player> const&))0x027DCCB4)(this, arg1);
    }
    mc_boost::shared_ptr<mc::ItemInstance> *getItem(unsigned int arg1)
    {
        return ((mc_boost::shared_ptr<mc::ItemInstance>*(*)(RandomizableLockableContainerBlockEntity*,unsigned int))0x027DD2BC)(this, arg1);
    }
    void removeItem(unsigned int arg1, int arg2)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,unsigned int,int))0x027DD4FC)(this, arg1, arg2);
    }
    void removeItemNoUpdate(int arg1)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,int))0x027DD82C)(this, arg1);
    }
    void setItem(unsigned int arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,unsigned int,mc_boost::shared_ptr<ItemInstance>))0x027DD9E4)(this, arg1, arg2);
    }
    void stillValid(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,mc_boost::shared_ptr<Player>))0x027DDE04)(this, arg1);
    }
    void startOpen(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,mc_boost::shared_ptr<Player>))0x027DE14C)(this, arg1);
    }
    void stopOpen(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,mc_boost::shared_ptr<Player>))0x027DE164)(this, arg1);
    }
    bool canPlaceItem(int arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        return ((bool(*)(RandomizableLockableContainerBlockEntity*,int,mc_boost::shared_ptr<ItemInstance>))0x027DE17C)(this, arg1, arg2);
    }
    void getContainerData(int arg1)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,int))0x027DE198)(this, arg1);
    }
    void setContainerData(int arg1, int arg2)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,int,int))0x027DE1B4)(this, arg1, arg2);
    }
    int getContainerDataCount()
    {
        return ((int(*)(RandomizableLockableContainerBlockEntity*))0x027DE1CC)(this);
    }
    void clearContent()
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*))0x027DE1E8)(this);
    }
    void GetNetworkNameData()
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*))0x027DE53C)(this);
    }
    void getLootTable()
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*))0x027DE770)(this);
    }
    void getLootTableSeed()
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*))0x027DE78C)(this);
    }
    static RandomizableLockableContainerBlockEntity *__ct(RandomizableLockableContainerBlockEntity *ptr)
    {
        return ((RandomizableLockableContainerBlockEntity*(*)(RandomizableLockableContainerBlockEntity*))0x02830378)(ptr);
    }
    void setLootTable(ResourceLocation *arg1, long long arg2)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,ResourceLocation*,long long))0x02830948)(this, arg1, arg2);
    }
    void tryLoadLootTable(CompoundTag *arg1)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,CompoundTag*))0x02830958)(this, arg1);
    }
    void trySaveLootTable(CompoundTag *arg1)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,CompoundTag*))0x02830BC0)(this, arg1);
    }
    void setCustomName(mstd::wstring const &arg1, mstd::wstring const &arg2, bool arg3, bool arg4)
    {
        ((void(*)(RandomizableLockableContainerBlockEntity*,mstd::wstring const&,mstd::wstring const&,bool,bool))0x02830DBC)(this, arg1, arg2, arg3, arg4);
    }
    RandomizableLockableContainerBlockEntity &operator=(RandomizableLockableContainerBlockEntity const &arg1)
    {
        return ((RandomizableLockableContainerBlockEntity&(*)(RandomizableLockableContainerBlockEntity*,RandomizableLockableContainerBlockEntity const&))0x030A55E8)(this, arg1);
    }
};
MC_CHECK_SIZE(RandomizableLockableContainerBlockEntity, 0x60);

} // namespace mc
