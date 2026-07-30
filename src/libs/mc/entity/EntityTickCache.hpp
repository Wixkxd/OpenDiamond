#pragma once

#include <libs/mc/internal/common.h>
#include <libs/mc/util/BlockPos.hpp>

namespace mc
{

class BlockState;
class Level;
class AABB;

class EntityTickCache
{
public:	
	unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    BlockPos blockPosition;
	BlockPos unkBlockPosition;
    BlockPos currentBlockPosition;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    
    void __dt(bool disposing = true)
    {
        ((void(*)(EntityTickCache*,bool))0x02317DE0)(this, disposing);
    }
    static EntityTickCache *__ct(EntityTickCache *ptr)
    {
        return ((EntityTickCache*(*)(EntityTickCache*))0x023271E4)(ptr);
    }
    void getIndexInCache(int arg1, int arg2, int arg3)
    {
        ((void(*)(EntityTickCache*,int,int,int))0x0232727C)(this, arg1, arg2, arg3);
    }
    void blockChanged(BlockPos const &arg1)
    {
        ((void(*)(EntityTickCache*,BlockPos const&))0x023272C4)(this, arg1);
    }
    void updateExtents(int arg1, int arg2, int arg3)
    {
        ((void(*)(EntityTickCache*,int,int,int))0x023273B0)(this, arg1, arg2, arg3);
    }
    void getElement(int arg1, int arg2, int arg3)
    {
        ((void(*)(EntityTickCache*,int,int,int))0x02327414)(this, arg1, arg2, arg3);
    }
    BlockState *getBlockState(int arg1, int arg2, int arg3)
    {
        return ((BlockState*(*)(EntityTickCache*,int,int,int))0x02327518)(this, arg1, arg2, arg3);
    }
    void clearCache()
    {
        ((void(*)(EntityTickCache*))0x02327628)(this);
    }
    void buildCache(Level *arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7)
    {
        ((void(*)(EntityTickCache*,Level*,int,int,int,int,int,int))0x023276A4)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void buildCache(Level *arg1, AABB *arg2)
    {
        ((void(*)(EntityTickCache*,Level*,AABB*))0x02328154)(this, arg1, arg2);
    }
};
MC_CHECK_SIZE(EntityTickCache, 0x50);

} // namespace mc
