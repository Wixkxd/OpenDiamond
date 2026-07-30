#pragma once

#include <libs/mc/internal/common.h>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/ghs/VTable.hpp>

namespace mc_vtbl
{

struct VTable_WorldBorder_Functions
{
    MC_VFUNC(void, mc::WorldBorder, __dt__Fv, bool);
    MC_VFUNC(double, mc::WorldBorder, getCenterX__Fv);
    MC_VFUNC(double, mc::WorldBorder, getCenterZ__Fv);
};

struct VTable_WorldBorder : public mc_ghs::VTable, public VTable_WorldBorder_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class AABB;
class BlockPos;
class BorderChangeListener;
class Entity;
class Level;

class WorldBorder
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    double centerX;
    double centerZ;
    double size; // 60000000.0
    double size2; // 60000000.0
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    double field_0x48; // 0.2
    double field_0x50; // 5.0
    unsigned int field_0x58;
    unsigned int field_0x5C;
    mc_ghs::VTable *vtable;
    unsigned int field_0x64;

    mc_vtbl::VTable_WorldBorder *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_WorldBorder*>(vtable);
    }

    static WorldBorder *__ct(WorldBorder *ptr, Level *arg2)
    {
        return ((WorldBorder*(*)(WorldBorder*,Level*))0x02A33B10)(ptr, arg2);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(WorldBorder*,bool))0x02A33C3C)(this, disposing);
    }
    void getStatus()
    {
        ((void(*)(WorldBorder*))0x02A33CA4)(this);
    }
    void getListeners()
    {
        ((void(*)(WorldBorder*))0x02A33CE0)(this);
    }
    void setSize(double size)
    {
        ((void(*)(WorldBorder*,double))0x02A33CE4)(this, size);
    }
    double getSize()
    {
        return ((double(*)(WorldBorder*))0x02A33DB4)(this);
    }
    double getMinX()
    {
        return ((double(*)(WorldBorder*))0x02A33EE8)(this);
    }
    double getMaxX()
    {
        return ((double(*)(WorldBorder*))0x02A33F90)(this);
    }
    double getMinZ()
    {
        return ((double(*)(WorldBorder*))0x02A34034)(this);
    }
    double getMaxZ()
    {
        return ((double(*)(WorldBorder*))0x02A340DC)(this);
    }
    bool isWithinBounds(BlockPos const &arg1)
    {
        return ((bool(*)(WorldBorder*,BlockPos const&))0x02A34180)(this, arg1);
    }
    bool isWithinBounds(AABB *arg1)
    {
        return ((bool(*)(WorldBorder*,AABB*))0x02A342E4)(this, arg1);
    }
    double getDistanceToBorder(double arg1, double arg2)
    {
        return ((double(*)(WorldBorder*,double,double))0x02A343A8)(this, arg1, arg2);
    }
    double getDistanceToBorder(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((double(*)(WorldBorder*,mc_boost::shared_ptr<Entity>))0x02A344A0)(this, arg1);
    }
    double getCenterX()
    {
        return ((double(*)(WorldBorder*))0x02A34558)(this);
    }
    double getCenterZ()
    {
        return ((double(*)(WorldBorder*))0x02A34560)(this);
    }
    void setCenter(double arg1, double arg2)
    {
        ((void(*)(WorldBorder*,double,double))0x02A34568)(this, arg1, arg2);
    }
    void getLerpRemainingTime()
    {
        ((void(*)(WorldBorder*))0x02A34630)(this);
    }
    void getLerpTarget()
    {
        ((void(*)(WorldBorder*))0x02A346C0)(this);
    }
    void lerpSizeBetween(double arg1, double arg2, long long arg3)
    {
        ((void(*)(WorldBorder*,double,double,long long))0x02A346C8)(this, arg1, arg2, arg3);
    }
    void addListener(BorderChangeListener *arg1)
    {
        ((void(*)(WorldBorder*,BorderChangeListener*))0x02A34D5C)(this, arg1);
    }
    void setAbsoluteMaxSize(int arg1)
    {
        ((void(*)(WorldBorder*,int))0x02A34D90)(this, arg1);
    }
    void getAbsoluteMaxSize()
    {
        ((void(*)(WorldBorder*))0x02A34D98)(this);
    }
    void getDamageSafeZone()
    {
        ((void(*)(WorldBorder*))0x02A34DA0)(this);
    }
    void setDamageSafeZone(double arg1)
    {
        ((void(*)(WorldBorder*,double))0x02A34DA8)(this, arg1);
    }
    void getDamagePerBlock()
    {
        ((void(*)(WorldBorder*))0x02A34E50)(this);
    }
    void setDamagePerBlock(double arg1)
    {
        ((void(*)(WorldBorder*,double))0x02A34E58)(this, arg1);
    }
    void getWarningTime()
    {
        ((void(*)(WorldBorder*))0x02A34F00)(this);
    }
    void setWarningTime(int arg1)
    {
        ((void(*)(WorldBorder*,int))0x02A34F08)(this, arg1);
    }
    void getWarningBlocks()
    {
        ((void(*)(WorldBorder*))0x02A34FA0)(this);
    }
    void setWarningBlocks(int arg1)
    {
        ((void(*)(WorldBorder*,int))0x02A34FA8)(this, arg1);
    }
};
MC_CHECK_SIZE(WorldBorder, 0x68);

} // namespace mc
