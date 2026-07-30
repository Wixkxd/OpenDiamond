#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class Biome;
class Random;
class BlockPos;
class MobCategory;
class Level;
class ChunkPrimer;
enum class eMinecraftColour;

} // namespace

namespace mc_vtbl
{

struct VTable_Biome_Functions
{
    MC_VFUNC(void, mc::Biome, __dt__Fv, bool);
    MC_VFUNC(void, mc::Biome, getTreeFeature__FR6Random);
    MC_VFUNC(void, mc::Biome, getGrassFeature__FR6Random);
    MC_VFUNC(void, mc::Biome, getRandomFlower__FR6RandomRC8BlockPos);
    MC_VFUNC(void, mc::Biome, getSkyColor__Ff, float);
    MC_VFUNC(bool, mc::Biome, hasSnow__Fv);
    MC_VFUNC(bool, mc::Biome, hasRain__Fv);
    MC_VFUNC(bool, mc::Biome, isHumid__Fv);
    MC_VFUNC(void, mc::Biome, getCreatureProbability__Fv);
    MC_VFUNC(void, mc::Biome, getTemperature__FRC8BlockPos);
    MC_VFUNC(void, mc::Biome, decorate__FP5LevelR6RandomRC8BlockPos);
    MC_VFUNC(void, mc::Biome, getGrassColor__FRC8BlockPos);
    MC_VFUNC(void, mc::Biome, getFoliageColor__FRC8BlockPos);
    MC_VFUNC(void, mc::Biome, setGrassColor__FRC8BlockPosUi);
    MC_VFUNC(void, mc::Biome, setFoliageColor__FRC8BlockPosUi);
    MC_VFUNC(void, mc::Biome, buildSurfaceAt__FP5LevelR6RandomP11ChunkPrimeriT4d);
    MC_VFUNC(void, mc::Biome, buildSurfaceAtDefault__FP5LevelR6RandomP11ChunkPrimeriT4d);
    MC_VFUNC(void, mc::Biome, __pure_virtual_called);
    MC_VFUNC(void, mc::Biome, getTemperatureCategory__CFv);
    MC_VFUNC(bool, mc::Biome, isAlwaysValidSpawn__Fv);
    MC_VFUNC(void, mc::Biome, getWaterColor__Fv);
    MC_VFUNC(void, mc::Biome, getUnderWaterFogColor__Fv);
    MC_VFUNC(void, mc::Biome, getFogDistance__Fv);
    MC_VFUNC(void, mc::Biome, getFogColor__CFfT1);
    MC_VFUNC(bool, mc::Biome, isFoggy__Fv);
    MC_VFUNC(bool, mc::Biome, isNatural__Fv);
};

struct VTable_Biome : public mc_ghs::VTable, public VTable_Biome_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class Biome
{
public:
    enum EBiomeIDs : int
    {
        BiomeID_OCEAN = 0,
        BiomeID_PLAINS = 1,
        BiomeID_DESERT = 2,
        BiomeID_EXTREME_HILLS = 3,
        BiomeID_FOREST = 4,
        BiomeID_TAIGA = 5,
        BiomeID_SWAMPLAND = 6,
        BiomeID_RIVER = 7,
        BiomeID_HELL = 8,
        BiomeID_THE_END = 9,
        BiomeID_FROZEN_OCEAN = 10,
        BiomeID_FROZEN_RIVER = 11,
        BiomeID_ICE_PLAINS = 12,
        BiomeID_ICE_MOUNTAINS = 13,
        BiomeID_MUSHROOM_ISLAND = 14,
        BiomeID_MUSHROOM_ISLAND_SHORE = 15,
        BiomeID_BEACH = 16,
        BiomeID_DESERT_HILLS = 17,
        BiomeID_FOREST_HILLS = 18,
        BiomeID_TAIGA_HILLS = 19,
        BiomeID_EXTREME_HILLS_EDGE = 20,
        BiomeID_JUNGLE = 21,
        BiomeID_JUNGLE_HILLS = 22,
        BiomeID_JUNGLE_EDGE = 23,
        BiomeID_DEEP_OCEAN = 24,
        BiomeID_STONE_BEACH = 25,
        BiomeID_COLD_BEACH = 26,
        BiomeID_BIRCH_FOREST = 27,
        BiomeID_BIRCH_FOREST_HILLS = 28,
        BiomeID_ROOFED_FOREST = 29,
        BiomeID_COLD_TAIGA = 30,
        BiomeID_COLD_TAIGA_HILLS = 31,
        BiomeID_MEGA_TAIGA = 32,
        BiomeID_MEGA_TAIGA_HILLS = 33,
        BiomeID_EXTREME_HILLS_PLUS = 34,
        BiomeID_SAVANNA = 35,
        BiomeID_SAVANNA_PLATEAU = 36,
        BiomeID_MESA = 37,
        BiomeID_MESA_PLATEAU_F = 38,
        BiomeID_MESA_PLATEAU = 39,
        BiomeID_THE_VOID = 127,
        BiomeID_SUNFLOWER_PLAINS = 129,
        BiomeID_DESERT_M = 130,
        BiomeID_EXTREME_HILLS_M = 131,
        BiomeID_FLOWER_FOREST = 132,
        BiomeID_TAIGA_M = 133,
        BiomeID_SWAMPLAND_M = 134,
        BiomeID_ICE_PLAINS_SPIKES = 140,
        BiomeID_JUNGLE_M = 149,
        BiomeID_JUNGLE_EDGE_M = 151,
        BiomeID_BIRCH_FOREST_M = 155,
        BiomeID_BIRCH_FOREST_HILLS_M = 156,
        BiomeID_ROOFED_FOREST_M = 157,
        BiomeID_COLD_TAIGA_M = 158,
        BiomeID_MEGA_SPRUCE_TAIGA = 160,
        BiomeID_REDWOOD_TAIGA_HILLS_M = 161,
        BiomeID_EXTREME_HILLS_PLUS_M = 162,
        BiomeID_SAVANNA_M = 163,
        BiomeID_SAVANNA_PLATEAU_M = 164,
        BiomeID_MESA_BRYCE = 165,
        BiomeID_MESA_PLATEAU_F_M = 166,
        BiomeID_MESA_PLATEAU_M = 167,
        BiomeID_LIMIT = 256,
    };

