#pragma once

#include <libs/mc/util/ArrayWithLength.hpp>
#include <libs/mc/entity/player/ServerPlayer.hpp>
#include "Level.hpp"

namespace mstd { template <typename T> class vector; }

namespace mc
{

class BlockEventData;
class ClientboundLevelParticlesPacket;
class MinecraftServer;
class MobCategory;
class ParticleType;
class ProgressListener;
class ServerLevel;

} // namespace mc

namespace mc_vtbl
{

struct VTable_ServerLevel_Functions : VTable_Level_Functions
{
    MC_VFUNC(void, mc::ServerLevel, setInitialSpawn__FP13LevelSettings, mc::LevelSettings*);
    MC_VFUNC(void, mc::ServerLevel, saveLevelData__Fv);
};

struct VTable_ServerLevel : public mc_ghs::VTable, public VTable_ServerLevel_Functions
{
};
    
} // namespace mc_vtbl

namespace mc
{

class ServerLevel : public Level
{
public:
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
    unsigned int field_0x300;
    unsigned int field_0x304;
    unsigned int field_0x308;
    unsigned int field_0x30C;
    unsigned int field_0x310;
    unsigned int field_0x314;
    unsigned int field_0x318;
    unsigned int field_0x31C;
    unsigned int field_0x320;
    unsigned int field_0x324;
    unsigned int field_0x328;
    unsigned int field_0x32C;
    unsigned int field_0x330;
    unsigned int field_0x334;
    unsigned int field_0x338;
    unsigned int field_0x33C;
    unsigned int field_0x340;
    unsigned int field_0x344;
    unsigned int field_0x348;
    unsigned int field_0x34C;
    unsigned int field_0x350;
    unsigned int field_0x354;
    unsigned int field_0x358;
    unsigned int field_0x35C;
    unsigned int field_0x360;
    unsigned int field_0x364;
    unsigned int field_0x368;
    unsigned int field_0x36C;
    unsigned int field_0x370;
    unsigned int field_0x374;
    unsigned int field_0x378;
    unsigned int field_0x37C;
    unsigned int field_0x380;
    unsigned int field_0x384;
    unsigned int field_0x388;
    unsigned int field_0x38C;
    unsigned int field_0x390;
    unsigned int field_0x394;
    unsigned int field_0x398;
    unsigned int field_0x39C;
    unsigned int field_0x3A0;
    unsigned int field_0x3A4;
    unsigned int field_0x3A8;
    unsigned int field_0x3AC;
    unsigned int field_0x3B0;
    unsigned int field_0x3B4;
    unsigned int field_0x3B8;

    mc_vtbl::VTable_ServerLevel *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_ServerLevel*>(vtable);
    }

