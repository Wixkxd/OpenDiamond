#pragma once

#include "Dimension.hpp"

namespace mc
{

class TheEndDimension;
class DimensionType;

} // namespace

namespace mc_vtbl
{

struct VTable_TheEndDimension_Functions
{
    MC_VFUNC(void, mc::TheEndDimension, init__FP5Level);
    MC_VFUNC(void, mc::TheEndDimension, init__Fv);
    MC_VFUNC(void, mc::TheEndDimension, updateLightRamp__Fv);
    MC_VFUNC(void, mc::TheEndDimension, __dt__Fv, bool);
    MC_VFUNC(void, mc::TheEndDimension, createRandomLevelGenerator__CFv);
    MC_VFUNC(void, mc::TheEndDimension, createFlatLevelSource__CFv);
    MC_VFUNC(void, mc::TheEndDimension, createStorage__F4File);
    MC_VFUNC(bool, mc::TheEndDimension, isValidSpawn__CFiT1);
    MC_VFUNC(void, mc::TheEndDimension, getTimeOfDay__CFLf);
    MC_VFUNC(int, mc::TheEndDimension, getMoonPhase__CFL, long long);
    MC_VFUNC(bool, mc::TheEndDimension, isNaturalDimension__Fv);
    MC_VFUNC(void, mc::TheEndDimension, getSunriseColor__FfT1);
    MC_VFUNC(void, mc::TheEndDimension, getFogColor__FfT1);
    MC_VFUNC(bool, mc::TheEndDimension, mayRespawn__CFv);
    MC_VFUNC(void, mc::TheEndDimension, getCloudHeight__Fv);
    MC_VFUNC(bool, mc::TheEndDimension, hasGround__Fv);
    MC_VFUNC(void, mc::TheEndDimension, getSpawnPos__CFv);
    MC_VFUNC(void, mc::TheEndDimension, getSpawnYPosition__Fv);
    MC_VFUNC(bool, mc::TheEndDimension, isFoggyAt__FiT1);
    MC_VFUNC(void, mc::TheEndDimension, createWorldBorder__FP5Level);
    MC_VFUNC(void, mc::TheEndDimension, saveData__Fv);
    MC_VFUNC(void, mc::TheEndDimension, tick__Fv);
    MC_VFUNC(bool, mc::TheEndDimension, canUnloadChunk__FiT1);
    MC_VFUNC(mc::DimensionType*, mc::TheEndDimension, getType__CFv);
    MC_VFUNC(void, mc::TheEndDimension, getXZSize__Fv);
    MC_VFUNC(void, mc::TheEndDimension, getPlayerConstraints__FRC8BlockPos);
    MC_VFUNC(bool, mc::TheEndDimension, inPlayerConstraints__FRC8BlockPos);
    MC_VFUNC(bool, mc::TheEndDimension, containsChunk__FiT1);
    MC_VFUNC(void, mc::TheEndDimension, getBlockLightColour__Fv);
};

struct VTable_TheEndDimension : public mc_ghs::VTable, public VTable_TheEndDimension_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class TheEndDimension : public Dimension
{
public:
    mc_vtbl::VTable_TheEndDimension *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_TheEndDimension*>(vtable);
    }
    void getDragonFight()
    {
        ((void(*)(TheEndDimension*))0x029DA838)(this);
    }
    void getXZSize()
    {
        ((void(*)(TheEndDimension*))0x029E83A4)(this);
    }
    static TheEndDimension *__ct(TheEndDimension *ptr)
    {
        return ((TheEndDimension*(*)(TheEndDimension*))0x029E83BC)(ptr);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(TheEndDimension*,bool))0x029E8488)(this, disposing);
    }
    void init()
    {
        ((void(*)(TheEndDimension*))0x029E852C)(this);
    }
    void createRandomLevelGenerator()
    {
        ((void(*)(TheEndDimension*))0x029E8920)(this);
    }
    void getTimeOfDay(long long arg1, float arg2)
    {
        ((void(*)(TheEndDimension*,long long,float))0x029E8A9C)(this, arg1, arg2);
    }
    void getSunriseColor(float arg1, float arg2)
    {
        ((void(*)(TheEndDimension*,float,float))0x029E8AA8)(this, arg1, arg2);
    }
    void getFogColor(float arg1, float arg2)
    {
        ((void(*)(TheEndDimension*,float,float))0x029E8AB0)(this, arg1, arg2);
    }
    bool hasGround()
    {
        return ((bool(*)(TheEndDimension*))0x029E8B70)(this);
    }
    void mayRespawn()
    {
        ((void(*)(TheEndDimension*))0x029E8B78)(this);
    }
    bool isNaturalDimension()
    {
        return ((bool(*)(TheEndDimension*))0x029E8B80)(this);
    }
    void getCloudHeight()
    {
        ((void(*)(TheEndDimension*))0x029E8B88)(this);
    }
    bool isValidSpawn(int arg1, int arg2)
    {
        return ((bool(*)(TheEndDimension*,int,int))0x029E8B94)(this, arg1, arg2);
    }
    void getSpawnPos()
    {
        ((void(*)(TheEndDimension*))0x029E8C10)(this);
    }
    void getSpawnYPosition()
    {
        ((void(*)(TheEndDimension*))0x029E8CD4)(this);
    }
    bool isFoggyAt(int arg1, int arg2)
    {
        return ((bool(*)(TheEndDimension*,int,int))0x029E8CDC)(this, arg1, arg2);
    }
    DimensionType *getType()
    {
        return ((DimensionType*(*)(TheEndDimension*))0x029E8CE4)(this);
    }
    void saveData()
    {
        ((void(*)(TheEndDimension*))0x029E8CF0)(this);
    }
    void tick()
    {
        ((void(*)(TheEndDimension*))0x029E8E48)(this);
    }
    static void closestAreaToPoint(int arg1, int arg2)
    {
        ((void(*)(int,int))0x029E8E64)(arg1, arg2);
    }
    void getPlayerConstraints(BlockPos const &arg1)
    {
        ((void(*)(TheEndDimension*,BlockPos const&))0x029E8EE0)(this, arg1);
    }
    void containsChunk(int arg1, int arg2)
    {
        ((void(*)(TheEndDimension*,int,int))0x029E8FDC)(this, arg1, arg2);
    }
    void getBlockLightColour()
    {
        ((void(*)(TheEndDimension*))0x029E90FC)(this);
    }
};
MC_CHECK_SIZE(TheEndDimension, 0x34);

} // namespace mc