    class MobSpawnerData
    {
    public:
        void __dt(bool disposing = true)
        {
            ((void(*)(MobSpawnerData*,bool))0x020B1D74)(this, disposing);
        }
    };
    class BiomeProperties
    {
    public:
        void setDepthAndScale(MC_UNDEFINED_TYPE(Biome::BiomeHeight) const &arg1)
        {
            ((void(*)(BiomeProperties*,MC_UNDEFINED_TYPE(Biome::BiomeHeight) const&))0x020ED204)(this, arg1);
        }
        static BiomeProperties *__ct(BiomeProperties *ptr, const mstd::wstring &arg2)
        {
            return ((BiomeProperties*(*)(BiomeProperties*,const mstd::wstring&))0x020ED218)(ptr, arg2);
        }
        void setTemperatureAndDownfall(float arg1, float arg2)
        {
            ((void(*)(BiomeProperties*,float,float))0x020ED330)(this, arg1, arg2);
        }
        void scale(float arg1)
        {
            ((void(*)(BiomeProperties*,float))0x020ED9B8)(this, arg1);
        }
        void depth(float arg1)
        {
            ((void(*)(BiomeProperties*,float))0x020ED9C0)(this, arg1);
        }
        void dry()
        {
            ((void(*)(BiomeProperties*))0x020ED9C8)(this);
        }
        void waterColor(int arg1)
        {
            ((void(*)(BiomeProperties*,int))0x020ED9D4)(this, arg1);
        }
        void snow()
        {
            ((void(*)(BiomeProperties*))0x020ED9DC)(this);
        }
        void mutated(int arg1)
        {
            ((void(*)(BiomeProperties*,int))0x020ED9E8)(this, arg1);
        }
    };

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
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    EBiomeIDs biomeId;
    unsigned int field_0x58;
    unsigned int field_0x5C;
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
    unsigned int field_0xB8;
    unsigned int field_0xBC;
    unsigned int field_0xC0;
    unsigned int field_0xC4;
    unsigned int field_0xC8;
    unsigned int field_0xCC;
    unsigned int field_0xD0;
    unsigned int field_0xD4;
    unsigned int field_0xD8;
    unsigned int field_0xDC;
    unsigned int field_0xE0;
    unsigned int field_0xE4;
    unsigned int field_0xE8;
    unsigned int field_0xEC;
    unsigned int field_0xF0;
    unsigned int field_0xF4;
    unsigned int field_0xF8;
    unsigned int field_0xFC;
    unsigned int field_0x100;
    unsigned int field_0x104;
    unsigned int field_0x108;
    unsigned int field_0x10C;
    unsigned int field_0x110;
    unsigned int field_0x114;
    unsigned int field_0x118;
    unsigned int field_0x11C;
    unsigned int field_0x120;
    unsigned int field_0x124;
    mc_ghs::VTable *vtable;
    unsigned int field_0x12C;
    unsigned int field_0x130;
    unsigned int field_0x134;
    unsigned int field_0x138;
    unsigned int field_0x13C;
    unsigned int field_0x140;
    unsigned int field_0x144;
    unsigned int field_0x148;
    unsigned int field_0x14C;
    unsigned int field_0x150;
    unsigned int field_0x154;
    unsigned int field_0x158;
    unsigned int field_0x15C;
    unsigned int field_0x160;
    unsigned int field_0x164;
    unsigned int field_0x168;
    unsigned int field_0x16C;
    unsigned int field_0x170;
    unsigned int field_0x174;
    unsigned int field_0x178;
    unsigned int field_0x17C;
    unsigned int field_0x180;
    unsigned int field_0x184;
    unsigned int field_0x188;
    unsigned int field_0x18C;
    unsigned int field_0x190;
    unsigned int field_0x194;
    unsigned int field_0x198;
    unsigned int field_0x19C;
    unsigned int field_0x1A0;
    unsigned int field_0x1A4;
    unsigned int field_0x1A8;
    unsigned int field_0x1AC;
    unsigned int field_0x1B0;
    unsigned int field_0x1B4;
    unsigned int field_0x1B8;
    unsigned int field_0x1BC;
    unsigned int field_0x1C0;
    unsigned int field_0x1C4;
    unsigned int field_0x1C8;
    unsigned int field_0x1CC;
    unsigned int field_0x1D0;
    unsigned int field_0x1D4;
    unsigned int field_0x1D8;
    unsigned int field_0x1DC;
    unsigned int field_0x1E0;
    unsigned int field_0x1E4;
    unsigned int field_0x1E8;
    unsigned int field_0x1EC;
    unsigned int field_0x1F0;
    unsigned int field_0x1F4;
    unsigned int field_0x1F8;
    unsigned int field_0x1FC;
    unsigned int field_0x200;
    unsigned int field_0x204;
    unsigned int field_0x208;
    unsigned int field_0x20C;
    unsigned int field_0x210;
    unsigned int field_0x214;
    unsigned int field_0x218;
    unsigned int field_0x21C;
    unsigned int field_0x220;
    unsigned int field_0x224;
    unsigned int field_0x228;
    unsigned int field_0x22C;
    unsigned int field_0x230;
    unsigned int field_0x234;
    unsigned int field_0x238;
    unsigned int field_0x23C;
    unsigned int field_0x240;
    unsigned int field_0x244;
    unsigned int field_0x248;
    unsigned int field_0x24C;
    unsigned int field_0x250;
    unsigned int field_0x254;
    unsigned int field_0x258;
    unsigned int field_0x25C;
    unsigned int field_0x260;
    unsigned int field_0x264;
    unsigned int field_0x268;
    unsigned int field_0x26C;
    unsigned int field_0x270;
    unsigned int field_0x274;
    unsigned int field_0x278;
    unsigned int field_0x27C;
    unsigned int field_0x280;
    unsigned int field_0x284;
    unsigned int field_0x288;
    unsigned int field_0x28C;
    unsigned int field_0x290;
    unsigned int field_0x294;
    unsigned int field_0x298;
    unsigned int field_0x29C;
    unsigned int field_0x2A0;
    unsigned int field_0x2A4;
    unsigned int field_0x2A8;
    unsigned int field_0x2AC;
    unsigned int field_0x2B0;
    unsigned int field_0x2B4;
    unsigned int field_0x2B8;
    unsigned int field_0x2BC;
    unsigned int field_0x2C0;
    unsigned int field_0x2C4;
    unsigned int field_0x2C8;
    unsigned int field_0x2CC;
    unsigned int field_0x2D0;
    unsigned int field_0x2D4;
    unsigned int field_0x2D8;
    unsigned int field_0x2DC;
    unsigned int field_0x2E0;
    unsigned int field_0x2E4;
    unsigned int field_0x2E8;
    unsigned int field_0x2EC;
    unsigned int field_0x2F0;
    unsigned int field_0x2F4;
    unsigned int field_0x2F8;
    unsigned int field_0x2FC;

