#pragma once

#include "Dimension.hpp"

namespace mc
{

class NormalDimension;
class DimensionType;

} // namespace

namespace mc_vtbl
{

struct VTable_NormalDimension_Functions
{
    MC_VFUNC(void, mc::NormalDimension, init__FP5Level);
    MC_VFUNC(void, mc::NormalDimension, init__Fv);
    MC_VFUNC(void, mc::NormalDimension, updateLightRamp__Fv);
    MC_VFUNC(void, mc::NormalDimension, __dt__Fv, bool);
    MC_VFUNC(void, mc::NormalDimension, createRandomLevelGenerator__CFv);
    MC_VFUNC(void, mc::NormalDimension, createFlatLevelSource__CFv);
    MC_VFUNC(void, mc::NormalDimension, createStorage__F4File);
    MC_VFUNC(bool, mc::NormalDimension, isValidSpawn__CFiT1);
    MC_VFUNC(void, mc::NormalDimension, getTimeOfDay__CFLf);
    MC_VFUNC(int, mc::NormalDimension, getMoonPhase__CFL, long long);
    MC_VFUNC(bool, mc::NormalDimension, isNaturalDimension__Fv);
    MC_VFUNC(void, mc::NormalDimension, getSunriseColor__FfT1);
    MC_VFUNC(void, mc::NormalDimension, getFogColor__FfT1);
    MC_VFUNC(bool, mc::NormalDimension, mayRespawn__CFv);
    MC_VFUNC(void, mc::NormalDimension, getCloudHeight__Fv);
    MC_VFUNC(bool, mc::NormalDimension, hasGround__Fv);
    MC_VFUNC(void, mc::NormalDimension, getSpawnPos__CFv);
    MC_VFUNC(void, mc::NormalDimension, getSpawnYPosition__Fv);
    MC_VFUNC(bool, mc::NormalDimension, isFoggyAt__FiT1);
    MC_VFUNC(void, mc::NormalDimension, createWorldBorder__FP5Level);
    MC_VFUNC(void, mc::NormalDimension, saveData__Fv);
    MC_VFUNC(void, mc::NormalDimension, tick__Fv);
    MC_VFUNC(bool, mc::NormalDimension, canUnloadChunk__FiT1);
    MC_VFUNC(DimensionType*, mc::NormalDimension, getType__CFv);
    MC_VFUNC(void, mc::NormalDimension, getXZSize__Fv);
    MC_VFUNC(void, mc::NormalDimension, getPlayerConstraints__FRC8BlockPos);
    MC_VFUNC(bool, mc::NormalDimension, inPlayerConstraints__FRC8BlockPos);
    MC_VFUNC(bool, mc::NormalDimension, containsChunk__FiT1);
    MC_VFUNC(void, mc::NormalDimension, getBlockLightColour__Fv);
};

struct VTable_NormalDimension : public mc_ghs::VTable, public VTable_NormalDimension_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class NormalDimension : public Dimension
{
public:
    mc_vtbl::VTable_NormalDimension *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_NormalDimension*>(vtable);
    }
    static NormalDimension *__ct(NormalDimension *ptr)
    {
        return ((NormalDimension*(*)(NormalDimension*))0x02631210)(ptr);
    }
    DimensionType *getType()
    {
        return ((DimensionType*(*)(NormalDimension*))0x02631284)(this);
    }
    bool canUnloadChunk(int arg1, int arg2)
    {
        return ((bool(*)(NormalDimension*,int,int))0x02631290)(this, arg1, arg2);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(NormalDimension*,bool))0x026C3E08)(this, disposing);
    }
};
MC_CHECK_SIZE(NormalDimension, 0x34);

} // namespace mc