    void AllPlayersAreSleeping()
    {
        ((void(*)(ServerLevel*))0x030DC898)(this);
    }
    void getTracker()
    {
        ((void(*)(ServerLevel*))0x0327557C)(this);
    }
    void getChunkSource()
    {
        ((void(*)(ServerLevel*))0x03276304)(this);
    }
    void getBlockEntitiesInRegion(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
    {
        ((void(*)(ServerLevel*,int,int,int,int,int,int))0x0327A568)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void getChunkMap()
    {
        ((void(*)(ServerLevel*))0x032875B4)(this);
    }
    void getDimensionSpecificSpawn()
    {
        ((void(*)(ServerLevel*))0x032A0EA8)(this);
    }
    void getPortalForcer()
    {
        ((void(*)(ServerLevel*))0x032A0EBC)(this);
    }
    static void runUpdate(void *arg1)
    {
        ((void(*)(void*))0x032A9638)(arg1);
    }
    static void staticCtor()
    {
        ((void(*)())0x032A9FA8)();
    }
    void createChunkSource()
    {
        ((void(*)(ServerLevel*))0x032AAB40)(this);
    }
    static ServerLevel *__ct(ServerLevel *ptr, MinecraftServer *arg2, mc_boost::shared_ptr<LevelStorage> arg3, LevelData *arg4, int arg5)
    {
        return ((ServerLevel*(*)(ServerLevel*,MinecraftServer*,mc_boost::shared_ptr<LevelStorage>,LevelData*,int))0x032AAC64)(ptr, arg2, arg3, arg4, arg5);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ServerLevel*,bool))0x032ACBB4)(this, disposing);
    }
    void postConstruct()
    {
        ((void(*)(ServerLevel*))0x032ADC80)(this);
    }
    bool allPlayersAreSleeping()
    {
        return ((bool(*)(ServerLevel*))0x032AE4F0)(this);
    }
    void stopWeather()
    {
        ((void(*)(ServerLevel*))0x032AE608)(this);
    }
    void awakenAllPlayers()
    {
        ((void(*)(ServerLevel*))0x032AE690)(this);
    }
    void save(bool arg1, ProgressListener *arg2, bool arg3)
    {
        ((void(*)(ServerLevel*,bool,ProgressListener*,bool))0x032AE7CC)(this, arg1, arg2, arg3);
    }
    void doBlockEvent(BlockEventData *arg1)
    {
        ((void(*)(ServerLevel*,BlockEventData*))0x032AE960)(this, arg1);
    }
    void runBlockEvents()
    {
        ((void(*)(ServerLevel*))0x032AEA88)(this);
    }
    void runQueuedSendBlockUpdates()
    {
        ((void(*)(ServerLevel*))0x032AF150)(this);
    }
    void tick()
    {
        ((void(*)(ServerLevel*))0x032AF20C)(this);
    }
    void getRandomMobSpawnAt(MobCategory *arg1, BlockPos const &arg2)
    {
        ((void(*)(ServerLevel*,MobCategory*,BlockPos const&))0x032AFA78)(this, arg1, arg2);
    }
    bool canMobSpawnAt(MobCategory *arg1, MC_UNDEFINED_TYPE(Biome::MobSpawnerData) *arg2, BlockPos const &arg3)
    {
        return ((bool(*)(ServerLevel*,MobCategory*,MC_UNDEFINED_TYPE(Biome::MobSpawnerData)*,BlockPos const&))0x032AFB38)(this, arg1, arg2, arg3);
    }
    void updateSleepingPlayerList()
    {
        ((void(*)(ServerLevel*))0x032AFC10)(this);
    }
    void validateSpawn()
    {
        ((void(*)(ServerLevel*))0x032AFD88)(this);
    }
    bool hasChunk(int arg1, int arg2, bool arg3)
    {
        return ((bool(*)(ServerLevel*,int,int,bool))0x032AFF90)(this, arg1, arg2, arg3);
    }
    void getChunkIfHasChunk(int arg1, int arg2, bool arg3)
    {
        ((void(*)(ServerLevel*,int,int,bool))0x032AFFEC)(this, arg1, arg2, arg3);
    }
    void findLightingTargetAround(BlockPos const &arg1)
    {
        ((void(*)(ServerLevel*,BlockPos const&))0x032B0048)(this, arg1);
    }
    void tickBlocks()
    {
        ((void(*)(ServerLevel*))0x032B0380)(this);
    }
    bool isBlockToBeTickedAt(BlockPos const &arg1, Block *arg2)
    {
        return ((bool(*)(ServerLevel*,BlockPos const&,Block*))0x032B1BF0)(this, arg1, arg2);
    }
    bool hasTickNextTick(BlockPos const &arg1, Block *arg2)
    {
        return ((bool(*)(ServerLevel*,BlockPos const&,Block*))0x032B1DBC)(this, arg1, arg2);
    }
    void addToTickNextTick(BlockPos const &arg1, Block *arg2, int arg3)
    {
        ((void(*)(ServerLevel*,BlockPos const&,Block*,int))0x032B1E18)(this, arg1, arg2, arg3);
    }
    void addToTickNextTick(BlockPos const &arg1, Block *arg2, int arg3, int arg4)
    {
        ((void(*)(ServerLevel*,BlockPos const&,Block*,int,int))0x032B2E58)(this, arg1, arg2, arg3, arg4);
    }
    void forceAddBlockTick(BlockPos const &arg1, Block *arg2, int arg3, int arg4)
    {
        ((void(*)(ServerLevel*,BlockPos const&,Block*,int,int))0x032B3150)(this, arg1, arg2, arg3, arg4);
    }
    void resetEmptyTime()
    {
        ((void(*)(ServerLevel*))0x032B32B0)(this);
    }
    void tickEntities()
    {
        ((void(*)(ServerLevel*))0x032B32BC)(this);
    }
    void tickServerPlayers()
    {
        ((void(*)(ServerLevel*))0x032B3354)(this);
    }
    void tickPendingTicks(bool arg1)
    {
        ((void(*)(ServerLevel*,bool))0x032B487C)(this, arg1);
    }
    void fetchTicksInChunk(LevelChunk *arg1, bool arg2)
    {
        ((void(*)(ServerLevel*,LevelChunk*,bool))0x032B5060)(this, arg1, arg2);
    }
    void fetchTicksInArea(BoundingBox *arg1, bool arg2)
    {
        ((void(*)(ServerLevel*,BoundingBox*,bool))0x032B5234)(this, arg1, arg2);
    }
    bool isAnimalsAllowed()
    {
        return ((bool(*)(ServerLevel*))0x032B560C)(this);
    }
    bool isNpcsAllowed()
    {
        return ((bool(*)(ServerLevel*))0x032B5620)(this);
    }
    void tick(mc_boost::shared_ptr<Entity> arg1, bool arg2)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Entity>,bool))0x032B5634)(this, arg1, arg2);
    }
    void forceTick(mc_boost::shared_ptr<Entity> arg1, bool arg2)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Entity>,bool))0x032B59D0)(this, arg1, arg2);
    }
    void mayInteract(mc_boost::shared_ptr<Player> arg1, BlockPos const &arg2, Block *arg3)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Player>,BlockPos const&,Block*))0x032B5AB8)(this, arg1, arg2, arg3);
    }
    void initializeLevel(LevelSettings *arg1)
    {
        ((void(*)(ServerLevel*,LevelSettings*))0x032B5C70)(this, arg1);
    }
    void setupDebugLevel()
    {
        ((void(*)(ServerLevel*))0x032B5D08)(this);
    }
    void generateBonusItemsNearSpawn()
    {
        ((void(*)(ServerLevel*))0x032B6178)(this);
    }
    void setInitialSpawn(LevelSettings *arg1)
    {
        ((void(*)(ServerLevel*,LevelSettings*))0x032B673C)(this, arg1);
    }
    void Suspend()
    {
        ((void(*)(ServerLevel*))0x032B6ABC)(this);
    }
    void saveToDisc(ProgressListener *arg1, bool arg2)
    {
        ((void(*)(ServerLevel*,ProgressListener*,bool))0x032B6B2C)(this, arg1, arg2);
    }
    void removeDuplicateAndPendingEntity(mc_boost::shared_ptr<Entity> const &arg1)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Entity> const&))0x032B6FFC)(this, arg1);
    }
    void addEntities(mstd::vector<mc_boost::shared_ptr<Entity>> *arg1)
    {
        ((void(*)(ServerLevel*,mstd::vector<mc_boost::shared_ptr<Entity>>*))0x032B7598)(this, arg1);
    }
    void saveLevelData()
    {
        ((void(*)(ServerLevel*))0x032B7860)(this);
    }
    void entityAddedExtra(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Entity>))0x032B8720)(this, arg1);
    }
    void entityAdded(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Entity>))0x032B8DA8)(this, arg1);
    }
    void entityRemovedExtra(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Entity>))0x032B9918)(this, arg1);
    }
    void entityRemoved(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Entity>))0x032B9FB4)(this, arg1);
    }
    void getEntity(int arg1)
    {
        ((void(*)(ServerLevel*,int))0x032BA33C)(this, arg1);
    }
    void addGlobalEntity(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Entity>))0x032BA450)(this, arg1);
    }
    void broadcastEntityEvent(mc_boost::shared_ptr<Entity> arg1, unsigned char arg2, int arg3)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Entity>,unsigned char,int))0x032BAB40)(this, arg1, arg2, arg3);
    }
    void explode(mc_boost::shared_ptr<Entity> arg1, double arg2, double arg3, double arg4, float arg5, bool arg6, bool arg7, bool arg8, bool arg9, bool arg10, float arg11)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Entity>,double,double,double,float,bool,bool,bool,bool,bool,float))0x032BB2AC)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11);
    }
    void blockEvent(BlockPos const &arg1, Block *arg2, int arg3, int arg4)
    {
        ((void(*)(ServerLevel*,BlockPos const&,Block*,int,int))0x032BC99C)(this, arg1, arg2, arg3, arg4);
    }
    void closeLevelStorage()
    {
        ((void(*)(ServerLevel*))0x032BCA58)(this);
    }
    void tickWeather(bool arg1)
    {
        ((void(*)(ServerLevel*,bool))0x032BCACC)(this, arg1);
    }
    void getChunkPollRange()
    {
        ((void(*)(ServerLevel*))0x032BE49C)(this);
    }
    void getServer()
    {
        ((void(*)(ServerLevel*))0x032BE4C0)(this);
    }
    void setTimeAndAdjustBlockTicks(long long arg1)
    {
        ((void(*)(ServerLevel*,long long))0x032BE4C8)(this, arg1);
    }
    void sendParticles(mc_boost::shared_ptr<ServerPlayer> arg1, bool arg2, mc_boost::shared_ptr<ClientboundLevelParticlesPacket> arg3)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<ServerPlayer>,bool,mc_boost::shared_ptr<ClientboundLevelParticlesPacket>))0x032BE63C)(this, arg1, arg2, arg3);
    }
    void sendParticles(ParticleType const *arg1, bool arg2, double arg3, double arg4, double arg5, int arg6, double arg7, double arg8, double arg9, double arg10, arrayWithLength<int> arg11)
    {
        ((void(*)(ServerLevel*,ParticleType const*,bool,double,double,double,int,double,double,double,double,arrayWithLength<int>))0x032BE9A0)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11);
    }
    void sendParticles(ParticleType const *arg1, double arg2, double arg3, double arg4, int arg5, double arg6, double arg7, double arg8, double arg9, arrayWithLength<int> arg10)
    {
        ((void(*)(ServerLevel*,ParticleType const*,double,double,double,int,double,double,double,double,arrayWithLength<int>))0x032BEFB8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10);
    }
    void sendParticles(ParticleType const *arg1, double arg2, double arg3, double arg4, int arg5, double arg6, double arg7, double arg8, double arg9, arrayWithLength<int> arg10, double arg11, double arg12, double arg13)
    {
        ((void(*)(ServerLevel*,ParticleType const*,double,double,double,int,double,double,double,double,arrayWithLength<int>,double,double,double))0x032BF004)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13);
    }
    void sendParticles(mc_boost::shared_ptr<ServerPlayer> arg1, ParticleType const *arg2, bool arg3, double arg4, double arg5, double arg6, int arg7, double arg8, double arg9, double arg10, double arg11, arrayWithLength<int> arg12)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<ServerPlayer>,ParticleType const*,bool,double,double,double,int,double,double,double,double,arrayWithLength<int>))0x032BF634)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12);
    }
    void getEntityByUUID(const mstd::wstring &arg1)
    {
        ((void(*)(ServerLevel*,const mstd::wstring&))0x032BFB74)(this, arg1);
    }
    void findNearestMapFeature(const mstd::wstring &arg1, BlockPos const &arg2, bool arg3)
    {
        ((void(*)(ServerLevel*,const mstd::wstring&,BlockPos const&,bool))0x032BFC84)(this, arg1, arg2, arg3);
    }
    void getPlayer(PlayerUID const &arg1)
    {
        ((void(*)(ServerLevel*,PlayerUID const&))0x032BFD00)(this, arg1);
    }
    void queueSendBlockUpdate(int arg1, int arg2, int arg3, BlockState const *arg4, BlockState const *arg5)
    {
        ((void(*)(ServerLevel*,int,int,int,BlockState const*,BlockState const*))0x032C0454)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void atBlockEntityLimit(Block *arg1)
    {
        ((void(*)(ServerLevel*,Block*))0x032C0544)(this, arg1);
    }
    void setBlock(BlockPos const &arg1, BlockState const *arg2, int arg3 = 0, bool arg4 = false)
    {
        ((void(*)(ServerLevel*,BlockPos const&,BlockState const*,int,bool))0x032C0628)(this, arg1, arg2, arg3, arg4);
    }
    void addEntity(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Entity>))0x032C06DC)(this, arg1);
    }
    void atEntityLimit(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<Entity>))0x032C0E84)(this, arg1);
    }
    void newPrimedTntAllowed()
    {
        ((void(*)(ServerLevel*))0x032C1340)(this);
    }
    void newFallingBlockAllowed()
    {
        ((void(*)(ServerLevel*))0x032C16BC)(this);
    }
    void explodeNextEnderCrystal()
    {
        ((void(*)(ServerLevel*))0x032C1720)(this);
    }
    void flagEntitiesToBeRemoved(unsigned int *arg1, bool *arg2)
    {
        ((void(*)(ServerLevel*,unsigned int*,bool*))0x032C178C)(this, arg1, arg2);
    }
    void GetScoreboard()
    {
        ((void(*)(ServerLevel*))0x032C17A8)(this);
    }
    void *GetServerScoreboard()
    {
        return ((void*(*)(ServerLevel*))0x032C17B0)(this);
    }
    void invalidateChunksOutsideArea(int arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(ServerLevel*,int,int,int,int))0x032C18C8)(this, arg1, arg2, arg3, arg4);
    }
    void blockEntityAddedExtra(mc_boost::shared_ptr<BlockEntity> arg1)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<BlockEntity>))0x032C1970)(this, arg1);
    }
    void blockEntityRemovedExtra(mc_boost::shared_ptr<BlockEntity> arg1)
    {
        ((void(*)(ServerLevel*,mc_boost::shared_ptr<BlockEntity>))0x032C1AE0)(this, arg1);
    }
    bool AllPlayersAreSleeping_()
    {
        return ((bool(*)(ServerLevel*))0x0332FB80)(this);
    }
    
    void invoke_setInitialSpawn(LevelSettings *arg1) { getVTable()->setInitialSpawn__FP13LevelSettings(this, arg1); }
    void invoke_saveLevelData() { getVTable()->saveLevelData__Fv(this); }
};
MC_CHECK_SIZE(ServerLevel, 0x3BC);

} // namespace mc
