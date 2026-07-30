#pragma once

#include <libs/mc/client/sound/SoundSource.hpp>
#include <libs/mc/entity/player/PlayerUID.hpp>
#include "LevelSource.hpp"
#include "levelgen/structure/BoundingBox.hpp"
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/std/vector.hpp>
#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/util/ArrayWithLength.hpp>
#include <libs/mc/util/LightLayer.hpp>
#include <libs/mc/util/ePARTICLE_TYPE.hpp>


#include <typeinfo>
#include <unordered_set>

namespace mc
{

template <typename T> class Predicate;
class AABB;
class Biome;
class Block;
class BlockEntity;
class BlockPos;
class BlockState;
class BlockStateImpl;
class CompoundTag;
class Difficulty;
class Dimension;
class EntityTickCache;
class Level;
class Entity;
class LevelChunk;
class LevelData;
class LevelListener;
class LevelSettings;
class LevelStorage;
class LivingEntity;
class Material;
class Packet;
class ParticleType;
class Player;
class Random;
class SavedData;
class SavedDataStorage;
class SoundEvent;
class Vec3;
class WorldBorder;

} // namespace mc

namespace mc_vtbl
{

struct VTable_Level_Functions
{
};

struct VTable_Level : public mc_ghs::VTable, public VTable_Level_Functions
{
    MC_VFUNC(void, mc::Level, __dt__Fv, bool);
    MC_VFUNC(mc::BlockEntity*, mc::Level, getBlockEntity__FRC8BlockPos, mc_boost::shared_ptr<mc::BlockEntity>&, mc::BlockPos const&);
    MC_VFUNC(void, mc::Level, getLightColor__FRC8BlockPosiT2);
    MC_VFUNC(void, mc::Level, getBrightness__FQ2_10LightLayer7varietyRC8BlockPos);
    MC_VFUNC(void, mc::Level, getBrightness__FRC8BlockPosi);
    MC_VFUNC(void, mc::Level, getBrightness__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(void, mc::Level, getBlockState__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(void, mc::Level, getBlockState__FR15EntityTickCacheRC8BlockPos, mc::EntityTickCache&, mc::BlockPos const&);
    MC_VFUNC(void, mc::Level, getBlockState__FP10LevelChunkR15EntityTickCacheRC8BlockPos, mc::LevelChunk*, mc::EntityTickCache&, mc::BlockPos const&);
    MC_VFUNC(int, mc::Level, getBlockId__FiN21, int, int, int);
    MC_VFUNC(void, mc::Level, getBlockId__FR15EntityTickCacheiN22, mc::EntityTickCache&, int, int, int);
    MC_VFUNC(void, mc::Level, getBlockAndExtraBlockId__FiN21PiT4, int, int, int, int*, int*);
    MC_VFUNC(void, mc::Level, getElement__FR15EntityTickCacheiN22, mc::EntityTickCache&, int, int, int);
    MC_VFUNC(void, mc::Level, getElement__FiN21, int, int, int);
    MC_VFUNC(int, mc::Level, getBlockData__FiN21, int, int, int);
    MC_VFUNC(void, mc::Level, getExtraElement__FiN21, int, int, int);
    MC_VFUNC(void, mc::Level, getElementAndExtraElement__FiN21PUsT4);
    MC_VFUNC(mc::Block*, mc::Level, getBlock__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(void, mc::Level, getBlockAndExtraBlock__FRC8BlockPosPP5BlockT2, mc::BlockPos const&, mc::Block**, mc::Block**);
    MC_VFUNC(bool, mc::Level, isSolidRender__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(bool, mc::Level, isEmptyBlock__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(bool, mc::Level, isEmptyWaterBlock__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(void, mc::Level, getBiome__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(void, mc::Level, getBiomeSource__Fv);
    MC_VFUNC(int, mc::Level, getMaxBuildHeight__Fv);
    MC_VFUNC(bool, mc::Level, isAllEmpty__Fv);
    MC_VFUNC(void, mc::Level, getDirectSignal__FRC8BlockPosPC9Direction);
    MC_VFUNC(void, mc::Level, getGeneratorType__Fv);
    MC_VFUNC(void, mc::Level, getExtraBlockId__FiN21, int, int, int);
    MC_VFUNC(void, mc::Level, getExtraBlockData__FiN21, int, int, int);
    MC_VFUNC(void, mc::Level, getExtraBlock__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(void, mc::Level, getLiquidBlock__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(void, mc::Level, getLiquidBlockState__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(void, mc::Level, getExtraBlockState__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(void, mc::Level, postConstruct__Fv);
    MC_VFUNC(void, mc::Level, createChunkSource__Fv);
    MC_VFUNC(void, mc::Level, initializeLevel__FP13LevelSettings);
    MC_VFUNC(void, mc::Level, getServer__Fv);
    MC_VFUNC(void, mc::Level, validateSpawn__Fv);
    MC_VFUNC(bool, mc::Level, hasChunksAt__FiN51b);
    MC_VFUNC(void, mc::Level, hasChunk__FiT1b);
    MC_VFUNC(void, mc::Level, getChunkIfHasChunk__FiT1b);
    MC_VFUNC(bool, mc::Level, isChunkGeneratedAt__FiT1);
    MC_VFUNC(void, mc::Level, setBlock__FRC8BlockPosPC10BlockStateib);
    MC_VFUNC(void, mc::Level, setExtraBlock__FRC8BlockPosPC10BlockStateib);
    MC_VFUNC(void, mc::Level, internalSetBlock__FbRC8BlockPosPC10BlockStateiT1);
    MC_VFUNC(void, mc::Level, setData__FRC8BlockPosiT2b);
    MC_VFUNC(void, mc::Level, setData__FiN41b);
    MC_VFUNC(void, mc::Level, removeBlock__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(void, mc::Level, destroyBlock__FRC8BlockPosb, mc::BlockPos const&, bool);
    MC_VFUNC(void, mc::Level, setBlockAndUpdate__FRC8BlockPosPC10BlockState);
    MC_VFUNC(void, mc::Level, sendBlockUpdated__FRC8BlockPosPC10BlockStateT2ib);
    MC_VFUNC(bool, mc::Level, isBlockToBeTickedAt__FRC8BlockPosP5Block);
    MC_VFUNC(void, mc::Level, getNeighbourBrightnesses__FPiQ2_10LightLayer7varietyiN23);
    MC_VFUNC(void, mc::Level, playSound__FQ2_5boost25shared_ptr__tm__8_6PlayerRC8BlockPosPC10SoundEventQ2_11SoundSource12ESoundSourcefN25);
    MC_VFUNC(void, mc::Level, playSound__FQ2_5boost25shared_ptr__tm__8_6PlayerdN22PC10SoundEventQ2_11SoundSource12ESoundSourcefN27);
    MC_VFUNC(void, mc::Level, playLocalSound__FdN21PC10SoundEventQ2_11SoundSource12ESoundSourcefT6bT6);
    MC_VFUNC(void, mc::Level, addGlobalEntity__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Level, addEntity__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Level, entityAdded__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Level, entityRemoved__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Level, playerRemoved__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Level, removeEntity__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(bool, mc::Level, hasTickNextTick__FRC8BlockPosP5Block);
    MC_VFUNC(void, mc::Level, addToTickNextTick__FRC8BlockPosP5Blocki);
    MC_VFUNC(void, mc::Level, addToTickNextTick__FRC8BlockPosP5BlockiT3);
    MC_VFUNC(void, mc::Level, forceAddBlockTick__FRC8BlockPosP5BlockiT3);
    MC_VFUNC(void, mc::Level, tickEntities__Fv);
    MC_VFUNC(void, mc::Level, tickServerPlayers__Fv);
    MC_VFUNC(void, mc::Level, tick__FQ2_5boost25shared_ptr__tm__8_6Entityb);
    MC_VFUNC(void, mc::Level, tick__Fv);
    MC_VFUNC(void, mc::Level, explode__FQ2_5boost25shared_ptr__tm__8_6EntitydN22fbN46T5);
    MC_VFUNC(void, mc::Level, blockEntityAddedExtra__FQ2_5boost32shared_ptr__tm__14_11BlockEntity);
    MC_VFUNC(void, mc::Level, blockEntityRemovedExtra__FQ2_5boost32shared_ptr__tm__14_11BlockEntity);
    MC_VFUNC(void, mc::Level, tickWeather__Fb, bool);
    MC_VFUNC(void, mc::Level, buildAndPrepareChunksToPoll__Fv);
    MC_VFUNC(void, mc::Level, getChunkPollRange__Fv);
    MC_VFUNC(void, mc::Level, tickClientSideBlocks__FiT1P10LevelChunk);
    MC_VFUNC(void, mc::Level, tickBlocks__Fv);
    MC_VFUNC(void, mc::Level, tickPendingTicks__Fb, bool);
    MC_VFUNC(void, mc::Level, fetchTicksInChunk__FP10LevelChunkb);
    MC_VFUNC(void, mc::Level, fetchTicksInArea__FP11BoundingBoxb);
    MC_VFUNC(void, mc::Level, getEntity__Fi, int);
    MC_VFUNC(void, mc::Level, __CPR146__addEntities__FPQ2_3std115vector__tm__100_Q2_5boost25shared_ptr__tm__8_6EntityQ2_3std54allocator__tm__37_Q2_J50JJ56J);
    MC_VFUNC(void, mc::Level, __CPR149__removeEntities__FPQ2_3std115vector__tm__100_Q2_5boost25shared_ptr__tm__8_6EntityQ2_3std54allocator__tm__37_Q2_J53JJ59J);
    MC_VFUNC(void, mc::Level, disconnect__Fb, bool);
    MC_VFUNC(bool, mc::Level, mayInteract__FQ2_5boost25shared_ptr__tm__8_6PlayerRC8BlockPosP5Block);
    MC_VFUNC(void, mc::Level, broadcastEntityEvent__FQ2_5boost25shared_ptr__tm__8_6EntityUci);
    MC_VFUNC(void, mc::Level, blockEvent__FRC8BlockPosP5BlockiT3);
    MC_VFUNC(void, mc::Level, updateSleepingPlayerList__Fv);
    MC_VFUNC(void, mc::Level, createFireworks__FdN51P11CompoundTag);
    MC_VFUNC(void, mc::Level, GetScoreboard__Fv);
    MC_VFUNC(void, mc::Level, updateNeighbourForOutputSignal__FRC8BlockPosP5Block);
    MC_VFUNC(void, mc::Level, sendPacketToServer__FQ2_5boost25shared_ptr__tm__8_6Packet);
    MC_VFUNC(void, mc::Level, findNearestMapFeature__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wRC8BlockPosb);
    MC_VFUNC(bool, mc::Level, newPrimedTntAllowed__Fv);
    MC_VFUNC(bool, mc::Level, newFallingBlockAllowed__Fv);
    MC_VFUNC(bool, mc::Level, explodeNextEnderCrystal__Fv);
    MC_VFUNC(bool, mc::Level, AllPlayersAreSleeping__Fv);
};
    
} // namespace mc_vtbl

namespace mc
{

class Level : public LevelSource
{
public:
    class RangeModifier
    {
    public:
        void __dt(bool disposing = true)
        {
            ((void(*)(RangeModifier*,bool))0x026C2DB8)(this, disposing);
        }
    };

    enum ESPAWN_TYPE
    {
    };

    mc_ghs::VTable *vtable;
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
    mstd::vector<mc_boost::shared_ptr<Entity>> entities;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    unsigned int field_0x54;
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
    mstd::vector<mc_boost::shared_ptr<Player>> players;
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
    Random *random;
    unsigned int field_0x12C;
    Dimension *dimension;
    unsigned int field_0x134;
    unsigned int field_0x138;
    unsigned int field_0x13C;
    unsigned int field_0x140;
    unsigned int field_0x144;
    unsigned int field_0x148;
    unsigned int field_0x14C;
    unsigned int field_0x150;
    LevelData *levelData;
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
    WorldBorder *worldBorder;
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
    mstd::vector<mc_boost::shared_ptr<LivingEntity>> livingEntities;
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

    Dimension *getDimension()
    {
        return dimension;
    }

    mc_vtbl::VTable_Level *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_Level*>(vtable);
    }

    bool isWaterAt(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x0253C498)(this, arg1);
    }
    bool shouldFreeze(BlockPos const &arg1, bool arg2)
    {
        return ((bool(*)(Level*,BlockPos const&,bool))0x0253C4E8)(this, arg1, arg2);
    }
    bool shouldFreezeIgnoreNeighbors(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x0253C740)(this, arg1);
    }
    void getSeed()
    {
        ((void(*)(Level*))0x0253DCC8)(this);
    }
    LevelData *getLevelData()
    {
        return ((LevelData*(*)(Level*))0x0254421C)(this);
    }
    void clampWithinLevelBounds(double &arg1, double &arg2, double arg3)
    {
        ((void(*)(Level*,double&,double&,double))0x02544224)(this, arg1, arg2, arg3);
    }
    bool isWithinLevelBounds(int arg1, int arg2)
    {
        return ((bool(*)(Level*,int,int))0x025444A4)(this, arg1, arg2);
    }
    void clampWithinLevelHeight(double &arg1, double arg2)
    {
        ((void(*)(Level*,double&,double))0x0254464C)(this, arg1, arg2);
    }
    static void enableLightingCache()
    {
        ((void(*)())0x02544674)();
    }
    static void destroyLightingCache()
    {
        ((void(*)())0x025446D0)();
    }
    static void getInstaTick()
    {
        ((void(*)())0x02544714)();
    }
    static void setInstaTick(bool arg1)
    {
        ((void(*)(bool))0x02544750)(arg1);
    }
    bool hasEntitiesToRemove()
    {
        return ((bool(*)(Level*))0x02544778)(this);
    }
    void _init()
    {
        ((void(*)(Level*))0x02544D3C)(this);
    }
    static Level *__ct(Level *ptr, mc_boost::shared_ptr<LevelStorage> arg2, LevelData *arg3, Dimension *arg4, bool arg5)
    {
        return ((Level*(*)(Level*,mc_boost::shared_ptr<LevelStorage>,LevelData*,Dimension*,bool))0x02545A34)(ptr, arg2, arg3, arg4, arg5);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Level*,bool))0x02546458)(this, disposing);
    }
    void postConstruct()
    {
        ((void(*)(Level*))0x02546838)(this);
    }
    void getChunk(int arg1, int arg2)
    {
        ((void(*)(Level*,int,int))0x0254683C)(this, arg1, arg2);
    }
    void getChunkAt(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x02546850)(this, arg1);
    }
    bool hasChunkAt(BlockPos const &arg1, bool arg2)
    {
        return ((bool(*)(Level*,BlockPos const&,bool))0x02546870)(this, arg1, arg2);
    }
    bool hasChunkAt(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x02546894)(this, arg1);
    }
    void getBiome(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x025468A8)(this, arg1);
    }
    void getBiomeSource()
    {
        ((void(*)(Level*))0x02546994)(this);
    }
    void initializeLevel(LevelSettings *arg1)
    {
        ((void(*)(Level*,LevelSettings*))0x025469A8)(this, arg1);
    }
    void getServer()
    {
        ((void(*)(Level*))0x025469C0)(this);
    }
    void setSpawnPos(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x025469C8)(this, arg1);
    }
    void validateSpawn()
    {
        ((void(*)(Level*))0x025469DC)(this);
    }
    void getSeaLevel()
    {
        ((void(*)(Level*))0x02546A3C)(this);
    }
    void getTopBlockState(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x02546A44)(this, arg1);
    }
    bool isInWorldBounds(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x02546BA0)(this, arg1);
    }
    bool isInWorldBounds(int arg1, int arg2, int arg3)
    {
        return ((bool(*)(Level*,int,int,int))0x02546BB4)(this, arg1, arg2, arg3);
    }
    bool isOutsideBuildHeight(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x02546BC4)(this, arg1);
    }
    bool isEmptyBlock(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x02546BE0)(this, arg1);
    }
    bool isEmptyWaterBlock(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x02546C20)(this, arg1);
    }
    bool hasChunksAt(BlockPos const &arg1, int arg2, bool arg3)
    {
        return ((bool(*)(Level*,BlockPos const&,int,bool))0x02546C70)(this, arg1, arg2, arg3);
    }
    bool hasChunksAt(BlockPos const &arg1, int arg2)
    {
        return ((bool(*)(Level*,BlockPos const&,int))0x02546CAC)(this, arg1, arg2);
    }
    bool hasChunksAt(BlockPos const &arg1, BlockPos const &arg2, bool arg3)
    {
        return ((bool(*)(Level*,BlockPos const&,BlockPos const&,bool))0x02546CC0)(this, arg1, arg2, arg3);
    }
    bool hasChunksAt(BlockPos const &arg1, BlockPos const &arg2)
    {
        return ((bool(*)(Level*,BlockPos const&,BlockPos const&))0x02546CF4)(this, arg1, arg2);
    }
    bool hasChunksAt(BoundingBox arg1, bool arg2)
    {
        return ((bool(*)(Level*,BoundingBox,bool))0x02546D08)(this, arg1, arg2);
    }
    bool hasChunksAt(BoundingBox arg1)
    {
        return ((bool(*)(Level*,BoundingBox))0x02546D38)(this, arg1);
    }
    void reallyHasChunk(int arg1, int arg2)
    {
        ((void(*)(Level*,int,int))0x02546DA0)(this, arg1, arg2);
    }
    void reallyHasChunkAt(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x02546DB4)(this, arg1);
    }
    void reallyHasChunksAt(BlockPos const &arg1, BlockPos const &arg2)
    {
        ((void(*)(Level*,BlockPos const&,BlockPos const&))0x02546E38)(this, arg1, arg2);
    }
    bool hasChunksAt(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, bool arg7)
    {
        return ((bool(*)(Level*,int,int,int,int,int,int,bool))0x02547370)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void getChunkAt(int arg1, int arg2)
    {
        ((void(*)(Level*,int,int))0x025475AC)(this, arg1, arg2);
    }
    void getChunkLoadedOrUnloadedAt(int arg1, int arg2)
    {
        ((void(*)(Level*,int,int))0x025475C4)(this, arg1, arg2);
    }
    bool isChunkGeneratedAt(int arg1, int arg2)
    {
        return ((bool(*)(Level*,int,int))0x025475E0)(this, arg1, arg2);
    }
    void setBlock(BlockPos const &arg1, BlockState const *arg2, int arg3, bool arg4)
    {
        ((void(*)(Level*,BlockPos const&,BlockState const*,int,bool))0x02547678)(this, arg1, arg2, arg3, arg4);
    }
    void setExtraBlock(BlockPos const &arg1, BlockState const *arg2, int arg3, bool arg4)
    {
        ((void(*)(Level*,BlockPos const&,BlockState const*,int,bool))0x0254769C)(this, arg1, arg2, arg3, arg4);
    }
    void setBlockBrightnessChanged(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x025476C0)(this, arg1);
    }
    void setBrightness(LightLayer::variety arg1, BlockPos const &arg2, int arg3, bool arg4)
    {
        ((void(*)(Level*,LightLayer::variety,BlockPos const&,int,bool))0x0254772C)(this, arg1, arg2, arg3, arg4);
    }
    void getBrightnessCached(unsigned int *arg1, LightLayer::variety arg2, int arg3, int arg4, int arg5)
    {
        ((void(*)(Level*,unsigned int*,LightLayer::variety,int,int,int))0x025478D8)(this, arg1, arg2, arg3, arg4, arg5);
    }
    bool canSeeSky(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x02547B1C)(this, arg1);
    }
    void getEmissionCached(unsigned int *arg1, Block *arg2, BlockPos const &arg3)
    {
        ((void(*)(Level*,unsigned int*,Block*,BlockPos const&))0x02547B68)(this, arg1, arg2, arg3);
    }
    void getExpectedLight(unsigned int *arg1, BlockPos const &arg2, LightLayer::variety arg3, bool arg4)
    {
        ((void(*)(Level*,unsigned int*,BlockPos const&,LightLayer::variety,bool))0x02547E40)(this, arg1, arg2, arg3, arg4);
    }
    void getBlockingCached(unsigned int *arg1, LightLayer::variety arg2, Block *arg3, Block *arg4, BlockPos const &arg5)
    {
        ((void(*)(Level*,unsigned int*,LightLayer::variety,Block*,Block*,BlockPos const&))0x02548244)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void initCachePartial(unsigned int *arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(Level*,unsigned int*,int,int,int))0x025485A4)(this, arg1, arg2, arg3, arg4);
    }
    void initCacheComplete(unsigned int *arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(Level*,unsigned int*,int,int,int))0x02548688)(this, arg1, arg2, arg3, arg4);
    }
    void setBrightnessCached(unsigned int *arg1, unsigned long long *arg2, LightLayer::variety arg3, int arg4, int arg5, int arg6, int arg7)
    {
        ((void(*)(Level*,unsigned int*,unsigned long long*,LightLayer::variety,int,int,int,int))0x02548880)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void setBlocksDirty(BlockPos const &arg1, BlockPos const &arg2)
    {
        ((void(*)(Level*,BlockPos const&,BlockPos const&))0x02548A70)(this, arg1, arg2);
    }
    void flushCache(unsigned int *arg1, unsigned long long arg2, LightLayer::variety arg3)
    {
        ((void(*)(Level*,unsigned int*,unsigned long long,LightLayer::variety))0x02548AEC)(this, arg1, arg2, arg3);
    }
    void checkLight(LightLayer::variety arg1, BlockPos const &arg2, bool arg3, bool arg4)
    {
        ((void(*)(Level*,LightLayer::variety,BlockPos const&,bool,bool))0x025490A8)(this, arg1, arg2, arg3, arg4);
    }
    void checkLight(BlockPos const &arg1, bool arg2, bool arg3)
    {
        ((void(*)(Level*,BlockPos const&,bool,bool))0x02549D90)(this, arg1, arg2, arg3);
    }
    void neighborChanged(BlockPos const &arg1, Block *arg2, BlockPos const &arg3)
    {
        ((void(*)(Level*,BlockPos const&,Block*,BlockPos const&))0x02549EEC)(this, arg1, arg2, arg3);
    }
    void observedNeighborChanged(BlockPos const &arg1, Block *arg2, BlockPos const &arg3)
    {
        ((void(*)(Level*,BlockPos const&,Block*,BlockPos const&))0x02549FCC)(this, arg1, arg2, arg3);
    }
    void updateObservingBlocksAt(BlockPos const &arg1, Block *arg2)
    {
        ((void(*)(Level*,BlockPos const&,Block*))0x0254A080)(this, arg1, arg2);
    }
    void updateNeighborsAt(BlockPos const &arg1, Block *arg2, bool arg3)
    {
        ((void(*)(Level*,BlockPos const&,Block*,bool))0x0254A20C)(this, arg1, arg2, arg3);
    }
    void blockUpdated(BlockPos const &arg1, Block *arg2, bool arg3)
    {
        ((void(*)(Level*,BlockPos const&,Block*,bool))0x0254A3C8)(this, arg1, arg2, arg3);
    }
    void internalSetBlock(bool arg1, BlockPos const &arg2, BlockState const *arg3, int arg4, bool arg5)
    {
        ((void(*)(Level*,bool,BlockPos const&,BlockState const*,int,bool))0x0254A3D8)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void setData(BlockPos const &arg1, int arg2, int arg3, bool arg4)
    {
        ((void(*)(Level*,BlockPos const&,int,int,bool))0x0254A7E4)(this, arg1, arg2, arg3, arg4);
    }
    void setData(int arg1, int arg2, int arg3, int arg4, int arg5, bool arg6)
    {
        ((void(*)(Level*,int,int,int,int,int,bool))0x0254A810)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void setBlockAndData(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
    {
        ((void(*)(Level*,int,int,int,int,int,int))0x0254AAC0)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void removeBlock(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x0254AD9C)(this, arg1);
    }
    void levelEvent(mc_boost::shared_ptr<Player> arg1, int arg2, BlockPos const &arg3, int arg4)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Player>,int,BlockPos const&,int))0x0254AE14)(this, arg1, arg2, arg3, arg4);
    }
    void levelEvent(int arg1, BlockPos const &arg2, int arg3)
    {
        ((void(*)(Level*,int,BlockPos const&,int))0x0254AF40)(this, arg1, arg2, arg3);
    }
    void destroyBlock(BlockPos const &arg1, bool arg2)
    {
        ((void(*)(Level*,BlockPos const&,bool))0x0254B014)(this, arg1, arg2);
    }
    void setBlockAndUpdate(BlockPos const &arg1, BlockState const *arg2)
    {
        ((void(*)(Level*,BlockPos const&,BlockState const*))0x0254B144)(this, arg1, arg2);
    }
    void sendBlockUpdated(BlockPos const &arg1, BlockState const *arg2, BlockState const *arg3, int arg4, bool arg5)
    {
        ((void(*)(Level*,BlockPos const&,BlockState const*,BlockState const*,int,bool))0x0254B15C)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void lightColumnChanged(int arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(Level*,int,int,int,int))0x0254B1E0)(this, arg1, arg2, arg3, arg4);
    }
    void updateNeighborsAtExceptFromFacing(BlockPos const &arg1, Block *arg2, Direction const *arg3)
    {
        ((void(*)(Level*,BlockPos const&,Block*,Direction const*))0x0254B7D0)(this, arg1, arg2, arg3);
    }
    bool isBlockToBeTickedAt(BlockPos const &arg1, Block *arg2)
    {
        return ((bool(*)(Level*,BlockPos const&,Block*))0x0254B9CC)(this, arg1, arg2);
    }
    bool canSeeSkyFromBelowWater(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x0254B9D4)(this, arg1);
    }
    void getDaytimeRawBrightness(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x0254BBA8)(this, arg1);
    }
    void getRawBrightness(BlockPos const &arg1, bool arg2)
    {
        ((void(*)(Level*,BlockPos const&,bool))0x0254BC74)(this, arg1, arg2);
    }
    void getRawBrightness(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x0254BF10)(this, arg1);
    }
    void getHeightmapHeight(int arg1, int arg2)
    {
        ((void(*)(Level*,int,int))0x0254BF24)(this, arg1, arg2);
    }
    void getHeightmapPos(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x0254BFF8)(this, arg1);
    }
    void getHeightmap(int arg1, int arg2)
    {
        ((void(*)(Level*,int,int))0x0254C08C)(this, arg1, arg2);
    }
    void getLowestHeightmap(int arg1, int arg2)
    {
        ((void(*)(Level*,int,int))0x0254C158)(this, arg1, arg2);
    }
    void getBrightnessPropagate(LightLayer::variety arg1, BlockPos const &arg2)
    {
        ((void(*)(Level*,LightLayer::variety,BlockPos const&))0x0254C244)(this, arg1, arg2);
    }
    void getNeighbourBrightnesses(int *arg1, LightLayer::variety arg2, int arg3, int arg4, int arg5)
    {
        ((void(*)(Level*,int*,LightLayer::variety,int,int,int))0x0254C514)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void getBrightness(LightLayer::variety arg1, BlockPos const &arg2)
    {
        ((void(*)(Level*,LightLayer::variety,BlockPos const&))0x0254C7B0)(this, arg1, arg2);
    }
    void getLightColor(BlockPos const &arg1, int arg2, int arg3)
    {
        ((void(*)(Level*,BlockPos const&,int,int))0x0254C924)(this, arg1, arg2, arg3);
    }
    void getBrightness(BlockPos const &arg1, int arg2)
    {
        ((void(*)(Level*,BlockPos const&,int))0x0254C9BC)(this, arg1, arg2);
    }
    void getBrightness(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x0254CA2C)(this, arg1);
    }
    void getBlockState(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x0254CA88)(this, arg1);
    }
    void getBlockState(EntityTickCache &arg1, BlockPos const &arg2)
    {
        ((void(*)(Level*,EntityTickCache&,BlockPos const&))0x0254CB30)(this, arg1, arg2);
    }
    void getBlockState(LevelChunk *arg1, EntityTickCache &arg2, BlockPos const &arg3)
    {
        ((void(*)(Level*,LevelChunk*,EntityTickCache&,BlockPos const&))0x0254CBBC)(this, arg1, arg2, arg3);
    }
    int getBlockId(int x, int y, int z)
    {
        return ((int(*)(Level*,int,int,int))0x0254CCAC)(this, x, y, z);
    }
    int getBlockId(BlockPos const &pos);
    int getBlockId_OB(int x, int y, int z);
    int getBlockId_OB(BlockPos const &pos);
    int getBlockId(EntityTickCache &arg1, int x, int y, int z)
    {
        return ((int(*)(Level*,EntityTickCache&,int,int,int))0x0254CEEC)(this, arg1, x, y, z);
    }
    void getElement(EntityTickCache &arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(Level*,EntityTickCache&,int,int,int))0x0254CF84)(this, arg1, arg2, arg3, arg4);
    }
    void getElement(int arg1, int arg2, int arg3)
    {
        ((void(*)(Level*,int,int,int))0x0254D034)(this, arg1, arg2, arg3);
    }
    void getExtraElement(int arg1, int arg2, int arg3)
    {
        ((void(*)(Level*,int,int,int))0x0254D0F4)(this, arg1, arg2, arg3);
    }
    void getElementAndExtraElement(int arg1, int arg2, int arg3, unsigned short *arg4, unsigned short *arg5)
    {
        ((void(*)(Level*,int,int,int,unsigned short*,unsigned short*))0x0254D1B4)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void sectionContainsBlockId(int arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(Level*,int,int,int,int))0x0254D288)(this, arg1, arg2, arg3, arg4);
    }
    void getExtraBlockId(int arg1, int arg2, int arg3)
    {
        ((void(*)(Level*,int,int,int))0x0254D364)(this, arg1, arg2, arg3);
    }
    void getBlockAndExtraBlockId(int arg1, int arg2, int arg3, int *arg4, int *arg5)
    {
        ((void(*)(Level*,int,int,int,int*,int*))0x0254D46C)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void getExtraBlock(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x0254D520)(this, arg1);
    }
    void getBlockAndExtraBlock(BlockPos const &arg1, Block * *arg2, Block * *arg3)
    {
        ((void(*)(Level*,BlockPos const&,Block**,Block**))0x0254D568)(this, arg1, arg2, arg3);
    }
    void getLiquidBlock(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x0254D5FC)(this, arg1);
    }
    void getLiquidBlockState(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x0254D670)(this, arg1);
    }
    void getExtraBlockState(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x0254D71C)(this, arg1);
    }
    int getBlockData(int arg1, int arg2, int arg3)
    {
        return ((int(*)(Level*,int,int,int))0x0254D800)(this, arg1, arg2, arg3);
    }
    int getBlockData(BlockPos const &pos);
    void getExtraBlockData(int arg1, int arg2, int arg3)
    {
        ((void(*)(Level*,int,int,int))0x0254D8C8)(this, arg1, arg2, arg3);
    }
    Block *getBlock(BlockPos const &arg1)
    {
        return ((Block *(*)(Level*,BlockPos const&))0x0254D958)(this, arg1);
    }
    bool isSolidRender(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x0254D9D0)(this, arg1);
    }
    bool isDay()
    {
        return ((bool(*)(Level*))0x0254DC0C)(this);
    }
    void clip(Vec3 *arg1, Vec3 *arg2, bool arg3, bool arg4, bool arg5, bool arg6, std::unordered_set<Block*> *arg7, bool arg8)
    {
        ((void(*)(Level*,Vec3*,Vec3*,bool,bool,bool,bool,std::unordered_set<Block*>*,bool))0x0254DC20)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void clip(Vec3 *arg1, Vec3 *arg2)
    {
        ((void(*)(Level*,Vec3*,Vec3*))0x0254EE00)(this, arg1, arg2);
    }
    void clip(Vec3 *arg1, Vec3 *arg2, bool arg3)
    {
        ((void(*)(Level*,Vec3*,Vec3*,bool))0x0254EE44)(this, arg1, arg2, arg3);
    }
    void playSoundToAllPlayers(BlockPos const &arg1, SoundEvent const *arg2, SoundSource::ESoundSource arg3, float arg4, float arg5, float arg6)
    {
        ((void(*)(Level*,BlockPos const&,SoundEvent const*,SoundSource::ESoundSource,float,float,float))0x0254EE84)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void playSound(mc_boost::shared_ptr<Player> arg1, BlockPos const &arg2, SoundEvent const *arg3, SoundSource::ESoundSource arg4, float arg5, float arg6, float arg7)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Player>,BlockPos const&,SoundEvent const*,SoundSource::ESoundSource,float,float,float))0x0254EFB8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void playSound(mc_boost::shared_ptr<Player> arg1, double arg2, double arg3, double arg4, SoundEvent const *arg5, SoundSource::ESoundSource arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Player>,double,double,double,SoundEvent const*,SoundSource::ESoundSource,float,float,float))0x0254F128)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void playLocalSound(double arg1, double arg2, double arg3, SoundEvent const *arg4, SoundSource::ESoundSource arg5, float arg6, float arg7, bool arg8, float arg9)
    {
        ((void(*)(Level*,double,double,double,SoundEvent const*,SoundSource::ESoundSource,float,float,bool,float))0x0254F2F8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void playStreamingMusic(BlockPos const &arg1, SoundEvent const *arg2, bool arg3)
    {
        ((void(*)(Level*,BlockPos const&,SoundEvent const*,bool))0x0254F2FC)(this, arg1, arg2, arg3);
    }
    void addParticle(ePARTICLE_TYPE arg1, bool arg2, double arg3, double arg4, double arg5, double arg6, double arg7, double arg8, arrayWithLength<int> arg9)
    {
        ((void(*)(Level*,ePARTICLE_TYPE,bool,double,double,double,double,double,double,arrayWithLength<int>))0x0254F368)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void addParticle(ParticleType const *arg1, double arg2, double arg3, double arg4, double arg5, double arg6, double arg7, arrayWithLength<int> arg8)
    {
        ((void(*)(Level*,ParticleType const*,double,double,double,double,double,double,arrayWithLength<int>))0x0254F49C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void addAlwaysVisibleParticle(ePARTICLE_TYPE arg1, double arg2, double arg3, double arg4, double arg5, double arg6, double arg7, arrayWithLength<int> arg8)
    {
        ((void(*)(Level*,ePARTICLE_TYPE,double,double,double,double,double,double,arrayWithLength<int>))0x0254F5E0)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void addParticle(ParticleType const *arg1, bool arg2, double arg3, double arg4, double arg5, double arg6, double arg7, double arg8, arrayWithLength<int> arg9)
    {
        ((void(*)(Level*,ParticleType const*,bool,double,double,double,double,double,double,arrayWithLength<int>))0x0254F728)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void addGlobalEntity(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>))0x02550394)(this, arg1);
    }
    void addEntity(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>))0x02550EE4)(this, arg1);
    }
    void entityAdded(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>))0x02551524)(this, arg1);
    }
    void entityRemoved(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>))0x02551650)(this, arg1);
    }
    void playerRemoved(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>))0x0255177C)(this, arg1);
    }
    void removeEntity(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>))0x025518A8)(this, arg1);
    }
    void removeEntityImmediately(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>))0x02551E10)(this, arg1);
    }
    void addListener(LevelListener *arg1)
    {
        ((void(*)(Level*,LevelListener*))0x0255272C)(this, arg1);
    }
    void removeListener(LevelListener *arg1)
    {
        ((void(*)(Level*,LevelListener*))0x025527D0)(this, arg1);
    }
    bool isInsideWorldBorder(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Level*,mc_boost::shared_ptr<Entity>))0x0255282C)(this, arg1);
    }
    void internalGetCollisionAABBs(mc_boost::shared_ptr<Entity> arg1, AABB const *arg2, bool arg3, mstd::vector<AABB*> *arg4, bool arg5, bool arg6, bool arg7)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,AABB const*,bool,mstd::vector<AABB*>*,bool,bool,bool))0x0255309C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void getEntities(mc_boost::shared_ptr<Entity> arg1, AABB const *arg2, Predicate<mc_boost::shared_ptr<Entity>> const *arg3, mstd::vector<mc_boost::shared_ptr<Entity>> *arg4)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,AABB const*,Predicate<mc_boost::shared_ptr<Entity>> const*,mstd::vector<mc_boost::shared_ptr<Entity>>*))0x02553DF4)(this, arg1, arg2, arg3, arg4);
    }
    void getEntities(mc_boost::shared_ptr<Entity> arg1, AABB const *arg2, mstd::vector<mc_boost::shared_ptr<Entity>> *arg3)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,AABB const*,mstd::vector<mc_boost::shared_ptr<Entity>>*))0x025544F0)(this, arg1, arg2, arg3);
    }
    void getCollisionAABBs(mc_boost::shared_ptr<Entity> arg1, AABB const *arg2, bool arg3, bool arg4, bool arg5)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,AABB const*,bool,bool,bool))0x025548E4)(this, arg1, arg2, arg3, arg4, arg5);
    }
    bool hasBlockCubes(AABB const *arg1)
    {
        return ((bool(*)(Level*,AABB const*))0x02554F28)(this, arg1);
    }
    float getTimeOfDay(float unk_f0)
    {
        return ((float(*)(Level*,float))0x0255504C)(this, unk_f0);
    }
    float getRainLevel(float arg1)
    {
        return ((float(*)(Level*,float))0x025550D0)(this, arg1);
    }
    float getThunderLevel(float arg1)
    {
        return ((float(*)(Level*,float))0x025550E4)(this, arg1);
    }
    void getOldSkyDarken(float arg1)
    {
        ((void(*)(Level*,float))0x0255513C)(this, arg1);
    }
    void getSkyDarken(float arg1)
    {
        ((void(*)(Level*,float))0x025552AC)(this, arg1);
    }
    void getSkyColor(mc_boost::shared_ptr<Entity> arg1, float arg2)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,float))0x02555420)(this, arg1, arg2);
    }
    int getMoonPhase()
    {
        return ((int(*)(Level*))0x025558B4)(this);
    }
    void getMoonBrightness()
    {
        ((void(*)(Level*))0x02555918)(this);
    }
    void getSunAngle(float arg1)
    {
        ((void(*)(Level*,float))0x0255598C)(this, arg1);
    }
    void getCloudColor(float arg1)
    {
        ((void(*)(Level*,float))0x025559C4)(this, arg1);
    }
    void getFogColor(mc_boost::shared_ptr<Entity> arg1, float arg2)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,float))0x02555CC4)(this, arg1, arg2);
    }
    void getTopRainBlockPos(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x025561E0)(this, arg1);
    }
    void getTopSolidBlockPos(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x02556248)(this, arg1);
    }
    void getAboveTopSolidBlock(BlockPos const &arg1, bool arg2, bool arg3)
    {
        ((void(*)(Level*,BlockPos const&,bool,bool))0x025563A0)(this, arg1, arg2, arg3);
    }
    void biomeHasRain(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x0255656C)(this, arg1);
    }
    void biomeHasSnow(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x02556640)(this, arg1);
    }
    void getStarBrightness(float arg1)
    {
        ((void(*)(Level*,float))0x02556698)(this, arg1);
    }
    bool hasTickNextTick(BlockPos const &arg1, Block *arg2)
    {
        return ((bool(*)(Level*,BlockPos const&,Block*))0x02556740)(this, arg1, arg2);
    }
    void addToTickNextTick(BlockPos const &arg1, Block *arg2, int arg3)
    {
        ((void(*)(Level*,BlockPos const&,Block*,int))0x02556748)(this, arg1, arg2, arg3);
    }
    void addToTickNextTick(BlockPos const &arg1, Block *arg2, int arg3, int arg4)
    {
        ((void(*)(Level*,BlockPos const&,Block*,int,int))0x0255674C)(this, arg1, arg2, arg3, arg4);
    }
    void forceAddBlockTick(BlockPos const &arg1, Block *arg2, int arg3, int arg4)
    {
        ((void(*)(Level*,BlockPos const&,Block*,int,int))0x02556750)(this, arg1, arg2, arg3, arg4);
    }
    void tick(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>))0x025568D0)(this, arg1);
    }
    void addBlockEntity(mc_boost::shared_ptr<BlockEntity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<BlockEntity>))0x02557658)(this, arg1);
    }
    void AddToBlockEntityList(mc_boost::shared_ptr<BlockEntity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<BlockEntity>))0x025578CC)(this, arg1);
    }
    void tickEntities()
    {
        ((void(*)(Level*))0x025579EC)(this);
    }
    void tickServerPlayers()
    {
        ((void(*)(Level*))0x0255A460)(this);
    }
    void addAllPendingBlockEntities(mstd::vector<mc_boost::shared_ptr<BlockEntity>> &arg1)
    {
        ((void(*)(Level*,mstd::vector<mc_boost::shared_ptr<BlockEntity>>&))0x0255A464)(this, arg1);
    }
    void tick(mc_boost::shared_ptr<Entity> arg1, bool arg2)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,bool))0x0255A788)(this, arg1, arg2);
    }
    bool isUnobstructed(AABB const *arg1, mc_boost::shared_ptr<Entity> arg2)
    {
        return ((bool(*)(Level*,AABB const*,mc_boost::shared_ptr<Entity>))0x0255BEFC)(this, arg1, arg2);
    }
    bool isUnobstructed(AABB const *arg1)
    {
        return ((bool(*)(Level*,AABB const*))0x0255C2F0)(this, arg1);
    }
    void containsAnyBlocks(AABB *arg1)
    {
        ((void(*)(Level*,AABB*))0x0255C3C8)(this, arg1);
    }
    void containsAnyLiquid(AABB *arg1)
    {
        ((void(*)(Level*,AABB*))0x0255C988)(this, arg1);
    }
    void containsAnysolidBlocking(AABB *arg1)
    {
        ((void(*)(Level*,AABB*))0x0255CE28)(this, arg1);
    }
    void containsAnyLiquid_NoLoad(AABB *arg1)
    {
        ((void(*)(Level*,AABB*))0x0255D2C8)(this, arg1);
    }
    void containsFireBlock(AABB *arg1)
    {
        ((void(*)(Level*,AABB*))0x0255D8A0)(this, arg1);
    }
    void containsFireBlock(Entity *arg1, AABB *arg2)
    {
        ((void(*)(Level*,Entity*,AABB*))0x0255DEF4)(this, arg1, arg2);
    }
    void checkAndHandleWater(AABB *arg1, Material *arg2, mc_boost::shared_ptr<Entity> arg3)
    {
        ((void(*)(Level*,AABB*,Material*,mc_boost::shared_ptr<Entity>))0x0255E590)(this, arg1, arg2, arg3);
    }
    void containsMaterial(AABB *arg1, Material *arg2)
    {
        ((void(*)(Level*,AABB*,Material*))0x0255ECD8)(this, arg1, arg2);
    }
    bool isInLava(Entity *arg1, AABB *arg2)
    {
        return ((bool(*)(Level*,Entity*,AABB*))0x0255F208)(this, arg1, arg2);
    }
    void containsLiquid(AABB *arg1, Material *arg2)
    {
        ((void(*)(Level*,AABB*,Material*))0x0255F838)(this, arg1, arg2);
    }
    bool canProvideSupport(BlockPos const &arg1, Direction const *arg2, MC_UNDEFINED_TYPE(EBlockSupportType) arg3)
    {
        return ((bool(*)(Level*,BlockPos const&,Direction const*,MC_UNDEFINED_TYPE(EBlockSupportType)))0x0255FE5C)(this, arg1, arg2, arg3);
    }
    bool isUnderWater(BlockPos const &arg1, BlockState const *arg2)
    {
        return ((bool(*)(Level*,BlockPos const&,BlockState const*))0x0255FF1C)(this, arg1, arg2);
    }
    bool isUnderWater(BlockPos const &arg1, int arg2, int arg3)
    {
        return ((bool(*)(Level*,BlockPos const&,int,int))0x0256030C)(this, arg1, arg2, arg3);
    }
    bool isTouchingMaterial(BlockPos const &arg1, Material const *arg2)
    {
        return ((bool(*)(Level*,BlockPos const&,Material const*))0x02560390)(this, arg1, arg2);
    }
    void explode(mc_boost::shared_ptr<Entity> arg1, double arg2, double arg3, double arg4, float arg5, bool arg6, bool arg7, bool arg8, bool arg9, bool arg10, float arg11)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,double,double,double,float,bool,bool,bool,bool,bool,float))0x025606F8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11);
    }
    void getSeenPercent(Vec3 *arg1, AABB *arg2)
    {
        ((void(*)(Level*,Vec3*,AABB*))0x025609BC)(this, arg1, arg2);
    }
    void extinguishFire(mc_boost::shared_ptr<Player> arg1, BlockPos const &arg2, Direction const *arg3)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Player>,BlockPos const&,Direction const*))0x02560DBC)(this, arg1, arg2, arg3);
    }
    void gatherChunkSourceStats()
    {
        ((void(*)(Level*))0x02560F40)(this);
    }
    void getPendingBlockEntityAt(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x02560F54)(this, arg1);
    }
    void getBlockEntity(mc_boost::shared_ptr<BlockEntity> &result, const BlockPos &blockPos)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<BlockEntity>&,const BlockPos&))0x025612CC)(this, result, blockPos);
    }
    mc_boost::shared_ptr<BlockEntity> getBlockEntity(const BlockPos &blockPos)
    {
        mc_boost::shared_ptr<BlockEntity> blockEntity;
        getBlockEntity(blockEntity, blockPos);
        return blockEntity;
    }
    void setBlockEntity(BlockPos const &arg1, mc_boost::shared_ptr<BlockEntity> arg2)
    {
        ((void(*)(Level*,BlockPos const&,mc_boost::shared_ptr<BlockEntity>))0x02561948)(this, arg1, arg2);
    }
    void removeBlockEntity(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x02561FB0)(this, arg1);
    }
    void markForRemoval(mc_boost::shared_ptr<BlockEntity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<BlockEntity>))0x025629E4)(this, arg1);
    }
    bool isFullAABBBlock(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x02562A58)(this, arg1);
    }
    bool isSolidBlockingBlockInLoadedChunk(BlockPos const &arg1, bool arg2)
    {
        return ((bool(*)(Level*,BlockPos const&,bool))0x02562AF0)(this, arg1, arg2);
    }
    bool isSolidBlockingBlock(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x02562BF4)(this, arg1);
    }
    bool isConsideredSolidBlock(int arg1, int arg2, int arg3)
    {
        return ((bool(*)(Level*,int,int,int))0x02562C30)(this, arg1, arg2, arg3);
    }
    bool isConsideredSolidBlock(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x02562C9C)(this, arg1);
    }
    void updateSkyBrightness()
    {
        ((void(*)(Level*))0x02562CD8)(this);
    }
    void setSpawnSettings(bool arg1, bool arg2)
    {
        ((void(*)(Level*,bool,bool))0x02562D28)(this, arg1, arg2);
    }
    void tick()
    {
        ((void(*)(Level*))0x02562D34)(this);
    }
    void prepareWeather()
    {
        ((void(*)(Level*))0x02562DA8)(this);
    }
    void getGameRules()
    {
        ((void(*)(Level*))0x02562E30)(this);
    }
    void tickWeather(bool arg1)
    {
        ((void(*)(Level*,bool))0x02562E44)(this, arg1);
    }
    void buildAndPrepareChunksToPoll()
    {
        ((void(*)(Level*))0x02563468)(this);
    }
    void tickClientSideBlocks(int arg1, int arg2, LevelChunk *arg3)
    {
        ((void(*)(Level*,int,int,LevelChunk*))0x02563A78)(this, arg1, arg2, arg3);
    }
    void tickBlocks()
    {
        ((void(*)(Level*))0x02563A7C)(this);
    }
    void instaTick(BlockPos const &arg1, BlockState const *arg2, Random &arg3)
    {
        ((void(*)(Level*,BlockPos const&,BlockState const*,Random&))0x02563A8C)(this, arg1, arg2, arg3);
    }
    bool shouldFreeze(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x02563B34)(this, arg1);
    }
    void calcSnowBlockDepth(BlockPos const &arg1, int arg2)
    {
        ((void(*)(Level*,BlockPos const&,int))0x02563B48)(this, arg1, arg2);
    }
    bool canPlaceSnowLayer(BlockPos const &arg1, bool arg2, bool arg3, int *arg4)
    {
        return ((bool(*)(Level*,BlockPos const&,bool,bool,int*))0x02563F28)(this, arg1, arg2, arg3, arg4);
    }
    void tryToPlaceTopSnow(BlockPos const &arg1, bool arg2, bool arg3)
    {
        ((void(*)(Level*,BlockPos const&,bool,bool))0x025642C0)(this, arg1, arg2, arg3);
    }
    void tickPendingTicks(bool arg1)
    {
        ((void(*)(Level*,bool))0x02564888)(this, arg1);
    }
    void fetchTicksInChunk(LevelChunk *arg1, bool arg2)
    {
        ((void(*)(Level*,LevelChunk*,bool))0x02564890)(this, arg1, arg2);
    }
    void fetchTicksInArea(BoundingBox *arg1, bool arg2)
    {
        ((void(*)(Level*,BoundingBox*,bool))0x02564898)(this, arg1, arg2);
    }
    void getPlayers(unsigned long long arg1, Predicate<mc_boost::shared_ptr<Player>> const *arg2)
    {
        ((void(*)(Level*,unsigned long long,Predicate<mc_boost::shared_ptr<Player>> const*))0x025648A0)(this, arg1, arg2);
    }
    void getEntitiesOfClass(std::type_info const &arg1, AABB const *arg2, Predicate<mc_boost::shared_ptr<Entity>> const *arg3, bool arg4)
    {
        ((void(*)(Level*,std::type_info const&,AABB const*,Predicate<mc_boost::shared_ptr<Entity>> const*,bool))0x02564BA0)(this, arg1, arg2, arg3, arg4);
    }
    void getEntitiesOfClass(std::type_info const &arg1, AABB const *arg2)
    {
        ((void(*)(Level*,std::type_info const&,AABB const*))0x025650B0)(this, arg1, arg2);
    }
    bool hasEntitiesOfClass(std::type_info const &arg1, AABB const *arg2, Predicate<mc_boost::shared_ptr<Entity>> const *arg3, bool arg4)
    {
        return ((bool(*)(Level*,std::type_info const&,AABB const*,Predicate<mc_boost::shared_ptr<Entity>> const*,bool))0x025650CC)(this, arg1, arg2, arg3, arg4);
    }
    void getClosestEntityOfClass(std::type_info const &arg1, AABB const *arg2, mc_boost::shared_ptr<Entity> arg3)
    {
        ((void(*)(Level*,std::type_info const&,AABB const*,mc_boost::shared_ptr<Entity>))0x02565570)(this, arg1, arg2, arg3);
    }
    void getEntity(int arg1)
    {
        ((void(*)(Level*,int))0x02565C38)(this, arg1);
    }
    void getAllEntities()
    {
        ((void(*)(Level*))0x02565ED8)(this);
    }
    void blockEntityChanged(BlockPos const &arg1, mc_boost::shared_ptr<BlockEntity> arg2)
    {
        ((void(*)(Level*,BlockPos const&,mc_boost::shared_ptr<BlockEntity>))0x02565F78)(this, arg1, arg2);
    }
    void countInstanceOf(unsigned long long arg1, bool arg2, unsigned int *arg3, unsigned int *arg4)
    {
        ((void(*)(Level*,unsigned long long,bool,unsigned int*,unsigned int*))0x02565FEC)(this, arg1, arg2, arg3, arg4);
    }
    void countInstanceOfInRange(unsigned long long arg1, bool arg2, int arg3, int arg4, int arg5, int arg6)
    {
        ((void(*)(Level*,unsigned long long,bool,int,int,int,int))0x0256626C)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void addEntities(mstd::vector<mc_boost::shared_ptr<Entity>> *arg1)
    {
        ((void(*)(Level*,mstd::vector<mc_boost::shared_ptr<Entity>>*))0x02566D7C)(this, arg1);
    }
    void removeEntities(mstd::vector<mc_boost::shared_ptr<Entity>> *arg1)
    {
        ((void(*)(Level*,mstd::vector<mc_boost::shared_ptr<Entity>>*))0x0256704C)(this, arg1);
    }
    void mayPlace(Block *arg1, BlockPos const &arg2, bool arg3, Direction const *arg4, mc_boost::shared_ptr<Entity> arg5)
    {
        ((void(*)(Level*,Block*,BlockPos const&,bool,Direction const*,mc_boost::shared_ptr<Entity>))0x025670A8)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void setSeaLevel(int arg1)
    {
        ((void(*)(Level*,int))0x0256732C)(this, arg1);
    }
    void getDirectSignal(BlockPos const &arg1, Direction const *arg2)
    {
        ((void(*)(Level*,BlockPos const&,Direction const*))0x02567334)(this, arg1, arg2);
    }
    void getGeneratorType()
    {
        ((void(*)(Level*))0x025673A0)(this);
    }
    void getDirectSignalTo(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x025673B4)(this, arg1);
    }
    void getSignal(BlockPos const &arg1, Direction const *arg2)
    {
        ((void(*)(Level*,BlockPos const&,Direction const*))0x025675B0)(this, arg1, arg2);
    }
    bool hasSignal(BlockPos const &arg1, Direction const *arg2)
    {
        return ((bool(*)(Level*,BlockPos const&,Direction const*))0x0256767C)(this, arg1, arg2);
    }
    bool hasNeighborSignal(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x025676BC)(this, arg1);
    }
    void getBestNeighborSignal(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x025678A0)(this, arg1);
    }
    void getNearestPlayerPredicate(mc_boost::shared_ptr<Entity> arg1, double arg2, Predicate<mc_boost::shared_ptr<Entity>> const *arg3)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,double,Predicate<mc_boost::shared_ptr<Entity>> const*))0x02567960)(this, arg1, arg2, arg3);
    }
    void getNearestPlayer(mc_boost::shared_ptr<Entity> arg1, double arg2, bool arg3, double arg4)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,double,bool,double))0x02567F14)(this, arg1, arg2, arg3, arg4);
    }
    void getNearestPlayer(mc_boost::shared_ptr<Entity> arg1, double arg2, double arg3)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,double,double))0x02568020)(this, arg1, arg2, arg3);
    }
    void getNearestPlayerNotCreative(mc_boost::shared_ptr<Entity> arg1, double arg2, double arg3)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,double,double))0x0256810C)(this, arg1, arg2, arg3);
    }
    void getNearestPlayerPredicate(double arg1, double arg2, double arg3, double arg4, Predicate<mc_boost::shared_ptr<Entity>> const *arg5)
    {
        ((void(*)(Level*,double,double,double,double,Predicate<mc_boost::shared_ptr<Entity>> const*))0x025681F8)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void getNearestPlayer(double arg1, double arg2, double arg3, double arg4, bool arg5, double arg6)
    {
        ((void(*)(Level*,double,double,double,double,bool,double))0x025686E4)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void getNearbyPlayers(mc_boost::shared_ptr<Entity> arg1, double arg2)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,double))0x0256871C)(this, arg1, arg2);
    }
    bool hasNearPlayer(double arg1, double arg2, double arg3, double arg4)
    {
        return ((bool(*)(Level*,double,double,double,double))0x02568B14)(this, arg1, arg2, arg3, arg4);
    }
    void getNearestPlayer(double arg1, double arg2, double arg3)
    {
        ((void(*)(Level*,double,double,double))0x02568CD0)(this, arg1, arg2, arg3);
    }
    void getNearestAttackablePlayer(double arg1, double arg2, double arg3, double arg4, double arg5, Level::RangeModifier const *arg6, Predicate<mc_boost::shared_ptr<Entity>> const *arg7)
    {
        ((void(*)(Level*,double,double,double,double,double,Level::RangeModifier const*,Predicate<mc_boost::shared_ptr<Entity>> const*))0x025690E0)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void getNearestAttackablePlayer(BlockPos const &arg1, double arg2, double arg3)
    {
        ((void(*)(Level*,BlockPos const&,double,double))0x02569A5C)(this, arg1, arg2, arg3);
    }
    void getPlayerByName(const mstd::wstring &arg1)
    {
        ((void(*)(Level*,const mstd::wstring&))0x02569AE4)(this, arg1);
    }
    void getPlayerByUUID(const mstd::wstring &arg1)
    {
        ((void(*)(Level*,const mstd::wstring&))0x02569CB4)(this, arg1);
    }
    void getBlocksAndData(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, bool arg7)
    {
        ((void(*)(Level*,int,int,int,int,int,int,bool))0x02569E84)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void setBlocksAndData(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, arrayWithLength<unsigned char> arg7, bool arg8)
    {
        ((void(*)(Level*,int,int,int,int,int,int,arrayWithLength<unsigned char>,bool))0x0256A4DC)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void setFromRawData(int arg1, int arg2, arrayWithLength<unsigned char> arg3)
    {
        ((void(*)(Level*,int,int,arrayWithLength<unsigned char>))0x0256A950)(this, arg1, arg2, arg3);
    }
    void disconnect(bool arg1)
    {
        ((void(*)(Level*,bool))0x0256AA40)(this, arg1);
    }
    void checkSession()
    {
        ((void(*)(Level*))0x0256AA44)(this);
    }
    void setGameTime(long long arg1)
    {
        ((void(*)(Level*,long long))0x0256AAB8)(this, arg1);
    }
    long getGameTime()
    {
        return ((long(*)(Level*))0x0256AACC)(this);
    }
    long long getDayTime()
    {
        return ((long long(*)(Level*))0x0256AAE0)(this);
    }
    void setDayTime(long long arg1)
    {
        ((void(*)(Level*,long long))0x0256AAF4)(this, arg1);
    }
    void forceDayTime(long long arg1)
    {
        ((void(*)(Level*,long long))0x0256AC48)(this, arg1);
    }
    bool ShouldForceTimeUpdate()
    {
        return ((bool(*)(Level*))0x0256AC8C)(this);
    }
    WorldBorder *getWorldBorder()
    {
        return ((WorldBorder*(*)(Level*))0x0256ACA0)(this);
    }
    void getSharedSpawnPos()
    {
        ((void(*)(Level*))0x0256ACA8)(this);
    }
    void ensureAdded(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>))0x0256AE24)(this, arg1);
    }
    void mayInteract(mc_boost::shared_ptr<Player> arg1, BlockPos const &arg2, Block *arg3)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Player>,BlockPos const&,Block*))0x0256B298)(this, arg1, arg2, arg3);
    }
    void broadcastEntityEvent(mc_boost::shared_ptr<Entity> arg1, unsigned char arg2, int arg3)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,unsigned char,int))0x0256B2A0)(this, arg1, arg2, arg3);
    }
    void getChunkSource()
    {
        ((void(*)(Level*))0x0256B2A4)(this);
    }
    void blockEvent(BlockPos const &arg1, Block *arg2, int arg3, int arg4)
    {
        ((void(*)(Level*,BlockPos const&,Block*,int,int))0x0256B2AC)(this, arg1, arg2, arg3, arg4);
    }
    void getLevelStorage()
    {
        ((void(*)(Level*))0x0256B330)(this);
    }
    void updateSleepingPlayerList()
    {
        ((void(*)(Level*))0x0256B338)(this);
    }
    void getCloudHeight()
    {
        ((void(*)(Level*))0x0256B33C)(this);
    }
    void getFogDistance()
    {
        ((void(*)(Level*))0x0256B350)(this);
    }
    void setFogDistance(int arg1)
    {
        ((void(*)(Level*,int))0x0256B358)(this, arg1);
    }
    void useNewSeaLevel()
    {
        ((void(*)(Level*))0x0256B360)(this);
    }
    void getHasBeenInCreative()
    {
        ((void(*)(Level*))0x0256B374)(this);
    }
    bool isGenerateMapFeatures()
    {
        return ((bool(*)(Level*))0x0256B388)(this);
    }
    void getSaveVersion()
    {
        ((void(*)(Level*))0x0256B39C)(this);
    }
    void getOriginalSaveVersion()
    {
        ((void(*)(Level*))0x0256B3E8)(this);
    }
    void setThunderLevel(float arg1)
    {
        ((void(*)(Level*,float))0x0256B434)(this, arg1);
    }
    void setRainLevel(float arg1)
    {
        ((void(*)(Level*,float))0x0256B440)(this, arg1);
    }
    bool isThundering()
    {
        return ((bool(*)(Level*))0x0256B44C)(this);
    }
    bool isRaining()
    {
        return ((bool(*)(Level*))0x0256B494)(this);
    }
    void getWeatherState()
    {
        ((void(*)(Level*))0x0256B4DC)(this);
    }
    bool isSnowTemperature(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x0256B554)(this, arg1);
    }
    bool isRainingAt(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x0256B5B4)(this, arg1);
    }
    bool isSnowingAt(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x0256B6C0)(this, arg1);
    }
    bool isHumidAt(BlockPos const &arg1)
    {
        return ((bool(*)(Level*,BlockPos const&))0x0256B78C)(this, arg1);
    }
    void setSavedDataStorage(SavedDataStorage *arg1)
    {
        ((void(*)(Level*,SavedDataStorage*))0x0256B7C8)(this, arg1);
    }
    void getSavedDataStorage()
    {
        ((void(*)(Level*))0x0256B7D0)(this);
    }
    void setSavedData(const mstd::wstring &arg1, mc_boost::shared_ptr<SavedData> arg2)
    {
        ((void(*)(Level*,const mstd::wstring&,mc_boost::shared_ptr<SavedData>))0x0256B7D8)(this, arg1, arg2);
    }
    void getSavedData(std::type_info const &arg1, const mstd::wstring &arg2)
    {
        ((void(*)(Level*,std::type_info const&,const mstd::wstring&))0x0256B8D0)(this, arg1, arg2);
    }
    void getFreeAuxValueFor(const mstd::wstring &arg1)
    {
        ((void(*)(Level*,const mstd::wstring&))0x0256B8E4)(this, arg1);
    }
    void globalLevelEvent(int arg1, BlockPos const &arg2, int arg3)
    {
        ((void(*)(Level*,int,BlockPos const&,int))0x0256B8F8)(this, arg1, arg2, arg3);
    }
    int getMaxBuildHeight()
    {
        return ((int(*)(Level*))0x0256B964)(this);
    }
    int getHeight()
    {
        return ((int(*)(Level*))0x0256B96C)(this);
    }
    void getRandomFor(int arg1, int arg2, int arg3)
    {
        ((void(*)(Level*,int,int,int))0x0256B9B8)(this, arg1, arg2, arg3);
    }
    static void fjGetRandomFor(long long arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(long long,int,int,int))0x0256BAA0)(arg1, arg2, arg3, arg4);
    }
    bool isAllEmpty()
    {
        return ((bool(*)(Level*))0x0256BB08)(this);
    }
    void getHorizonHeight()
    {
        ((void(*)(Level*))0x0256BB10)(this);
    }
    void destroyBlockProgress(int arg1, BlockPos const &arg2, int arg3)
    {
        ((void(*)(Level*,int,BlockPos const&,int))0x0256BB70)(this, arg1, arg2, arg3);
    }
    void createFireworks(double arg1, double arg2, double arg3, double arg4, double arg5, double arg6, CompoundTag *arg7)
    {
        ((void(*)(Level*,double,double,double,double,double,double,CompoundTag*))0x0256BBDC)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void updateNeighbourForOutputSignal(BlockPos const &arg1, Block *arg2)
    {
        ((void(*)(Level*,BlockPos const&,Block*))0x0256BBE0)(this, arg1, arg2);
    }
    const Difficulty *getDifficulty()
    {
        return ((const Difficulty*(*)(Level*))0x0256C090)(this);
    }
    void getCurrentDifficultyAt(BlockPos const &arg1)
    {
        ((void(*)(Level*,BlockPos const&))0x0256C0CC)(this, arg1);
    }
    void getSkyDarken()
    {
        ((void(*)(Level*))0x0256C234)(this);
    }
    void setSkyDarken(int arg1)
    {
        ((void(*)(Level*,int))0x0256C23C)(this, arg1);
    }
    void getSkyFlashTime()
    {
        ((void(*)(Level*))0x0256C244)(this);
    }
    void setSkyFlashTime(int arg1)
    {
        ((void(*)(Level*,int))0x0256C24C)(this, arg1);
    }
    bool isFindingSpawn()
    {
        return ((bool(*)(Level*))0x0256C254)(this);
    }
    void setFindingSpawn(bool arg1)
    {
        ((void(*)(Level*,bool))0x0256C25C)(this, arg1);
    }
    void getVillages()
    {
        ((void(*)(Level*))0x0256C264)(this);
    }
    void getSpecialMultiplier(int arg1)
    {
        ((void(*)(Level*,int))0x0256C300)(this, arg1);
    }
    bool isSpawnChunk(int arg1, int arg2)
    {
        return ((bool(*)(Level*,int,int))0x0256C634)(this, arg1, arg2);
    }
    void sendPacketToServer(mc_boost::shared_ptr<Packet> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Packet>))0x0256C6C4)(this, arg1);
    }
    void getLootTables()
    {
        ((void(*)(Level*))0x0256C6C8)(this);
    }
    void findNearestMapFeature(const mstd::wstring &arg1, BlockPos const &arg2, bool arg3)
    {
        ((void(*)(Level*,const mstd::wstring&,BlockPos const&,bool))0x0256C6D0)(this, arg1, arg2, arg3);
    }
    void getAuxValueForMap(PlayerUID arg1, int arg2, int arg3, int arg4, int arg5)
    {
        ((void(*)(Level*,PlayerUID,int,int,int,int))0x0256C6D8)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void getAuxValueForMap(PlayerUID arg1, int arg2, BlockPos const &arg3, int arg4)
    {
        ((void(*)(Level*,PlayerUID,int,BlockPos const&,int))0x0256C738)(this, arg1, arg2, arg3, arg4);
    }
    void getCacheChunkDirect(int arg1, int arg2)
    {
        ((void(*)(Level*,int,int))0x0256C7A0)(this, arg1, arg2);
    }
    bool isChunkPostPostProcessed(int arg1, int arg2)
    {
        return ((bool(*)(Level*,int,int))0x0256C7CC)(this, arg1, arg2);
    }
    bool isChunkFinalised(int arg1, int arg2)
    {
        return ((bool(*)(Level*,int,int))0x0256C884)(this, arg1, arg2);
    }
    void refreshLevelInfoFromLevelGen()
    {
        ((void(*)(Level*))0x0256CA28)(this);
    }
    void refreshFromLevelGen()
    {
        ((void(*)(Level*))0x0256CB28)(this);
    }
    bool canCreateMore(unsigned long long arg1, Level::ESPAWN_TYPE arg2)
    {
        return ((bool(*)(Level*,unsigned long long,Level::ESPAWN_TYPE))0x0256CB94)(this, arg1, arg2);
    }
    bool isFlatLand()
    {
        return ((bool(*)(Level*))0x0256CE14)(this);
    }
    bool AllPlayersAreSleeping()
    {
        return ((bool(*)(Level*))0x0256CE64)(this);
    }
    void removeAllEntities(bool arg1, bool arg2, bool arg3, bool arg4, int arg5, int arg6, int arg7, int arg8)
    {
        ((void(*)(Level*,bool,bool,bool,bool,int,int,int,int))0x0256CE6C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void blockEntityAddedExtra(mc_boost::shared_ptr<BlockEntity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<BlockEntity>))0x02602738)(this, arg1);
    }
    void blockEntityRemovedExtra(mc_boost::shared_ptr<BlockEntity> arg1)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<BlockEntity>))0x0260273C)(this, arg1);
    }
    bool newPrimedTntAllowed()
    {
        return ((bool(*)(Level*))0x02602740)(this);
    }
    bool newFallingBlockAllowed()
    {
        return ((bool(*)(Level*))0x02602748)(this);
    }
    void explodeNextEnderCrystal()
    {
        ((void(*)(Level*))0x02602750)(this);
    }

    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    BlockEntity *invoke_getBlockEntity(mc_boost::shared_ptr<BlockEntity> &result, BlockPos const &blockPos) { return getVTable()->getBlockEntity__FRC8BlockPos(this, result, blockPos); }
    mc_boost::shared_ptr<BlockEntity> invoke_getBlockEntity(const BlockPos &blockPos);
    void invoke_getLightColor() { getVTable()->getLightColor__FRC8BlockPosiT2(this); }
    // void invoke_getBrightness() { getVTable()->getBrightness__FQ2_10LightLayer7varietyRC8BlockPos(this); }
    // void invoke_getBrightness() { getVTable()->getBrightness__FRC8BlockPosi(this); }
    void invoke_getBrightness(BlockPos const &arg1) { getVTable()->getBrightness__FRC8BlockPos(this, arg1); }
    void invoke_getBlockState(BlockPos const &arg1) { getVTable()->getBlockState__FRC8BlockPos(this, arg1); }
    void invoke_getBlockState(EntityTickCache &arg1, BlockPos const &arg2) { getVTable()->getBlockState__FR15EntityTickCacheRC8BlockPos(this, arg1, arg2); }
    void invoke_getBlockState(LevelChunk *arg1, EntityTickCache &arg2, BlockPos const &arg3) { getVTable()->getBlockState__FP10LevelChunkR15EntityTickCacheRC8BlockPos(this, arg1, arg2, arg3); }
    int invoke_getBlockId(int arg1, int arg2, int arg3) { return getVTable()->getBlockId__FiN21(this, arg1, arg2, arg3); }
    int invoke_getBlockId(BlockPos const &pos);
    void invoke_getBlockId(EntityTickCache &arg1, int arg2, int arg3, int arg4) { getVTable()->getBlockId__FR15EntityTickCacheiN22(this, arg1, arg2, arg3, arg4); }
    void invoke_getBlockAndExtraBlockId(int arg1, int arg2, int arg3, int *arg4, int *arg5) { getVTable()->getBlockAndExtraBlockId__FiN21PiT4(this, arg1, arg2, arg3, arg4, arg5); }
    void invoke_getElement(EntityTickCache &arg1, int arg2, int arg3, int arg4) { getVTable()->getElement__FR15EntityTickCacheiN22(this, arg1, arg2, arg3, arg4); }
    void invoke_getElement(int arg1, int arg2, int arg3) { getVTable()->getElement__FiN21(this, arg1, arg2, arg3); }
    int invoke_getBlockData(int arg1, int arg2, int arg3) { return getVTable()->getBlockData__FiN21(this, arg1, arg2, arg3); }
    int invoke_getBlockData(BlockPos const &pos);
    void invoke_getExtraElement(int arg1, int arg2, int arg3) { getVTable()->getExtraElement__FiN21(this, arg1, arg2, arg3); }
    void invoke_getElementAndExtraElement() { getVTable()->getElementAndExtraElement__FiN21PUsT4(this); }
    Block *invoke_getBlock(BlockPos const &arg1) { return getVTable()->getBlock__FRC8BlockPos(this, arg1); }
    void invoke_getBlockAndExtraBlock(BlockPos const &arg1, Block * *arg2, Block * *arg3) { getVTable()->getBlockAndExtraBlock__FRC8BlockPosPP5BlockT2(this, arg1, arg2, arg3); }
    bool invoke_isSolidRender(BlockPos const &arg1) { return getVTable()->isSolidRender__FRC8BlockPos(this, arg1); }
    bool invoke_isEmptyBlock(BlockPos const &arg1) { return getVTable()->isEmptyBlock__FRC8BlockPos(this, arg1); }
    bool invoke_isEmptyWaterBlock(BlockPos const &arg1) { return getVTable()->isEmptyWaterBlock__FRC8BlockPos(this, arg1); }
    void invoke_getBiome(BlockPos const &arg1) { getVTable()->getBiome__FRC8BlockPos(this, arg1); }
    void invoke_getBiomeSource() { getVTable()->getBiomeSource__Fv(this); }
    int invoke_getMaxBuildHeight() { return getVTable()->getMaxBuildHeight__Fv(this); }
    bool invoke_isAllEmpty() { return getVTable()->isAllEmpty__Fv(this); }
    void invoke_getDirectSignal() { getVTable()->getDirectSignal__FRC8BlockPosPC9Direction(this); }
    void invoke_getGeneratorType() { getVTable()->getGeneratorType__Fv(this); }
    void invoke_getExtraBlockId(int arg1, int arg2, int arg3) { getVTable()->getExtraBlockId__FiN21(this, arg1, arg2, arg3); }
    void invoke_getExtraBlockData(int arg1, int arg2, int arg3) { getVTable()->getExtraBlockData__FiN21(this, arg1, arg2, arg3); }
    void invoke_getExtraBlock(BlockPos const &arg1) { getVTable()->getExtraBlock__FRC8BlockPos(this, arg1); }
    void invoke_getLiquidBlock(BlockPos const &arg1) { getVTable()->getLiquidBlock__FRC8BlockPos(this, arg1); }
    void invoke_getLiquidBlockState(BlockPos const &arg1) { getVTable()->getLiquidBlockState__FRC8BlockPos(this, arg1); }
    void invoke_getExtraBlockState(BlockPos const &arg1) { getVTable()->getExtraBlockState__FRC8BlockPos(this, arg1); }
    void invoke_postConstruct() { getVTable()->postConstruct__Fv(this); }
    void invoke_createChunkSource() { getVTable()->createChunkSource__Fv(this); }
    void invoke_initializeLevel() { getVTable()->initializeLevel__FP13LevelSettings(this); }
    void invoke_getServer() { getVTable()->getServer__Fv(this); }
    void invoke_validateSpawn() { getVTable()->validateSpawn__Fv(this); }
    bool invoke_hasChunksAt() { return getVTable()->hasChunksAt__FiN51b(this); }
    void invoke_hasChunk() { getVTable()->hasChunk__FiT1b(this); }
    void invoke_getChunkIfHasChunk() { getVTable()->getChunkIfHasChunk__FiT1b(this); }
    bool invoke_isChunkGeneratedAt() { return getVTable()->isChunkGeneratedAt__FiT1(this); }
    void invoke_setBlock() { getVTable()->setBlock__FRC8BlockPosPC10BlockStateib(this); }
    void invoke_setExtraBlock() { getVTable()->setExtraBlock__FRC8BlockPosPC10BlockStateib(this); }
    void invoke_internalSetBlock() { getVTable()->internalSetBlock__FbRC8BlockPosPC10BlockStateiT1(this); }
    // void invoke_setData() { getVTable()->setData__FRC8BlockPosiT2b(this); }
    // void invoke_setData() { getVTable()->setData__FiN41b(this); }
    void invoke_removeBlock(BlockPos const &arg1) { getVTable()->removeBlock__FRC8BlockPos(this, arg1); }
    void invoke_destroyBlock(BlockPos const &arg1, bool arg2) { getVTable()->destroyBlock__FRC8BlockPosb(this, arg1, arg2); }
    void invoke_setBlockAndUpdate() { getVTable()->setBlockAndUpdate__FRC8BlockPosPC10BlockState(this); }
    void invoke_sendBlockUpdated() { getVTable()->sendBlockUpdated__FRC8BlockPosPC10BlockStateT2ib(this); }
    bool invoke_isBlockToBeTickedAt() { return getVTable()->isBlockToBeTickedAt__FRC8BlockPosP5Block(this); }
    void invoke_getNeighbourBrightnesses() { getVTable()->getNeighbourBrightnesses__FPiQ2_10LightLayer7varietyiN23(this); }
    // void invoke_playSound() { getVTable()->playSound__FQ2_5boost25shared_ptr__tm__8_6PlayerRC8BlockPosPC10SoundEventQ2_11SoundSource12ESoundSourcefN25(this); }
    // void invoke_playSound() { getVTable()->playSound__FQ2_5boost25shared_ptr__tm__8_6PlayerdN22PC10SoundEventQ2_11SoundSource12ESoundSourcefN27(this); }
    void invoke_playLocalSound() { getVTable()->playLocalSound__FdN21PC10SoundEventQ2_11SoundSource12ESoundSourcefT6bT6(this); }
    void invoke_addGlobalEntity() { getVTable()->addGlobalEntity__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_addEntity() { getVTable()->addEntity__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_entityAdded() { getVTable()->entityAdded__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_entityRemoved() { getVTable()->entityRemoved__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_playerRemoved() { getVTable()->playerRemoved__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_removeEntity() { getVTable()->removeEntity__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    bool invoke_hasTickNextTick() { return getVTable()->hasTickNextTick__FRC8BlockPosP5Block(this); }
    // void invoke_addToTickNextTick() { getVTable()->addToTickNextTick__FRC8BlockPosP5Blocki(this); }
    // void invoke_addToTickNextTick() { getVTable()->addToTickNextTick__FRC8BlockPosP5BlockiT3(this); }
    void invoke_forceAddBlockTick() { getVTable()->forceAddBlockTick__FRC8BlockPosP5BlockiT3(this); }
    void invoke_tickEntities() { getVTable()->tickEntities__Fv(this); }
    void invoke_tickServerPlayers() { getVTable()->tickServerPlayers__Fv(this); }
    // void invoke_tick() { getVTable()->tick__FQ2_5boost25shared_ptr__tm__8_6Entityb(this); }
    // void invoke_tick() { getVTable()->tick__Fv(this); }
    void invoke_explode() { getVTable()->explode__FQ2_5boost25shared_ptr__tm__8_6EntitydN22fbN46T5(this); }
    void invoke_blockEntityAddedExtra() { getVTable()->blockEntityAddedExtra__FQ2_5boost32shared_ptr__tm__14_11BlockEntity(this); }
    void invoke_blockEntityRemovedExtra() { getVTable()->blockEntityRemovedExtra__FQ2_5boost32shared_ptr__tm__14_11BlockEntity(this); }
    void invoke_tickWeather(bool arg1) { getVTable()->tickWeather__Fb(this, arg1); }
    void invoke_buildAndPrepareChunksToPoll() { getVTable()->buildAndPrepareChunksToPoll__Fv(this); }
    void invoke_getChunkPollRange() { getVTable()->getChunkPollRange__Fv(this); }
    void invoke_tickClientSideBlocks() { getVTable()->tickClientSideBlocks__FiT1P10LevelChunk(this); }
    void invoke_tickBlocks() { getVTable()->tickBlocks__Fv(this); }
    void invoke_tickPendingTicks(bool arg1) { getVTable()->tickPendingTicks__Fb(this, arg1); }
    void invoke_fetchTicksInChunk() { getVTable()->fetchTicksInChunk__FP10LevelChunkb(this); }
    void invoke_fetchTicksInArea() { getVTable()->fetchTicksInArea__FP11BoundingBoxb(this); }
    void invoke_getEntity(int arg1) { getVTable()->getEntity__Fi(this, arg1); }
    void invoke_addEntities() { getVTable()->__CPR146__addEntities__FPQ2_3std115vector__tm__100_Q2_5boost25shared_ptr__tm__8_6EntityQ2_3std54allocator__tm__37_Q2_J50JJ56J(this); }
    void invoke_removeEntities() { getVTable()->__CPR149__removeEntities__FPQ2_3std115vector__tm__100_Q2_5boost25shared_ptr__tm__8_6EntityQ2_3std54allocator__tm__37_Q2_J53JJ59J(this); }
    void invoke_disconnect(bool arg1) { getVTable()->disconnect__Fb(this, arg1); }
    bool invoke_mayInteract() { return getVTable()->mayInteract__FQ2_5boost25shared_ptr__tm__8_6PlayerRC8BlockPosP5Block(this); }
    void invoke_broadcastEntityEvent() { getVTable()->broadcastEntityEvent__FQ2_5boost25shared_ptr__tm__8_6EntityUci(this); }
    void invoke_blockEvent() { getVTable()->blockEvent__FRC8BlockPosP5BlockiT3(this); }
    void invoke_updateSleepingPlayerList() { getVTable()->updateSleepingPlayerList__Fv(this); }
    void invoke_createFireworks() { getVTable()->createFireworks__FdN51P11CompoundTag(this); }
    void invoke_GetScoreboard() { getVTable()->GetScoreboard__Fv(this); }
    void invoke_updateNeighbourForOutputSignal() { getVTable()->updateNeighbourForOutputSignal__FRC8BlockPosP5Block(this); }
    void invoke_sendPacketToServer() { getVTable()->sendPacketToServer__FQ2_5boost25shared_ptr__tm__8_6Packet(this); }
    void invoke_findNearestMapFeature() { getVTable()->findNearestMapFeature__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wRC8BlockPosb(this); }
    bool invoke_newPrimedTntAllowed() { return getVTable()->newPrimedTntAllowed__Fv(this); }
    bool invoke_newFallingBlockAllowed() { return getVTable()->newFallingBlockAllowed__Fv(this); }
    bool invoke_explodeNextEnderCrystal() { return getVTable()->explodeNextEnderCrystal__Fv(this); }
    bool invoke_AllPlayersAreSleeping() { return getVTable()->AllPlayersAreSleeping__Fv(this); }


    //     mcTable.new_usertype<Level>
    //     (
    //         "Level",
    //         "getBlockId", &Level::getBlockId,
    //         "getBlockData", &Level::getBlockData,
    //         "getEntity", [](Level *this__, int index) -> Entity* { if(index > int(this__->entities.size()) - 1) return nullptr; else return this__->entities[index].get(); },
    //         "getPlayers", [](Level *this__, int index) -> Player* { if(index > int(this__->players.size()) - 1) return nullptr; else return this__->players[index].get(); }
    //     );

};
MC_CHECK_SIZE(Level, 0x204);

} // namespace mc
