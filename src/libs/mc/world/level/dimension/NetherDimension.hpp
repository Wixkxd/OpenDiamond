#pragma once

#include "Dimension.hpp"

namespace mc
{

class NetherDimension;
class DimensionType;

} // namespace

namespace mc_vtbl
{

struct VTable_NetherDimension_Functions
{
    MC_VFUNC(void, mc::NetherDimension, init__FP5Level);
    MC_VFUNC(void, mc::NetherDimension, init__Fv);
    MC_VFUNC(void, mc::NetherDimension, updateLightRamp__Fv);
    MC_VFUNC(void, mc::NetherDimension, __dt__Fv, bool);
    MC_VFUNC(void, mc::NetherDimension, createRandomLevelGenerator__CFv);
    MC_VFUNC(void, mc::NetherDimension, createFlatLevelSource__CFv);
    MC_VFUNC(void, mc::NetherDimension, createStorage__F4File);
    MC_VFUNC(bool, mc::NetherDimension, isValidSpawn__CFiT1);
    MC_VFUNC(void, mc::NetherDimension, getTimeOfDay__CFLf);
    MC_VFUNC(int, mc::NetherDimension, getMoonPhase__CFL, long long);
    MC_VFUNC(bool, mc::NetherDimension, isNaturalDimension__Fv);
    MC_VFUNC(void, mc::NetherDimension, getSunriseColor__FfT1);
    MC_VFUNC(void, mc::NetherDimension, getFogColor__FfT1);
    MC_VFUNC(bool, mc::NetherDimension, mayRespawn__CFv);
    MC_VFUNC(void, mc::NetherDimension, getCloudHeight__Fv);
    MC_VFUNC(bool, mc::NetherDimension, hasGround__Fv);
    MC_VFUNC(void, mc::NetherDimension, getSpawnPos__CFv);
    MC_VFUNC(void, mc::NetherDimension, getSpawnYPosition__Fv);
    MC_VFUNC(bool, mc::NetherDimension, isFoggyAt__FiT1);
    MC_VFUNC(void, mc::NetherDimension, createWorldBorder__FP5Level);
    MC_VFUNC(void, mc::NetherDimension, saveData__Fv);
    MC_VFUNC(void, mc::NetherDimension, tick__Fv);
    MC_VFUNC(bool, mc::NetherDimension, canUnloadChunk__FiT1);
    MC_VFUNC(DimensionType*, mc::NetherDimension, getType__CFv);
    MC_VFUNC(void, mc::NetherDimension, getXZSize__Fv);
    MC_VFUNC(void, mc::NetherDimension, getPlayerConstraints__FRC8BlockPos);
    MC_VFUNC(bool, mc::NetherDimension, inPlayerConstraints__FRC8BlockPos);
    MC_VFUNC(bool, mc::NetherDimension, containsChunk__FiT1);
    MC_VFUNC(void, mc::NetherDimension, getBlockLightColour__Fv);
};

struct VTable_NetherDimension : public mc_ghs::VTable, public VTable_NetherDimension_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class NetherDimension : public Dimension
{
public:
    class NetherDimensionWorldBorder
    {
    public:
        static NetherDimensionWorldBorder *__ct(NetherDimensionWorldBorder *ptr, Level *arg2)
        {
            return ((NetherDimensionWorldBorder*(*)(NetherDimensionWorldBorder*,Level*))0x02630F6C)(ptr, arg2);
        }
        void getCenterX()
        {
            ((void(*)(NetherDimensionWorldBorder*))0x026311A0)(this);
        }
        void getCenterZ()
        {
            ((void(*)(NetherDimensionWorldBorder*))0x026311D8)(this);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(NetherDimensionWorldBorder*,bool))0x026C3D9C)(this, disposing);
        }
    };

    mc_vtbl::VTable_NetherDimension *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_NetherDimension*>(vtable);
    }
    void init()
    {
        ((void(*)(NetherDimension*))0x02630234)(this);
    }
    void getFogColor(float arg1, float arg2)
    {
        ((void(*)(NetherDimension*,float,float))0x02630290)(this, arg1, arg2);
    }
    void updateLightRamp()
    {
        ((void(*)(NetherDimension*))0x026302B4)(this);
    }
    void createRandomLevelGenerator()
    {
        ((void(*)(NetherDimension*))0x02630E28)(this);
    }
    bool isNaturalDimension()
    {
        return ((bool(*)(NetherDimension*))0x02630F40)(this);
    }
    bool isValidSpawn(int arg1, int arg2)
    {
        return ((bool(*)(NetherDimension*,int,int))0x02630F48)(this, arg1, arg2);
    }
    void getTimeOfDay(long long arg1, float arg2)
    {
        ((void(*)(NetherDimension*,long long,float))0x02630F50)(this, arg1, arg2);
    }
    void mayRespawn()
    {
        ((void(*)(NetherDimension*))0x02630F5C)(this);
    }
    bool isFoggyAt(int arg1, int arg2)
    {
        return ((bool(*)(NetherDimension*,int,int))0x02630F64)(this, arg1, arg2);
    }
    void createWorldBorder(Level *arg1)
    {
        ((void(*)(NetherDimension*,Level*))0x02630FE8)(this, arg1);
    }
    DimensionType *getType()
    {
        return ((DimensionType*(*)(NetherDimension*))0x02630FFC)(this);
    }
    void getXZSize()
    {
        ((void(*)(NetherDimension*))0x02631008)(this);
    }
    void getPlayerConstraints(BlockPos const &arg1)
    {
        ((void(*)(NetherDimension*,BlockPos const&))0x02631118)(this, arg1);
    }
    void getBlockLightColour()
    {
        ((void(*)(NetherDimension*))0x02631150)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(NetherDimension*,bool))0x026C3D30)(this, disposing);
    }
};
MC_CHECK_SIZE(NetherDimension, 0x34);

} // namespace mc
