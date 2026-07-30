#pragma once

#include <libs/mc/client/sound/SoundSource.hpp>
#include <libs/mc/util/ArrayWithLength.hpp>
#include <libs/mc/util/ParticleType.hpp>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/std/vector.hpp>
#include <libs/mc/internal/boost/unordered_map.hpp>
#include <libs/mc/internal/boost/unordered_set.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/ghs/VTable.hpp>

namespace mc
{

class AABB;
class BlockDestructionProgress;
class BlockEntity;
class BlockPos;
class BlockState;
class ClipChunk;
class Culler;
class Entity;
class EntityRenderDispatcher;
class HitResult;
class IconRegister;
class ItemInstance;
class Level;
class LevelRenderer;
class Minecraft;
class MultiPlayerLevel;
class Player;
class SoundEvent;
class Tesselator;
class Textures;
class Vec3;

} // namespace mc

namespace mc_vtbl
{

struct VTable_LevelRenderer_Functions
{
    MC_VFUNC(void, mc::LevelRenderer, __dt__Fv, bool);
    MC_VFUNC(void, mc::LevelRenderer, blockChanged__FP5LevelRC8BlockPosPC10BlockStateT3ib, mc::Level*, mc::BlockPos const&, mc::BlockState const*, mc::BlockState const*, int, bool);
    MC_VFUNC(void, mc::LevelRenderer, blockLightChanged__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(void, mc::LevelRenderer, setBlocksDirty__FiN51P5Level, int, int, int, int, int, int, mc::Level*);
    MC_VFUNC(void, mc::LevelRenderer, allChanged__Fv, int);
    MC_VFUNC(void, mc::LevelRenderer, playStreamingMusic__FPC10SoundEventRC8BlockPosb, mc::SoundEvent const*, mc::BlockPos const&, bool);
    MC_VFUNC(void, mc::LevelRenderer, playSoundToAllPlayers__FPC10SoundEventQ2_11SoundSource12ESoundSourcedN23fN26, mc::SoundEvent const *, mc::SoundSource::ESoundSource, double, double, double, float, float, float);
    MC_VFUNC(void, mc::LevelRenderer, playSound__FQ2_5boost25shared_ptr__tm__8_6PlayerPC10SoundEventQ2_11SoundSource12ESoundSourcedN24fN27, mc_boost::shared_ptr<mc::Player>, mc::SoundEvent const*, mc::SoundSource::ESoundSource, double, double, double, float, float, float);
    MC_VFUNC(void, mc::LevelRenderer, addParticle__FP5Level14ePARTICLE_TYPEbdN5424arrayWithLength__tm__2_i, mc::Level*, mc::ePARTICLE_TYPE, bool, double, double, double, double, double, double, mc::arrayWithLength<int>);
    MC_VFUNC(void, mc::LevelRenderer, addParticle__FP5Level14ePARTICLE_TYPEbT3dN5524arrayWithLength__tm__2_i, mc::Level*, mc::ePARTICLE_TYPE, bool, bool, double, double, double, double, double, double, mc::arrayWithLength<int>);
    MC_VFUNC(void, mc::LevelRenderer, entityAdded__FQ2_5boost25shared_ptr__tm__8_6Entity, mc_boost::shared_ptr<mc::Entity>);
    MC_VFUNC(void, mc::LevelRenderer, entityRemoved__FQ2_5boost25shared_ptr__tm__8_6Entity, mc_boost::shared_ptr<mc::Entity>);
    MC_VFUNC(void, mc::LevelRenderer, playerRemoved__FQ2_5boost25shared_ptr__tm__8_6Entity, mc_boost::shared_ptr<mc::Entity>);
    MC_VFUNC(void, mc::LevelRenderer, globalLevelEvent__FiRC8BlockPosT1, int, mc::BlockPos const&, int);
    MC_VFUNC(void, mc::LevelRenderer, levelEvent__FQ2_5boost25shared_ptr__tm__8_6PlayeriRC8BlockPosT2, mc_boost::shared_ptr<mc::Player>, int, mc::BlockPos const&, int);
    MC_VFUNC(void, mc::LevelRenderer, destroyBlockProgress__FiRC8BlockPosT1, int, mc::BlockPos const&, int);
    MC_VFUNC(void, mc::LevelRenderer, invalidateChunksOutsideArea__FiN31, int, int, int, int);
};

struct VTable_LevelRenderer : public mc_ghs::VTable, public VTable_LevelRenderer_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class LevelRenderer
{
public:
    class DestroyedBlockManager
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
        unsigned int field_0x30;
        unsigned int field_0x34;
        unsigned int field_0x38;

