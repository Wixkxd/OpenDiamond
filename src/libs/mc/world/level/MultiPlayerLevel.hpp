#pragma once

#include "Level.hpp"

namespace mc
{

class ClientboundBlockEntityDataPacket;
class Minecart;
class ClientPacketListener;
class Difficulty;

} // namespace mc

namespace mc_vtbl
{

struct VTable_MultiPlayerLevel_Functions
{
};

struct VTable_MultiPlayerLevel : public mc_ghs::VTable, public VTable_MultiPlayerLevel_Functions
{
    MC_VFUNC(void, mc::MultiPlayerLevel, makeSoundUpdater__FQ2_5boost28shared_ptr__tm__10_8Minecart, mc_boost::shared_ptr<mc::Minecart>);
    MC_VFUNC(void, mc::MultiPlayerLevel, setDayTime__FL, long long);
};
    
} // namespace mc_vtbl

namespace mc
{

class MultiPlayerLevel : public Level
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

    mc_vtbl::VTable_MultiPlayerLevel *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_MultiPlayerLevel*>(vtable);
    }

    void removeClientPacketListener(ClientPacketListener *arg1, bool arg2)
    {
        ((void(*)(MultiPlayerLevel*,ClientPacketListener*,bool))0x03190A50)(this, arg1, arg2);
    }
    void GetClientScoreboard()
    {
        ((void(*)(MultiPlayerLevel*))0x0319E4E8)(this);
    }
    void animateTick(int arg1, int arg2, int arg3)
    {
        ((void(*)(MultiPlayerLevel*,int,int,int))0x031A3DB0)(this, arg1, arg2, arg3);
    }
    void animateTickDoWork()
    {
        ((void(*)(MultiPlayerLevel*))0x031AA6E4)(this);
    }
    void removeAllPendingEntityRemovals()
    {
        ((void(*)(MultiPlayerLevel*))0x031AED0C)(this);
    }
    void playLocalSound(BlockPos const &arg1, SoundEvent const *arg2, SoundSource::ESoundSource arg3, float arg4, float arg5, bool arg6, float arg7)
    {
        ((void(*)(MultiPlayerLevel*,BlockPos const&,SoundEvent const*,SoundSource::ESoundSource,float,float,bool,float))0x031C8624)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void MultiPlayerLevelInit(ClientPacketListener *arg1, LevelSettings *arg2, Difficulty const *arg3, int arg4)
    {
        ((void(*)(MultiPlayerLevel*,ClientPacketListener*,LevelSettings*,Difficulty const*,int))0x031F9B08)(this, arg1, arg2, arg3, arg4);
    }
    static MultiPlayerLevel *__ct(MultiPlayerLevel *ptr, mc_boost::shared_ptr<LevelStorage> arg2, ClientPacketListener *arg3, LevelSettings *arg4, int arg5, Difficulty const *arg6, int arg7)
    {
        return ((MultiPlayerLevel*(*)(MultiPlayerLevel*,mc_boost::shared_ptr<LevelStorage>,ClientPacketListener*,LevelSettings*,int,Difficulty const*,int))0x031F9D44)(ptr, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    static MultiPlayerLevel *__ct(MultiPlayerLevel *ptr, ClientPacketListener *arg2, LevelSettings *arg3, int arg4, Difficulty const *arg5, int arg6)
    {
        return ((MultiPlayerLevel*(*)(MultiPlayerLevel*,ClientPacketListener*,LevelSettings*,int,Difficulty const*,int))0x031FA1E4)(ptr, arg2, arg3, arg4, arg5, arg6);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(MultiPlayerLevel*,bool))0x031FA900)(this, disposing);
    }
    void tick()
    {
        ((void(*)(MultiPlayerLevel*))0x031FAE5C)(this);
    }
    void clearResetRegion(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
    {
        ((void(*)(MultiPlayerLevel*,int,int,int,int,int,int))0x031FB81C)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void createChunkSource()
    {
        ((void(*)(MultiPlayerLevel*))0x031FB908)(this);
    }
    void getChunkSource()
    {
        ((void(*)(MultiPlayerLevel*))0x031FBA00)(this);
    }
    bool hasChunk(int arg1, int arg2, bool arg3)
    {
        return ((bool(*)(MultiPlayerLevel*,int,int,bool))0x031FBA10)(this, arg1, arg2, arg3);
    }
    bool hasChunksAt(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, bool arg7)
    {
        return ((bool(*)(MultiPlayerLevel*,int,int,int,int,int,int,bool))0x031FBAA4)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void getChunkIfHasChunk(int arg1, int arg2, bool arg3)
    {
        ((void(*)(MultiPlayerLevel*,int,int,bool))0x031FBACC)(this, arg1, arg2, arg3);
    }
    void validateSpawn()
    {
        ((void(*)(MultiPlayerLevel*))0x031FBB54)(this);
    }
    void tickBlocks()
    {
        ((void(*)(MultiPlayerLevel*))0x031FBB58)(this);
    }
    void ReloadChunk(int arg1, int arg2, std::vector<MC_UNDEFINED_TYPE(LevelChunk::BlockChange)> const *arg3, bool arg4)
    {
        ((void(*)(MultiPlayerLevel*,int,int,std::vector<MC_UNDEFINED_TYPE(LevelChunk::BlockChange)> const*,bool))0x031FBD28)(this, arg1, arg2, arg3, arg4);
    }
    void setChunkVisible(int arg1, int arg2, bool arg3, bool arg4)
    {
        ((void(*)(MultiPlayerLevel*,int,int,bool,bool))0x031FBF0C)(this, arg1, arg2, arg3, arg4);
    }
    void addEntity(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(MultiPlayerLevel*,mc_boost::shared_ptr<Entity>))0x031FCECC)(this, arg1);
    }
    void removeEntity(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(MultiPlayerLevel*,mc_boost::shared_ptr<Entity>))0x031FD3B0)(this, arg1);
    }
    void entityAdded(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(MultiPlayerLevel*,mc_boost::shared_ptr<Entity>))0x031FD504)(this, arg1);
    }
    void entityRemoved(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(MultiPlayerLevel*,mc_boost::shared_ptr<Entity>))0x031FD644)(this, arg1);
    }
    void putEntity(int arg1, mc_boost::shared_ptr<Entity> arg2)
    {
        ((void(*)(MultiPlayerLevel*,int,mc_boost::shared_ptr<Entity>))0x031FD7D4)(this, arg1, arg2);
    }
    void getEntity(int arg1)
    {
        ((void(*)(MultiPlayerLevel*,int))0x031FDBE0)(this, arg1);
    }
    void removeEntity(int arg1)
    {
        ((void(*)(MultiPlayerLevel*,int))0x031FDF1C)(this, arg1);
    }
    void removeEntities(std::vector<mc_boost::shared_ptr<Entity>, std::allocator<mc_boost::shared_ptr<Entity>>> *arg1)
    {
        ((void(*)(MultiPlayerLevel*,std::vector<mc_boost::shared_ptr<Entity>, std::allocator<mc_boost::shared_ptr<Entity>>>*))0x031FE25C)(this, arg1);
    }
    void setBlock(BlockPos const &arg1, BlockState const *arg2, int arg3, bool arg4)
    {
        ((void(*)(MultiPlayerLevel*,BlockPos const&,BlockState const*,int,bool))0x031FE5EC)(this, arg1, arg2, arg3, arg4);
    }
    void doSetBlockAndData(BlockPos const &arg1, BlockState const *arg2, BlockState const *arg3)
    {
        ((void(*)(MultiPlayerLevel*,BlockPos const&,BlockState const*,BlockState const*))0x031FE600)(this, arg1, arg2, arg3);
    }
    void disconnect(bool arg1)
    {
        ((void(*)(MultiPlayerLevel*,bool))0x031FE91C)(this, arg1);
    }
    void makeSoundUpdater(mc_boost::shared_ptr<Minecart> arg1)
    {
        ((void(*)(MultiPlayerLevel*,mc_boost::shared_ptr<Minecart>))0x031FEDCC)(this, arg1);
    }
    void tickWeather(bool arg1)
    {
        ((void(*)(MultiPlayerLevel*,bool))0x031FEDD4)(this, arg1);
    }
    void getChunkPollRange()
    {
        ((void(*)(MultiPlayerLevel*))0x031FEDD8)(this);
    }
    void tickClientSideBlocks(int arg1, int arg2, LevelChunk *arg3)
    {
        ((void(*)(MultiPlayerLevel*,int,int,LevelChunk*))0x031FEDE8)(this, arg1, arg2, arg3);
    }
    void playSound(mc_boost::shared_ptr<Player> arg1, double arg2, double arg3, double arg4, SoundEvent const *arg5, SoundSource::ESoundSource arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(MultiPlayerLevel*,mc_boost::shared_ptr<Player>,double,double,double,SoundEvent const*,SoundSource::ESoundSource,float,float,float))0x031FF120)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void playLocalSound(double arg1, double arg2, double arg3, SoundEvent const *arg4, SoundSource::ESoundSource arg5, float arg6, float arg7, bool arg8, float arg9)
    {
        ((void(*)(MultiPlayerLevel*,double,double,double,SoundEvent const*,SoundSource::ESoundSource,float,float,bool,float))0x031FF1B0)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void createFireworks(double arg1, double arg2, double arg3, double arg4, double arg5, double arg6, CompoundTag *arg7)
    {
        ((void(*)(MultiPlayerLevel*,double,double,double,double,double,double,CompoundTag*))0x031FF67C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void sendPacketToServer(mc_boost::shared_ptr<Packet> arg1)
    {
        ((void(*)(MultiPlayerLevel*,mc_boost::shared_ptr<Packet>))0x031FF6E0)(this, arg1);
    }
    void setDayTime(long long arg1)
    {
        ((void(*)(MultiPlayerLevel*,long long))0x031FF6E4)(this, arg1);
    }
    void dataReceivedForChunk(int arg1, int arg2)
    {
        ((void(*)(MultiPlayerLevel*,int,int))0x031FF6F4)(this, arg1, arg2);
    }
    void removeUnusedBlockEntitiesInRegion(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
    {
        ((void(*)(MultiPlayerLevel*,int,int,int,int,int,int))0x031FF708)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void GetScoreboard()
    {
        ((void(*)(MultiPlayerLevel*))0x031FFC98)(this);
    }
    void DropChunksOutsideArea(int arg1, int arg2, int arg3, int arg4, bool arg5)
    {
        ((void(*)(MultiPlayerLevel*,int,int,int,int,bool))0x031FFCA0)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void StopReloadChunk(int arg1, int arg2)
    {
        ((void(*)(MultiPlayerLevel*,int,int))0x031FFCB4)(this, arg1, arg2);
    }
    void MustQueueBlockEntityDataPackets()
    {
        ((void(*)(MultiPlayerLevel*))0x031FFCC8)(this);
    }
    void QueueBlockEntityDataPacket(mc_boost::shared_ptr<ClientboundBlockEntityDataPacket> const &arg1)
    {
        ((void(*)(MultiPlayerLevel*,mc_boost::shared_ptr<ClientboundBlockEntityDataPacket> const&))0x031FFCDC)(this, arg1);
    }
    void BlockUntilSafeToChangeSaveData(bool arg1)
    {
        ((void(*)(MultiPlayerLevel*,bool))0x031FFCF0)(this, arg1);
    }

    void invoke_makeSoundUpdater(mc_boost::shared_ptr<Minecart> arg1) { getVTable()->makeSoundUpdater__FQ2_5boost28shared_ptr__tm__10_8Minecart(this, arg1); }
    void invoke_setDayTime(long long arg1) { getVTable()->setDayTime__FL(this, arg1); }
};
MC_CHECK_SIZE(MultiPlayerLevel, 0x2A8);

} // namespace mc
