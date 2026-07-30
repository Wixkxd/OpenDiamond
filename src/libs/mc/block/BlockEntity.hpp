#pragma once

#include <libs/mc/util/BlockPos.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class Block;
class CompoundTag;
class Level;
class Mirror;
class Rotation;

class BlockEntity
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    BlockPos pos;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;

    void rotate(Rotation *arg1)
    {
        ((void(*)(BlockEntity*,Rotation*))0x020B1D34)(this, arg1);
    }
    void mirror(Mirror *arg1)
    {
        ((void(*)(BlockEntity*,Mirror*))0x020B1D38)(this, arg1);
    }
    void setChanged()
    {
        ((void(*)(BlockEntity*))0x020BF7FC)(this);
    }
    static void Register(int id, BlockEntity * *(*factory)(void), unsigned long long key, mstd::wstring &name)
    {
        ((void(*)(int, BlockEntity * *(*)(void), unsigned long long, mstd::wstring&))0x02144904)(id, factory, key, name);
    }
    static BlockEntity *__ct(BlockEntity *ptr)
    {
        return ((BlockEntity*(*)(BlockEntity*))0x02144C4C)(ptr);
    }
    static void staticCtor()
    {
        ((void(*)())0x02144D24)();
    }
    static void getKey(unsigned long long arg1)
    {
        ((void(*)(unsigned long long))0x02145EA0)(arg1);
    }
    void setRenderRemoveStage(unsigned char arg1)
    {
        ((void(*)(BlockEntity*,unsigned char))0x02145EBC)(this, arg1);
    }
    void upgradeRenderRemoveStage()
    {
        ((void(*)(BlockEntity*))0x02145EC4)(this);
    }
    bool shouldRemoveForRender()
    {
        return ((bool(*)(BlockEntity*))0x02145EDC)(this);
    }
    Level *getLevel()
    {
        return ((Level*(*)(BlockEntity*))0x02145EF0)(this);
    }
    void setLevel(Level *arg1)
    {
        ((void(*)(BlockEntity*,Level*))0x02145EF8)(this, arg1);
    }
    bool hasLevel()
    {
        return ((bool(*)(BlockEntity*))0x02145F00)(this);
    }
    void load(CompoundTag *arg1)
    {
        ((void(*)(BlockEntity*,CompoundTag*))0x02145F10)(this, arg1);
    }
    void saveMetadata(CompoundTag *arg1)
    {
        ((void(*)(BlockEntity*,CompoundTag*))0x0214611C)(this, arg1);
    }
    void save(CompoundTag *arg1)
    {
        ((void(*)(BlockEntity*,CompoundTag*))0x02146420)(this, arg1);
    }
    void tick()
    {
        ((void(*)(BlockEntity*))0x02146430)(this);
    }
    static void loadStatic(Level *arg1, CompoundTag *arg2)
    {
        ((void(*)(Level*,CompoundTag*))0x02146434)(arg1, arg2);
    }
    void setLevelForLoading(Level *arg1)
    {
        ((void(*)(BlockEntity*,Level*))0x02146AB4)(this, arg1);
    }
    int getData()
    {
        return ((int(*)(BlockEntity*))0x02146AB8)(this);
    }
    void setData(int data)
    {
        ((void(*)(BlockEntity*,int))0x02146B38)(this, data);
    }
    void distanceToSqr(double arg1, double arg2, double arg3)
    {
        ((void(*)(BlockEntity*,double,double,double))0x02146B40)(this, arg1, arg2, arg3);
    }
    void getViewDistance()
    {
        ((void(*)(BlockEntity*))0x02146BC4)(this);
    }
    void getBlockPos()
    {
        ((void(*)(BlockEntity*))0x02146BD0)(this);
    }
    Block *getBlock()
    {
        return ((Block*(*)(BlockEntity*))0x02146BEC)(this);
    }
    void getUpdatePacket()
    {
        ((void(*)(BlockEntity*))0x02146C5C)(this);
    }
    void getUpdateTag()
    {
        ((void(*)(BlockEntity*))0x02146CA8)(this);
    }
    void getUpdateTagForPistonMovement()
    {
        ((void(*)(BlockEntity*))0x02146D14)(this);
    }
    bool isRemoved()
    {
        return ((bool(*)(BlockEntity*))0x02146D24)(this);
    }
    void setRemoved()
    {
        ((void(*)(BlockEntity*))0x02146D2C)(this);
    }
    void clearRemoved()
    {
        ((void(*)(BlockEntity*))0x02146D38)(this);
    }
    void triggerEvent(int arg1, int arg2)
    {
        ((void(*)(BlockEntity*,int,int))0x02146D44)(this, arg1, arg2);
    }
    void clearCache()
    {
        ((void(*)(BlockEntity*))0x02146D4C)(this);
    }
    void setPosition(BlockPos const &arg1)
    {
        ((void(*)(BlockEntity*,BlockPos const&))0x02146D60)(this, arg1);
    }
    void onlyOpCanSetNbt()
    {
        ((void(*)(BlockEntity*))0x02146D7C)(this);
    }
    void getDisplayName()
    {
        ((void(*)(BlockEntity*))0x02146D84)(this);
    }
    void clone(mc_boost::shared_ptr<BlockEntity> arg1)
    {
        ((void(*)(BlockEntity*,mc_boost::shared_ptr<BlockEntity>))0x02146E1C)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(BlockEntity*,bool))0x021A5070)(this, disposing);
    }
    BlockEntity &operator=(BlockEntity const &arg1)
    {
        return ((BlockEntity&(*)(BlockEntity*,BlockEntity const&))0x030A02FC)(this, arg1);
    }
};
MC_CHECK_SIZE(BlockEntity, 0x28);

} // namespace mc