        static DestroyedBlockManager *__ct(DestroyedBlockManager *ptr)
        {
            return ((DestroyedBlockManager*(*)(DestroyedBlockManager*))0x031882F4)(ptr);
        }
        void tick()
        {
            ((void(*)(DestroyedBlockManager*))0x0319E5E4)(this);
        }
        void updatedChunkAt(Level *arg1, BlockPos const &arg2, int arg3)
        {
            ((void(*)(DestroyedBlockManager*,Level*,BlockPos const&,int))0x031C0D88)(this, arg1, arg2, arg3);
        }
        void destroyingBlockAt(Level *arg1, BlockPos const &arg2)
        {
            ((void(*)(DestroyedBlockManager*,Level*,BlockPos const&))0x031D1520)(this, arg1, arg2);
        }
        void addAABBs(Level *arg1, AABB const *arg2, mstd::vector<AABB*> *arg3)
        {
            ((void(*)(DestroyedBlockManager*,Level*,AABB const*,mstd::vector<AABB*>*))0x031D17C4)(this, arg1, arg2, arg3);
        }
    };
    MC_CHECK_SIZE(DestroyedBlockManager, 0x3C);

    class RecentBlock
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

        void __dt(bool disposing = true)
        {
            ((void(*)(RecentBlock*,bool))0x0319E540)(this, disposing);
        }
        static RecentBlock *__ct(RecentBlock *ptr, BlockPos const &arg2, Level *arg3)
        {
            return ((RecentBlock*(*)(RecentBlock*,BlockPos const&,Level*))0x031D0ED8)(ptr, arg2, arg3);
        }
    };
    MC_CHECK_SIZE(RecentBlock, 0x28);

    struct PositionStruct
    {
        float x, y, z;
    };
    MC_CHECK_SIZE(PositionStruct, 0xC);

    mc_ghs::VTable *vtable;
    unsigned int field_0x4;
    mc_boost::unordered_map<int, mstd::vector<mc_boost::shared_ptr<BlockEntity>>> field_0x8;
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
    Textures *textures;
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
    int field_0xC8; // field197_0xc8 = MemoryTracker::genLists(getGlobalChunkCount() * 3);
    Minecraft *minecraft;
    unsigned int field_0xD0;
    unsigned int field_0xD4;
    unsigned int field_0xD8;
    unsigned int field_0xDC;
    EntityRenderDispatcher *entityRenderDispatcher;
    unsigned int field_0xE4;
    int field_0xE8; // field220_0xe8 = MemoryTracker::genLists(4);
    int field_0xEC; // field221_0xec = field220_0xe8 + 1;
    int field_0xF0; // field222_0xf0 = field220_0xe8 + 2;
    int field_0xF4; // field223_0xf4 = field220_0xe8 + 3;
    unsigned int field_0xF8;
    unsigned int field_0xFC;
    unsigned int field_0x100;
    unsigned int field_0x104;
    unsigned int field_0x108;
    unsigned int field_0x10C;
    unsigned int field_0x110;
    int field_0x114;
    unsigned int field_0x118;
    unsigned int field_0x11C;
    unsigned int field_0x120;
    unsigned int field_0x124;
    unsigned int field_0x128;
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
    mc_boost::unordered_set<mc_boost::shared_ptr<BlockEntity>> field_0x168;
    unsigned int field_0x180;
    int field_0x184; // field379_0x184 = MemoryTracker::genLists(1);
    double field_0x188;
    double field_0x190;
    double field_0x198;
    double field_0x1A0;
    double field_0x1A8;
    double field_0x1B0;
    double field_0x1B8;
    double field_0x1C0;
    double field_0x1C8;
    double field_0x1D0;
    double field_0x1D8;
    double field_0x1E0;
    unsigned int field_0x1E8;
    unsigned int field_0x1EC;
    unsigned int field_0x1F0;
    unsigned int field_0x1F4;
    unsigned int field_0x1F8;
    mc_boost::unordered_map<int, BlockDestructionProgress*> field_0x1FC;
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
    mstd::vector<void*> field_0x23C;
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
    DestroyedBlockManager *destroyedBlockManager;
    float field_0x280;
    void *field_0x284; // field512_0x28 = __nwa(getGlobalChunkCount());
    mstd::vector<void*> field_0x288;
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
    bool field_0x2C4;
    unsigned int field_0x2C8;
    unsigned int field_0x2CC;

