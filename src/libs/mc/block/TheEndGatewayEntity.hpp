#pragma once

#include "BlockEntity.hpp"


namespace mc_boost { template<typename T> class shared_ptr; }

namespace mc
{

class Level;
class LevelChunk;
class BlockPos;
class Entity;
class CompoundTag;
class Direction;

class TheEndGatewayEntity : public BlockEntity
{
public:
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    BlockPos *exitPortal;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    
    static void create()
    {
        ((void(*)())0x021A4EB4)();
    }
    bool isCoolingDown()
    {
        return ((bool(*)(TheEndGatewayEntity*))0x0298B0A4)(this);
    }
    static void findTallestBlock(Level *arg1, BlockPos const &arg2, int arg3, bool arg4)
    {
        ((void(*)(Level*,BlockPos const&,int,bool))0x0298B0B8)(arg1, arg2, arg3, arg4);
    }
    void SetExitPortal(BlockPos *arg1)
    {
        ((void(*)(TheEndGatewayEntity*,BlockPos*))0x0298B7E4)(this, arg1);
    }
    static void findValidSpawnInChunk(LevelChunk *arg1)
    {
        ((void(*)(LevelChunk*))0x0298B830)(arg1);
    }
    void createExitPortal(BlockPos const &arg1)
    {
        ((void(*)(TheEndGatewayEntity*,BlockPos const&))0x0298BB30)(this, arg1);
    }
    void findExitPortal()
    {
        ((void(*)(TheEndGatewayEntity*))0x0298BEC4)(this);
    }
    void findExitPosition()
    {
        ((void(*)(TheEndGatewayEntity*))0x0298C664)(this);
    }
    void triggerCooldown()
    {
        ((void(*)(TheEndGatewayEntity*))0x0298C6CC)(this);
    }
    void teleportEntity(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(TheEndGatewayEntity*,mc_boost::shared_ptr<Entity>))0x0298C794)(this, arg1);
    }
    static TheEndGatewayEntity *__ct(TheEndGatewayEntity *ptr)
    {
        return ((TheEndGatewayEntity*(*)(TheEndGatewayEntity*))0x029EC8D4)(ptr);
    }
    ~TheEndGatewayEntity()
    {
        ((void(*)(TheEndGatewayEntity*))0x029EC958)(this);
    }
    void save(CompoundTag *arg1)
    {
        ((void(*)(TheEndGatewayEntity*,CompoundTag*))0x029ECA18)(this, arg1);
    }
    void load(CompoundTag *arg1)
    {
        ((void(*)(TheEndGatewayEntity*,CompoundTag*))0x029ECC54)(this, arg1);
    }
    void getViewDistance()
    {
        ((void(*)(TheEndGatewayEntity*))0x029ECF38)(this);
    }
    bool isSpawning()
    {
        return ((bool(*)(TheEndGatewayEntity*))0x029ECF44)(this);
    }
    void tick()
    {
        ((void(*)(TheEndGatewayEntity*))0x029ECF7C)(this);
    }
    void getSpawnPercent(float arg1)
    {
        ((void(*)(TheEndGatewayEntity*,float))0x029ED364)(this, arg1);
    }
    void getCooldownPercent(float arg1)
    {
        ((void(*)(TheEndGatewayEntity*,float))0x029ED3E4)(this, arg1);
    }
    void getUpdatePacket()
    {
        ((void(*)(TheEndGatewayEntity*))0x029ED478)(this);
    }
    void getUpdateTag()
    {
        ((void(*)(TheEndGatewayEntity*))0x029ED800)(this);
    }
    void triggerEvent(int arg1, int arg2)
    {
        ((void(*)(TheEndGatewayEntity*,int,int))0x029ED878)(this, arg1, arg2);
    }
    void setChanged()
    {
        ((void(*)(TheEndGatewayEntity*))0x029ED8A8)(this);
    }
    bool shouldRenderFace(Direction const *arg1)
    {
        return ((bool(*)(TheEndGatewayEntity*,Direction const*))0x029ED930)(this, arg1);
    }
    void getParticleAmount()
    {
        ((void(*)(TheEndGatewayEntity*))0x029ED9E8)(this);
    }
    void clone()
    {
        ((void(*)(TheEndGatewayEntity*))0x029EDA74)(this);
    }
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x02A12E70)();
    }

    void setTeleportTo(const mc::BlockPos &pos);
};

} // namespace mc
