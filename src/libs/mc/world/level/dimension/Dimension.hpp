#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mc
{

class Dimension;
class DimensionType;
class Level;
class File;
class ServerPlayer;
class BlockPos;

} // namespace

namespace mc_vtbl
{

struct VTable_Dimension_Functions
{
    MC_VFUNC(void, mc::Dimension, init__FP5Level, mc::Level*);
    MC_VFUNC(void, mc::Dimension, init__Fv);
    MC_VFUNC(void, mc::Dimension, updateLightRamp__Fv);
    MC_VFUNC(void, mc::Dimension, __dt__Fv, bool);
    MC_VFUNC(void, mc::Dimension, createRandomLevelGenerator__CFv);
    MC_VFUNC(void, mc::Dimension, createFlatLevelSource__CFv);
    MC_VFUNC(void, mc::Dimension, createStorage__F4File);
    MC_VFUNC(bool, mc::Dimension, isValidSpawn__CFiT1);
    MC_VFUNC(void, mc::Dimension, getTimeOfDay__CFLf);
    MC_VFUNC(int, mc::Dimension, getMoonPhase__CFL, long long);
    MC_VFUNC(bool, mc::Dimension, isNaturalDimension__Fv);
    MC_VFUNC(void, mc::Dimension, getSunriseColor__FfT1);
    MC_VFUNC(void, mc::Dimension, getFogColor__FfT1);
    MC_VFUNC(bool, mc::Dimension, mayRespawn__CFv);
    MC_VFUNC(void, mc::Dimension, getCloudHeight__Fv);
    MC_VFUNC(bool, mc::Dimension, hasGround__Fv);
    MC_VFUNC(void, mc::Dimension, getSpawnPos__CFv);
    MC_VFUNC(void, mc::Dimension, getSpawnYPosition__Fv);
    MC_VFUNC(bool, mc::Dimension, isFoggyAt__FiT1);
    MC_VFUNC(void, mc::Dimension, createWorldBorder__FP5Level);
    MC_VFUNC(void, mc::Dimension, saveData__Fv);
    MC_VFUNC(void, mc::Dimension, tick__Fv);
    MC_VFUNC(bool, mc::Dimension, canUnloadChunk__FiT1);
    MC_VFUNC(mc::DimensionType*, mc::Dimension, getType__CFv);
    MC_VFUNC(void, mc::Dimension, getXZSize__Fv);
    MC_VFUNC(void, mc::Dimension, getPlayerConstraints__FRC8BlockPos);
    MC_VFUNC(bool, mc::Dimension, inPlayerConstraints__FRC8BlockPos);
    MC_VFUNC(bool, mc::Dimension, containsChunk__FiT1);
    MC_VFUNC(void, mc::Dimension, getBlockLightColour__Fv);
};

struct VTable_Dimension : public mc_ghs::VTable, public VTable_Dimension_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class Dimension
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_Dimension *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_Dimension*>(vtable);
    }
    static Dimension *__ct(Dimension *ptr)
    {
        return ((Dimension*(*)(Dimension*))0x0229D644)(ptr);
    }
    void init(Level *arg1)
    {
        ((void(*)(Dimension*,Level*))0x0229DA28)(this, arg1);
    }
    void updateLightRamp()
    {
        ((void(*)(Dimension*))0x0229DAFC)(this);
    }
    void init()
    {
        ((void(*)(Dimension*))0x0229DCC8)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Dimension*,bool))0x0229DE8C)(this, disposing);
    }
    void createRandomLevelGenerator()
    {
        ((void(*)(Dimension*))0x0229DF20)(this);
    }
    void createFlatLevelSource()
    {
        ((void(*)(Dimension*))0x0229E0E8)(this);
    }
    void createStorage(File arg1)
    {
        ((void(*)(Dimension*,File))0x0229E184)(this, arg1);
    }
    bool isValidSpawn(int arg1, int arg2)
    {
        return ((bool(*)(Dimension*,int,int))0x0229E218)(this, arg1, arg2);
    }
    void getTimeOfDay(long long arg1, float arg2)
    {
        ((void(*)(Dimension*,long long,float))0x0229E2E0)(this, arg1, arg2);
    }
    int getMoonPhase(long long arg1)
    {
        return ((int(*)(Dimension*,long long))0x0229E3F8)(this, arg1);
    }
    bool isNaturalDimension()
    {
        return ((bool(*)(Dimension*))0x0229E464)(this);
    }
    void getSunriseColor(float arg1, float arg2)
    {
        ((void(*)(Dimension*,float,float))0x0229E46C)(this, arg1, arg2);
    }
    void getFogColor(float arg1, float arg2)
    {
        ((void(*)(Dimension*,float,float))0x0229E768)(this, arg1, arg2);
    }
    void mayRespawn()
    {
        ((void(*)(Dimension*))0x0229E82C)(this);
    }
    void getCloudHeight()
    {
        ((void(*)(Dimension*))0x0229E834)(this);
    }
    bool hasGround()
    {
        return ((bool(*)(Dimension*))0x0229E888)(this);
    }
    void getSpawnPos()
    {
        ((void(*)(Dimension*))0x0229E890)(this);
    }
    void getSpawnYPosition()
    {
        ((void(*)(Dimension*))0x0229E898)(this);
    }
    void getClearColorScale()
    {
        ((void(*)(Dimension*))0x0229E8B8)(this);
    }
    bool isFoggyAt(int arg1, int arg2)
    {
        return ((bool(*)(Dimension*,int,int))0x0229E8E4)(this, arg1, arg2);
    }
    void getBiomeSource()
    {
        ((void(*)(Dimension*))0x0229E8EC)(this);
    }
    bool isUltraWarm()
    {
        return ((bool(*)(Dimension*))0x0229E8F4)(this);
    }
    bool isHasCeiling()
    {
        return ((bool(*)(Dimension*))0x0229E8FC)(this);
    }
    bool isHasSkyLight()
    {
        return ((bool(*)(Dimension*))0x0229E904)(this);
    }
    void getBrightnessRamp()
    {
        ((void(*)(Dimension*))0x0229E90C)(this);
    }
    void createWorldBorder(Level *arg1)
    {
        ((void(*)(Dimension*,Level*))0x0229E914)(this, arg1);
    }
    void onPlayerJoin(mc_boost::shared_ptr<ServerPlayer> const &arg1)
    {
        ((void(*)(Dimension*,mc_boost::shared_ptr<ServerPlayer> const&))0x0229E928)(this, arg1);
    }
    void onPlayerLeave(mc_boost::shared_ptr<ServerPlayer> const &arg1)
    {
        ((void(*)(Dimension*,mc_boost::shared_ptr<ServerPlayer> const&))0x0229E92C)(this, arg1);
    }
    void saveData()
    {
        ((void(*)(Dimension*))0x0229E930)(this);
    }
    void tick()
    {
        ((void(*)(Dimension*))0x0229E934)(this);
    }
    bool canUnloadChunk(int arg1, int arg2)
    {
        return ((bool(*)(Dimension*,int,int))0x0229E938)(this, arg1, arg2);
    }
    void getXZSize()
    {
        ((void(*)(Dimension*))0x0229E940)(this);
    }
    void getPlayerConstraints(BlockPos const &arg1)
    {
        ((void(*)(Dimension*,BlockPos const&))0x0229E948)(this, arg1);
    }
    void inPlayerConstraints(BlockPos const &arg1)
    {
        ((void(*)(Dimension*,BlockPos const&))0x0229E9D8)(this, arg1);
    }
    void containsChunk(int arg1, int arg2)
    {
        ((void(*)(Dimension*,int,int))0x0229ED54)(this, arg1, arg2);
    }
    void getBlockLightColour()
    {
        ((void(*)(Dimension*))0x0229EDD0)(this);
    }
    void getSeaLevel()
    {
        ((void(*)(Dimension*))0x0229EE20)(this);
    }

    void invoke_init(Level *arg1) { getVTable()->init__FP5Level(this, arg1); }
    void invoke_init() { getVTable()->init__Fv(this); }
    void invoke_updateLightRamp() { getVTable()->updateLightRamp__Fv(this); }
    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    void invoke_createRandomLevelGenerator() { getVTable()->createRandomLevelGenerator__CFv(this); }
    void invoke_createFlatLevelSource() { getVTable()->createFlatLevelSource__CFv(this); }
    void invoke_createStorage() { getVTable()->createStorage__F4File(this); }
    bool invoke_isValidSpawn() { return getVTable()->isValidSpawn__CFiT1(this); }
    void invoke_getTimeOfDay() { getVTable()->getTimeOfDay__CFLf(this); }
    int invoke_getMoonPhase(long long arg1) { return getVTable()->getMoonPhase__CFL(this, arg1); }
    bool invoke_isNaturalDimension() { return getVTable()->isNaturalDimension__Fv(this); }
    void invoke_getSunriseColor() { getVTable()->getSunriseColor__FfT1(this); }
    void invoke_getFogColor() { getVTable()->getFogColor__FfT1(this); }
    bool invoke_mayRespawn() { return getVTable()->mayRespawn__CFv(this); }
    void invoke_getCloudHeight() { getVTable()->getCloudHeight__Fv(this); }
    bool invoke_hasGround() { return getVTable()->hasGround__Fv(this); }
    void invoke_getSpawnPos() { getVTable()->getSpawnPos__CFv(this); }
    void invoke_getSpawnYPosition() { getVTable()->getSpawnYPosition__Fv(this); }
    bool invoke_isFoggyAt() { return getVTable()->isFoggyAt__FiT1(this); }
    void invoke_createWorldBorder() { getVTable()->createWorldBorder__FP5Level(this); }
    void invoke_saveData() { getVTable()->saveData__Fv(this); }
    void invoke_tick() { getVTable()->tick__Fv(this); }
    bool invoke_canUnloadChunk() { return getVTable()->canUnloadChunk__FiT1(this); }
    DimensionType *invoke_getType() { return getVTable()->getType__CFv(this); }
    void invoke_getXZSize() { getVTable()->getXZSize__Fv(this); }
    void invoke_getPlayerConstraints() { getVTable()->getPlayerConstraints__FRC8BlockPos(this); }
    bool invoke_inPlayerConstraints() { return getVTable()->inPlayerConstraints__FRC8BlockPos(this); }
    bool invoke_containsChunk() { return getVTable()->containsChunk__FiT1(this); }
    void invoke_getBlockLightColour() { getVTable()->getBlockLightColour__Fv(this); }
};
MC_CHECK_SIZE(Dimension, 0x34);

} // namespace mc