    mc_vtbl::VTable_Biome *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_Biome*>(vtable);
    }
    bool isFoggy()
    {
        return ((bool(*)(Biome*))0x020B1D64)(this);
    }
    bool isNatural()
    {
        return ((bool(*)(Biome*))0x020B1D6C)(this);
    }
    void setWaterSkyColor(eMinecraftColour arg1, eMinecraftColour arg2)
    {
        ((void(*)(Biome*,eMinecraftColour,eMinecraftColour))0x020ED2F4)(this, arg1, arg2);
    }
    void setNameAndDescription(int arg1, int arg2)
    {
        ((void(*)(Biome*,int,int))0x020ED300)(this, arg1, arg2);
    }
    void setPreviewColor(eMinecraftColour arg1)
    {
        ((void(*)(Biome*,eMinecraftColour))0x020ED30C)(this, arg1);
    }
    void setRunDepthAndFloorBlock(unsigned int arg1, unsigned int arg2, MC_UNDEFINED_TYPE(Biome::BlockPair) arg3)
    {
        ((void(*)(Biome*,unsigned int,unsigned int,MC_UNDEFINED_TYPE(Biome::BlockPair)))0x020ED314)(this, arg1, arg2, arg3);
    }
    void getBiomeType()
    {
        ((void(*)(Biome*))0x020ED33C)(this);
    }
    void setSnowAccumulation(float arg1, float arg2)
    {
        ((void(*)(Biome*,float,float))0x020ED8E4)(this, arg1, arg2);
    }
    static void staticCtor()
    {
        ((void(*)())0x020ED9F0)();
    }
    static void getId(Biome *arg1)
    {
        ((void(*)(Biome*))0x020F35F8)(arg1);
    }
    static void byId(int arg1)
    {
        ((void(*)(int))0x020F3600)(arg1);
    }
    static void byNameId(std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>> arg1)
    {
        ((void(*)(std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>))0x020F4388)(arg1);
    }
    void createDecorator()
    {
        ((void(*)(Biome*))0x020F4C08)(this);
    }
    static Biome *__ct(Biome *ptr, Biome::EBiomeIDs arg2, MC_UNDEFINED_TYPE(Biome::BiomeType) arg3, Biome::BiomeProperties *arg4)
    {
        return ((Biome*(*)(Biome*,Biome::EBiomeIDs,MC_UNDEFINED_TYPE(Biome::BiomeType),Biome::BiomeProperties*))0x020F4C50)(ptr, arg2, arg3, arg4);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Biome*,bool))0x020F55E8)(this, disposing);
    }
    void getPreviewColor()
    {
        ((void(*)(Biome*))0x020F575C)(this);
    }
    void getTreeFeature(Random &arg1)
    {
        ((void(*)(Biome*,Random&))0x020F5764)(this, arg1);
    }
    void getGrassFeature(Random &arg1)
    {
        ((void(*)(Biome*,Random&))0x020F57D8)(this, arg1);
    }
    void getRandomFlower(Random &arg1, BlockPos const &arg2)
    {
        ((void(*)(Biome*,Random&,BlockPos const&))0x020F57F4)(this, arg1, arg2);
    }
    void clearDefaultFriendlies()
    {
        ((void(*)(Biome*))0x020F5850)(this);
    }
    void getMinSnowLayers()
    {
        ((void(*)(Biome*))0x020F5864)(this);
    }
    void getMaxSnowLayers()
    {
        ((void(*)(Biome*))0x020F5890)(this);
    }
    void getSkyColor(float arg1)
    {
        ((void(*)(Biome*,float))0x020F58BC)(this, arg1);
    }
    void getMobs(MobCategory *arg1)
    {
        ((void(*)(Biome*,MobCategory*))0x020F5A08)(this, arg1);
    }
    bool isSnowCovered()
    {
        return ((bool(*)(Biome*))0x020F5AE8)(this);
    }
    bool hasSnow()
    {
        return ((bool(*)(Biome*))0x020F5B18)(this);
    }
    bool hasRain()
    {
        return ((bool(*)(Biome*))0x020F5B28)(this);
    }
    void getDownfall()
    {
        ((void(*)(Biome*))0x020F5B7C)(this);
    }
    bool isHumid()
    {
        return ((bool(*)(Biome*))0x020F5B84)(this);
    }
    void getCreatureProbability()
    {
        ((void(*)(Biome*))0x020F5BC4)(this);
    }
    void getTemperature()
    {
        ((void(*)(Biome*))0x020F5BD0)(this);
    }
    void getTemperature(BlockPos const &arg1)
    {
        ((void(*)(Biome*,BlockPos const&))0x020F5BD8)(this, arg1);
    }
    void decorate(Level *arg1, Random &arg2, BlockPos const &arg3)
    {
        ((void(*)(Biome*,Level*,Random&,BlockPos const&))0x020F5D54)(this, arg1, arg2, arg3);
    }
    void getGrassColor(BlockPos const &arg1)
    {
        ((void(*)(Biome*,BlockPos const&))0x020F5D74)(this, arg1);
    }
    void getFoliageColor(BlockPos const &arg1)
    {
        ((void(*)(Biome*,BlockPos const&))0x020F5E5C)(this, arg1);
    }
    void setGrassColor(BlockPos const &arg1, unsigned int arg2)
    {
        ((void(*)(Biome*,BlockPos const&,unsigned int))0x020F5F44)(this, arg1, arg2);
    }
    void setFoliageColor(BlockPos const &arg1, unsigned int arg2)
    {
        ((void(*)(Biome*,BlockPos const&,unsigned int))0x020F603C)(this, arg1, arg2);
    }
    void buildSurfaceAt(Level *arg1, Random &arg2, ChunkPrimer *arg3, int arg4, int arg5, double arg6)
    {
        ((void(*)(Biome*,Level*,Random&,ChunkPrimer*,int,int,double))0x020F6134)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void buildSurfaceAtDefault(Level *arg1, Random &arg2, ChunkPrimer *arg3, int arg4, int arg5, double arg6)
    {
        ((void(*)(Biome*,Level*,Random&,ChunkPrimer*,int,int,double))0x020F6144)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void getTemperatureCategory()
    {
        ((void(*)(Biome*))0x020F6610)(this);
    }
    static void getBiomes()
    {
        ((void(*)())0x020F667C)();
    }
    static void getBiome(int arg1, Biome *arg2)
    {
        ((void(*)(int,Biome*))0x020F6688)(arg1, arg2);
    }
    static void getBiome(int arg1)
    {
        ((void(*)(int))0x020F66BC)(arg1);
    }
    bool isAlwaysValidSpawn()
    {
        return ((bool(*)(Biome*))0x020F66D0)(this);
    }
    void getDepth()
    {
        ((void(*)(Biome*))0x020F66D8)(this);
    }
    void getScale()
    {
        ((void(*)(Biome*))0x020F66E0)(this);
    }
    void getDefaultBiomeTemperature()
    {
        ((void(*)(Biome*))0x020F66E8)(this);
    }
    void getWaterColor()
    {
        ((void(*)(Biome*))0x020F66F0)(this);
    }
    void getUnderWaterFogColor()
    {
        ((void(*)(Biome*))0x020F6750)(this);
    }
    void getFogDistance()
    {
        ((void(*)(Biome*))0x020F67B0)(this);
    }
    void getFogColor(float arg1, float arg2)
    {
        ((void(*)(Biome*,float,float))0x020F6830)(this, arg1, arg2);
    }
    void getName(bool arg1)
    {
        ((void(*)(Biome*,bool))0x020F69A4)(this, arg1);
    }
    void getDescription()
    {
        ((void(*)(Biome*))0x020F6AD0)(this);
    }
    static void generateColoursDebugOutput()
    {
        ((void(*)())0x020F6C1C)();
    }
    void getOceanRuinConfig()
    {
        ((void(*)(Biome*))0x020F6C20)(this);
    }

    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    void invoke_getTreeFeature() { getVTable()->getTreeFeature__FR6Random(this); }
    void invoke_getGrassFeature() { getVTable()->getGrassFeature__FR6Random(this); }
    void invoke_getRandomFlower() { getVTable()->getRandomFlower__FR6RandomRC8BlockPos(this); }
    void invoke_getSkyColor(float arg1) { getVTable()->getSkyColor__Ff(this, arg1); }
    bool invoke_hasSnow() { return getVTable()->hasSnow__Fv(this); }
    bool invoke_hasRain() { return getVTable()->hasRain__Fv(this); }
    bool invoke_isHumid() { return getVTable()->isHumid__Fv(this); }
    void invoke_getCreatureProbability() { getVTable()->getCreatureProbability__Fv(this); }
    void invoke_getTemperature() { getVTable()->getTemperature__FRC8BlockPos(this); }
    void invoke_decorate() { getVTable()->decorate__FP5LevelR6RandomRC8BlockPos(this); }
    void invoke_getGrassColor() { getVTable()->getGrassColor__FRC8BlockPos(this); }
    void invoke_getFoliageColor() { getVTable()->getFoliageColor__FRC8BlockPos(this); }
    void invoke_setGrassColor() { getVTable()->setGrassColor__FRC8BlockPosUi(this); }
    void invoke_setFoliageColor() { getVTable()->setFoliageColor__FRC8BlockPosUi(this); }
    void invoke_buildSurfaceAt() { getVTable()->buildSurfaceAt__FP5LevelR6RandomP11ChunkPrimeriT4d(this); }
    void invoke_buildSurfaceAtDefault() { getVTable()->buildSurfaceAtDefault__FP5LevelR6RandomP11ChunkPrimeriT4d(this); }
    void invoke___pure_virtual_called() { getVTable()->__pure_virtual_called(this); }
    void invoke_getTemperatureCategory() { getVTable()->getTemperatureCategory__CFv(this); }
    bool invoke_isAlwaysValidSpawn() { return getVTable()->isAlwaysValidSpawn__Fv(this); }
    void invoke_getWaterColor() { getVTable()->getWaterColor__Fv(this); }
    void invoke_getUnderWaterFogColor() { getVTable()->getUnderWaterFogColor__Fv(this); }
    void invoke_getFogDistance() { getVTable()->getFogDistance__Fv(this); }
    void invoke_getFogColor() { getVTable()->getFogColor__CFfT1(this); }
    bool invoke_isFoggy() { return getVTable()->isFoggy__Fv(this); }
    bool invoke_isNatural() { return getVTable()->isNatural__Fv(this); }
};
MC_CHECK_SIZE(Biome, 0x300);

} // namespace mc