    mc_vtbl::VTable_LevelRenderer *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_LevelRenderer*>(vtable);
    }

    static int getGlobalChunkCount()
    {
        return ((int(*)())0x03185A4C)();
    }
    void renderStars()
    {
        ((void(*)(LevelRenderer*))0x03185A58)(this);
    }
    void createCloudMesh()
    {
        ((void(*)(LevelRenderer*))0x03185FC4)(this);
    }
    static LevelRenderer *__ct(LevelRenderer *ptr, Minecraft *arg1, Textures *arg2)
    {
        return ((LevelRenderer*(*)(LevelRenderer*,Minecraft*,Textures*))0x0318836C)(ptr, arg1, arg2);
    }
    void activePlayers()
    {
        ((void(*)(LevelRenderer*))0x0318DC2C)(this);
    }
    void nonStackDirtyChunksAdded()
    {
        ((void(*)(LevelRenderer*))0x0318E218)(this);
    }
    void resortChunks(int arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(LevelRenderer*,int,int,int,int))0x0318E3C4)(this, arg1, arg2, arg3, arg4);
    }
    void allChanged(int arg1)
    {
        ((void(*)(LevelRenderer*,int))0x0318E624)(this, arg1);
    }
    void allChanged();
    void setLevel(int arg1, MultiPlayerLevel *arg2)
    {
        ((void(*)(LevelRenderer*,int,MultiPlayerLevel*))0x0318EF7C)(this, arg1, arg2);
    }
    void tick()
    {
        ((void(*)(LevelRenderer*))0x031A4114)(this);
    }
    void clear()
    {
        ((void(*)(LevelRenderer*))0x031AE574)(this);
    }
    // void allChanged()
    // {
    //     ((void(*)(LevelRenderer*))0x031B5FCC)(this);
    // }
    static void sortEntDisFunc(std::pair<int, double> arg1, std::pair<int, double> arg2)
    {
        ((void(*)(std::pair<int, double>,std::pair<int, double>))0x031B7B54)(arg1, arg2);
    }
    bool shouldEntityGlow(mc_boost::shared_ptr<Entity> arg1, mc_boost::shared_ptr<Entity> arg2, Culler *arg3)
    {
        return ((bool(*)(LevelRenderer*,mc_boost::shared_ptr<Entity>,mc_boost::shared_ptr<Entity>,Culler*))0x031B7B6C)(this, arg1, arg2, arg3);
    }
    static void getDimensionIndexFromId(int arg1)
    {
        ((void(*)(int))0x031B7DA0)(arg1);
    }
    static bool isGlobalIndexInSameDimension(int arg1, Level *arg2)
    {
        return ((bool(*)(int,Level*))0x031B7DC4)(arg1, arg2);
    }
    void setupDestroyState()
    {
        ((void(*)(LevelRenderer*))0x031B80A8)(this);
    }
    void restoreDestroyState()
    {
        ((void(*)(LevelRenderer*))0x031B819C)(this);
    }
    void renderEntities(mc_boost::shared_ptr<Entity> arg1, Culler *arg2, float arg3)
    {
        ((void(*)(LevelRenderer*,mc_boost::shared_ptr<Entity>,Culler*,float))0x031B8298)(this, arg1, arg2, arg3);
    }
    void getBucketMask(double arg1, double arg2, double arg3, ClipChunk *arg4)
    {
        ((void(*)(LevelRenderer*,double,double,double,ClipChunk*))0x031BB384)(this, arg1, arg2, arg3, arg4);
    }
    void setupCameraInsideAreas(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(LevelRenderer*,mc_boost::shared_ptr<Entity>))0x031BB3EC)(this, arg1);
    }
    void clippedByCameraInsideAreas(ClipChunk *arg1)
    {
        ((void(*)(LevelRenderer*,ClipChunk*))0x031BB5E8)(this, arg1);
    }
    void renderChunks(int arg1, int arg2, int arg3, double arg4)
    {
        ((void(*)(LevelRenderer*,int,int,int,double))0x031BB8BC)(this, arg1, arg2, arg3, arg4);
    }
    void render(mc_boost::shared_ptr<Entity> arg1, int arg2, double arg3, bool arg4)
    {
        ((void(*)(LevelRenderer*,mc_boost::shared_ptr<Entity>,int,double,bool))0x031BC358)(this, arg1, arg2, arg3, arg4);
    }
    void renderSky(float arg1)
    {
        ((void(*)(LevelRenderer*,float))0x031BC7E0)(this, arg1);
    }
    void renderHaloRing(float arg1)
    {
        ((void(*)(LevelRenderer*,float))0x031BE4F8)(this, arg1);
    }
    void renderAdvancedClouds(float arg1, int arg2, double arg3, double arg4, double arg5)
    {
        ((void(*)(LevelRenderer*,float,int,double,double,double))0x031BE9E0)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void renderClouds(float arg1, int arg2, double arg3, double arg4, double arg5)
    {
        ((void(*)(LevelRenderer*,float,int,double,double,double))0x031BFAE4)(this, arg1, arg2, arg3, arg4, arg5);
    }
    bool isInCloud(double arg1, double arg2, double arg3, float arg4)
    {
        return ((bool(*)(LevelRenderer*,double,double,double,float))0x031C06A4)(this, arg1, arg2, arg3, arg4);
    }
    void setGlobalChunkFlag(int arg1, unsigned char arg2, unsigned char arg3)
    {
        ((void(*)(LevelRenderer*,int,unsigned char,unsigned char))0x031C0770)(this, arg1, arg2, arg3);
    }
    static int getGlobalIndexForChunk(int arg1, int arg2, int arg3, Level *arg4)
    {
        return ((int(*)(int,int,int,Level*))0x031C0F78)(arg1, arg2, arg3, arg4);
    }
    void getGlobalChunkFlag(int arg1, int arg2, int arg3, Level *arg4, unsigned char arg5, unsigned char arg6)
    {
        ((void(*)(LevelRenderer*,int,int,int,Level*,unsigned char,unsigned char))0x031C1008)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void updateDirtyChunks(unsigned int *arg1)
    {
        ((void(*)(LevelRenderer*,unsigned int*))0x031C1088)(this, arg1);
    }
    void renderHit(mc_boost::shared_ptr<Player> arg1, HitResult const *arg2, int arg3, mc_boost::shared_ptr<ItemInstance> arg4, float arg5)
    {
        ((void(*)(LevelRenderer*,mc_boost::shared_ptr<Player>,HitResult const*,int,mc_boost::shared_ptr<ItemInstance>,float))0x031C2084)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void renderDestroyAnimation(Tesselator *arg1, mc_boost::shared_ptr<Player> arg2, float arg3)
    {
        ((void(*)(LevelRenderer*,Tesselator*,mc_boost::shared_ptr<Player>,float))0x031C2304)(this, arg1, arg2, arg3);
    }
    static void renderLineBox(AABB const *arg1, int arg2)
    {
        ((void(*)(AABB const*,int))0x031C2BE0)(arg1, arg2);
    }
    void renderHitOutline(mc_boost::shared_ptr<Player> arg1, HitResult const *arg2, int arg3, float arg4)
    {
        ((void(*)(LevelRenderer*,mc_boost::shared_ptr<Player>,HitResult const*,int,float))0x031C3020)(this, arg1, arg2, arg3, arg4);
    }
    static void renderColoredLineBox(AABB const *arg1, int arg2, bool arg3)
    {
        ((void(*)(AABB const*,int,bool))0x031C34D0)(arg1, arg2, arg3);
    }
    static void renderLine(mstd::vector<PositionStruct> *arg1, mstd::vector<int> *arg2, mstd::vector<int> *arg3, float arg4)
    {
        ((void(*)(mstd::vector<PositionStruct>*,mstd::vector<int>*,mstd::vector<int>*,float))0x031C3D64)(arg1, arg2, arg3, arg4);
    }
    static void renderColoredBox(AABB const *arg1, int arg2, int arg3)
    {
        ((void(*)(AABB const*,int,int))0x031C4244)(arg1, arg2, arg3);
    }
    static void renderStringInWorld(mc_boost::shared_ptr<Entity> arg1, mstd::wstring &arg2, Vec3 *arg3)
    {
        ((void(*)(mc_boost::shared_ptr<Entity>,mstd::wstring&,Vec3*))0x031C4734)(arg1, arg2, arg3);
    }
    static void renderStringOnPlane(mc_boost::shared_ptr<Entity> arg1, mstd::wstring &arg2, Vec3 *arg3, Vec3 *arg4)
    {
        ((void(*)(mc_boost::shared_ptr<Entity>,mstd::wstring&,Vec3*,Vec3*))0x031C4B4C)(arg1, arg2, arg3, arg4);
    }
    static void renderDebugVolume(mc_boost::shared_ptr<Entity> arg1, mstd::wstring &arg2, AABB const *arg3, int arg4, bool arg5, bool arg6, bool arg7, bool arg8)
    {
        ((void(*)(mc_boost::shared_ptr<Entity>,mstd::wstring&,AABB const*,int,bool,bool,bool,bool))0x031C4D80)(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    static void renderFancyTextDebugVolume(mc_boost::shared_ptr<Entity> arg1, mstd::wstring &arg2, AABB const *arg3, int arg4, bool arg5, bool arg6, bool arg7)
    {
        ((void(*)(mc_boost::shared_ptr<Entity>,mstd::wstring&,AABB const*,int,bool,bool,bool))0x031C502C)(arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    static void renderDebugWireframeVolume(mc_boost::shared_ptr<Entity> arg1, mstd::wstring &arg2, AABB const *arg3, int arg4, bool arg5, bool arg6, bool arg7, bool arg8)
    {
        ((void(*)(mc_boost::shared_ptr<Entity>,mstd::wstring&,AABB const*,int,bool,bool,bool,bool))0x031C5A70)(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void setDirty(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, Level *arg7)
    {
        ((void(*)(LevelRenderer*,int,int,int,int,int,int,Level*))0x031C5DC8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void blockChanged(Level *arg1, BlockPos const &arg2, BlockState const *arg3, BlockState const *arg4, int arg5, bool arg6)
    {
        ((void(*)(LevelRenderer*,Level*,BlockPos const&,BlockState const*,BlockState const*,int,bool))0x031C6304)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void blockLightChanged(BlockPos const &arg1)
    {
        ((void(*)(LevelRenderer*,BlockPos const&))0x031C633C)(this, arg1);
    }
    void setBlocksDirty(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, Level *arg7)
    {
        ((void(*)(LevelRenderer*,int,int,int,int,int,int,Level*))0x031C6378)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void cull(Culler *arg1, float arg2)
    {
        ((void(*)(LevelRenderer*,Culler*,float))0x031C63A0)(this, arg1, arg2);
    }
    void notifyNearbyEntities(Level *arg1, BlockPos const &arg2, bool arg3)
    {
        ((void(*)(LevelRenderer*,Level*,BlockPos const&,bool))0x031C670C)(this, arg1, arg2, arg3);
    }
    void playStreamingMusic(SoundEvent const *arg1, BlockPos const &arg2, bool arg3)
    {
        ((void(*)(LevelRenderer*,SoundEvent const*,BlockPos const&,bool))0x031C68C8)(this, arg1, arg2, arg3);
    }
    void playSound(mc_boost::shared_ptr<Player> arg1, SoundEvent const *arg2, SoundSource::ESoundSource arg3, double arg4, double arg5, double arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(LevelRenderer*,mc_boost::shared_ptr<Player>,SoundEvent const*,SoundSource::ESoundSource,double,double,double,float,float,float))0x031C6A98)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void addParticle(Level *arg1, ePARTICLE_TYPE arg2, bool arg3, double arg4, double arg5, double arg6, double arg7, double arg8, double arg9, arrayWithLength<int> arg10)
    {
        ((void(*)(LevelRenderer*,Level*,ePARTICLE_TYPE,bool,double,double,double,double,double,double,arrayWithLength<int>))0x031C6A9C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10);
    }
    void calculateParticleLevel(Level *arg1, bool arg2)
    {
        ((void(*)(LevelRenderer*,Level*,bool))0x031C6AE4)(this, arg1, arg2);
    }
    void addParticleInternal(Level *arg1, ePARTICLE_TYPE arg2, bool arg3, bool arg4, double arg5, double arg6, double arg7, double arg8, double arg9, double arg10, arrayWithLength<int> arg11)
    {
        ((void(*)(LevelRenderer*,Level*,ePARTICLE_TYPE,bool,bool,double,double,double,double,double,double,arrayWithLength<int>))0x031C6BA8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11);
    }
    void addParticle(Level *arg1, ePARTICLE_TYPE arg2, bool arg3, bool arg4, double arg5, double arg6, double arg7, double arg8, double arg9, double arg10, arrayWithLength<int> arg11)
    {
        ((void(*)(LevelRenderer*,Level*,ePARTICLE_TYPE,bool,bool,double,double,double,double,double,double,arrayWithLength<int>))0x031C7520)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11);
    }
    void addParticle(Level *arg1, ParticleType const *arg2, double arg3, double arg4, double arg5, double arg6, double arg7, double arg8, arrayWithLength<int> arg9)
    {
        ((void(*)(LevelRenderer*,Level*,ParticleType const*,double,double,double,double,double,double,arrayWithLength<int>))0x031C7564)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void addParticleInternal(Level *arg1, ePARTICLE_TYPE arg2, bool arg3, double arg4, double arg5, double arg6, double arg7, double arg8, double arg9, arrayWithLength<int> arg10)
    {
        ((void(*)(LevelRenderer*,Level*,ePARTICLE_TYPE,bool,double,double,double,double,double,double,arrayWithLength<int>))0x031C76A0)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10);
    }
    void entityAdded(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(LevelRenderer*,mc_boost::shared_ptr<Entity>))0x031C76E4)(this, arg1);
    }
    void entityRemoved(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(LevelRenderer*,mc_boost::shared_ptr<Entity>))0x031C7A70)(this, arg1);
    }
    void globalLevelEvent(int arg1, BlockPos const &arg2, int arg3)
    {
        ((void(*)(LevelRenderer*,int,BlockPos const&,int))0x031C7D38)(this, arg1, arg2, arg3);
    }
    void levelEvent(mc_boost::shared_ptr<Player> arg1, int arg2, BlockPos const &arg3, int arg4)
    {
        ((void(*)(LevelRenderer*,mc_boost::shared_ptr<Player>,int,BlockPos const&,int))0x031C86C8)(this, arg1, arg2, arg3, arg4);
    }
    void destroyBlockProgress(int arg1, BlockPos const &arg2, int arg3)
    {
        ((void(*)(LevelRenderer*,int,BlockPos const&,int))0x031CFACC)(this, arg1, arg2, arg3);
    }
    void registerTextures(IconRegister *arg1)
    {
        ((void(*)(LevelRenderer*,IconRegister*))0x031CFC68)(this, arg1);
    }
    void fullyFlagRenderableBlockEntitiesToBeRemoved()
    {
        ((void(*)(LevelRenderer*))0x031CFF58)(this);
    }
    static void getGlobalIndexForChunk(int arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(int,int,int,int))0x031D00E4)(arg1, arg2, arg3, arg4);
    }
    void setGlobalChunkFlag(int arg1, int arg2, int arg3, Level *arg4, unsigned char arg5, unsigned char arg6)
    {
        ((void(*)(LevelRenderer*,int,int,int,Level*,unsigned char,unsigned char))0x031D0154)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void clearGlobalChunkFlag(int arg1, int arg2, int arg3, Level *arg4, unsigned char arg5, unsigned char arg6)
    {
        ((void(*)(LevelRenderer*,int,int,int,Level*,unsigned char,unsigned char))0x031D01C4)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void getGlobalChunkFlags(int arg1, int arg2, int arg3, Level *arg4)
    {
        ((void(*)(LevelRenderer*,int,int,int,Level*))0x031D0234)(this, arg1, arg2, arg3, arg4);
    }
    void setGlobalChunkFlags(int arg1, int arg2, int arg3, Level *arg4, unsigned char arg5)
    {
        ((void(*)(LevelRenderer*,int,int,int,Level*,unsigned char))0x031D0294)(this, arg1, arg2, arg3, arg4, arg5);
    }
    unsigned char incGlobalChunkRefCount(int arg1, int arg2, int arg3, Level *arg4)
    {
        return ((unsigned char(*)(LevelRenderer*,int,int,int,Level*))0x031D02F8)(this, arg1, arg2, arg3, arg4);
    }
    unsigned char decGlobalChunkRefCount(int arg1, int arg2, int arg3, Level *arg4)
    {
        return ((unsigned char(*)(LevelRenderer*,int,int,int,Level*))0x031D0384)(this, arg1, arg2, arg3, arg4);
    }
    void checkAllPresentChunks(bool *arg1)
    {
        ((void(*)(LevelRenderer*,bool*))0x031D0410)(this, arg1);
    }
    void __dt(bool disposing = false)
    {
        ((void(*)(LevelRenderer*,bool))0x031D0DE0)(this, disposing);
    }
    void playerRemoved(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(LevelRenderer*,mc_boost::shared_ptr<Entity>))0x0323F660)(this, arg1);
    }

    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    void invoke_blockChanged(Level *arg1, BlockPos const &arg2, BlockState const *arg3, BlockState const *arg4, int arg5, bool arg6) { getVTable()->blockChanged__FP5LevelRC8BlockPosPC10BlockStateT3ib(this, arg1, arg2, arg3, arg4, arg5, arg6); }
    void invoke_blockLightChanged(BlockPos const &arg1) { getVTable()->blockLightChanged__FRC8BlockPos(this, arg1); }
    void invoke_setBlocksDirty(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, Level *arg7) { getVTable()->setBlocksDirty__FiN51P5Level(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7); }
    void invoke_allChanged(int arg1) { getVTable()->allChanged__Fv(this, arg1); }
    void invoke_playStreamingMusic(SoundEvent const *arg1, BlockPos const &arg2, bool arg3) { getVTable()->playStreamingMusic__FPC10SoundEventRC8BlockPosb(this, arg1, arg2, arg3); }
    void invoke_playSoundToAllPlayers(SoundEvent const *arg1, SoundSource::ESoundSource arg2, double arg3, double arg4, double arg5, float arg6, float arg7, float arg8) { getVTable()->playSoundToAllPlayers__FPC10SoundEventQ2_11SoundSource12ESoundSourcedN23fN26(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8); }
    void invoke_playSound(mc_boost::shared_ptr<Player> arg1, SoundEvent const *arg2, SoundSource::ESoundSource arg3, double arg4, double arg5, double arg6, float arg7, float arg8, float arg9) { getVTable()->playSound__FQ2_5boost25shared_ptr__tm__8_6PlayerPC10SoundEventQ2_11SoundSource12ESoundSourcedN24fN27(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9); }
    void invoke_addParticle(Level *arg1, ePARTICLE_TYPE arg2, bool arg3, double arg4, double arg5, double arg6, double arg7, double arg8, double arg9, arrayWithLength<int> arg10) { getVTable()->addParticle__FP5Level14ePARTICLE_TYPEbdN5424arrayWithLength__tm__2_i(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10); }
    void invoke_addParticle(Level *arg1, ePARTICLE_TYPE arg2, bool arg3, bool arg4, double arg5, double arg6, double arg7, double arg8, double arg9, double arg10, arrayWithLength<int> arg11) { getVTable()->addParticle__FP5Level14ePARTICLE_TYPEbT3dN5524arrayWithLength__tm__2_i(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11); }
    void invoke_entityAdded(mc_boost::shared_ptr<Entity> arg1) { getVTable()->entityAdded__FQ2_5boost25shared_ptr__tm__8_6Entity(this, arg1); }
    void invoke_entityRemoved(mc_boost::shared_ptr<Entity> arg1) { getVTable()->entityRemoved__FQ2_5boost25shared_ptr__tm__8_6Entity(this, arg1); }
    void invoke_playerRemoved(mc_boost::shared_ptr<Entity> arg1) { getVTable()->playerRemoved__FQ2_5boost25shared_ptr__tm__8_6Entity(this, arg1); }
    void invoke_globalLevelEvent(int arg1, BlockPos const &arg2, int arg3) { getVTable()->globalLevelEvent__FiRC8BlockPosT1(this, arg1, arg2, arg3); }
    void invoke_levelEvent(mc_boost::shared_ptr<Player> arg1, int arg2, BlockPos const &arg3, int arg4) { getVTable()->levelEvent__FQ2_5boost25shared_ptr__tm__8_6PlayeriRC8BlockPosT2(this, arg1, arg2, arg3, arg4); }
    void invoke_destroyBlockProgress(int arg1, BlockPos const &arg2, int arg3) { getVTable()->destroyBlockProgress__FiRC8BlockPosT1(this, arg1, arg2, arg3); }
    void invoke_invalidateChunksOutsideArea(int arg1, int arg2, int arg3, int arg4) { getVTable()->invalidateChunksOutsideArea__FiN31(this, arg1, arg2, arg3, arg4); }
};
MC_CHECK_SIZE(LevelRenderer, 0x2D0);

} // namespace mc
