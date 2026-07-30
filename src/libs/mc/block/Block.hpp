#pragma once

#include <libs/mc/world/level/material/PushReaction.hpp>
#include <libs/mc/block/SoundType.hpp>
#include <libs/mc/util/ArrayWithLength.hpp>
#include <libs/mc/util/InteractionHand.hpp>
#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>

#include <cmath>

namespace mstd { template <typename T> class vector; }

namespace mc
{

class AABB;
class Block;
class BlockEntity;
class BlockPos;
class BlockState;
class BlockStateDefinition;
class BlockTooltipDataHolder;
class Direction;
class Entity;
class Explosion;
class HtmlString;
class IconRegister;
class Item;
class ItemInstance;
class Level;
class LevelSource;
class LivingEntity;
class Material;
class MaterialColor;
class Mirror;
class Player;
class Property;
class Random;
class ResourceLocation;
class Rotation;
class Vec3;

} // namespace mc

namespace mc_vtbl
{

struct VTable_Block_Functions
{
    MC_VFUNC(void, mc::Block, isTopSolidBlocking__FPC10BlockState);
    MC_VFUNC(void, mc::Block, canProvideSupport__FPC10BlockStatePC9Direction17EBlockSupportType);
    MC_VFUNC(void, mc::Block, isValidSpawn__FPC10BlockStateQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Block, getLightEmission__FPC10BlockState);
    MC_VFUNC(void, mc::Block, ParticlesSurviveWithin__Fv);
    MC_VFUNC(void, mc::Block, GetInteractTooltip__FRC22BlockTooltipDataHolder);
    MC_VFUNC(void, mc::Block, GetHitTooltip__FRC22BlockTooltipDataHolder);
    MC_VFUNC(mc::MaterialColor*, mc::Block, getMapColor__FPC10BlockStateP11LevelSourceRC8BlockPos, const mc::BlockState*, mc::LevelSource*, const mc::BlockPos&);
    MC_VFUNC(mc::BlockState*, mc::Block, getBlockState__Fi, int);
    MC_VFUNC(int, mc::Block, convertBlockStateToLegacyData__FPC10BlockState, mc::BlockState const*);
    MC_VFUNC(void, mc::Block, setPropertyValueFromString__FPC10BlockStatePC8PropertyRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w);
    MC_VFUNC(void, mc::Block, fillVirtualBlockStateProperties__FPC10BlockStateP11LevelSourceRC8BlockPos);
    MC_VFUNC(void, mc::Block, rotate__FPC10BlockStateP8Rotation);
    MC_VFUNC(void, mc::Block, mirror__FPC10BlockStateP6Mirror);
    MC_VFUNC(void, mc::Block, __dt__Fv, bool);
    MC_VFUNC(void, mc::Block, DerivedInit__Fv);
    MC_VFUNC(void, mc::Block, sendBlockData__FUc);
    MC_VFUNC(void, mc::Block, setSoundType__FPC9SoundType);
    MC_VFUNC(void, mc::Block, setLightBlock__Fi);
    MC_VFUNC(void, mc::Block, setLightEmission__Ff);
    MC_VFUNC(void, mc::Block, setExplodeable__Ff);
    MC_VFUNC(void, mc::Block, isSolidBlockingCube__FPC10BlockState);
    MC_VFUNC(void, mc::Block, isSolidBlockingCubeAndNotSignalSource__FPC10BlockState);
    MC_VFUNC(void, mc::Block, isViewBlocking__FPC10BlockState);
    MC_VFUNC(void, mc::Block, isCubeShaped__FPC10BlockState);
    MC_VFUNC(void, mc::Block, hasCustomBreakingProgress__FPC10BlockState);
    MC_VFUNC(void, mc::Block, isPathfindable__FP11LevelSourceRC8BlockPos);
    MC_VFUNC(void, mc::Block, getRenderShape__FPC10BlockState);
    MC_VFUNC(void, mc::Block, hasInHandRenderOffset__Fv);
    MC_VFUNC(void, mc::Block, mayReplaceWithPlace__FP11LevelSourceRC8BlockPos);
    MC_VFUNC(void, mc::Block, isTransparent__FPC10BlockState);
    MC_VFUNC(void, mc::Block, setDestroyTime__Ff);
    MC_VFUNC(void, mc::Block, setIndestructible__Fv);
    MC_VFUNC(void, mc::Block, isIndestructible__Fv);
    MC_VFUNC(void, mc::Block, getDestroySpeed__FPC10BlockStateP5LevelRC8BlockPos);
    MC_VFUNC(void, mc::Block, setTicking__Fb);
    MC_VFUNC(void, mc::Block, disableMipmap__Fv);
    MC_VFUNC(void, mc::Block, setSemiTransparent__Fv);
    MC_VFUNC(void, mc::Block, isTicking__Fv);
    MC_VFUNC(void, mc::Block, isSlabBlock__Fv);
    MC_VFUNC(void, mc::Block, isWaterBlocking__CFv);
    MC_VFUNC(void, mc::Block, canContainLiquid__CFPC10BlockState);
    MC_VFUNC(void, mc::Block, isStrippable__Fv);
    MC_VFUNC(void, mc::Block, getStrippedBlock__FPC10BlockState);
    MC_VFUNC(void, mc::Block, liquidCanFlowIntoFromDirection__CFP11LevelSourceRC8BlockPosPC9Direction);
    MC_VFUNC(void, mc::Block, getShape__FPC10BlockStateP11LevelSourceRC8BlockPos);
    MC_VFUNC(void, mc::Block, getLightColor__FPC10BlockStateP11LevelSourceRC8BlockPosi);
    MC_VFUNC(void, mc::Block, shouldRenderFace__FPC10BlockStateP11LevelSourceRC8BlockPosPC9Direction);
    MC_VFUNC(void, mc::Block, getShapes__FPC10BlockStateP11LevelSourceRC8BlockPos);
    MC_VFUNC(void, mc::Block, isSolidFace__FP11LevelSourceRC8BlockPosPC9Direction);
    MC_VFUNC(void, mc::Block, getBlockFaceShape__FP11LevelSourcePC10BlockStateRC8BlockPosPC9Direction);
    MC_VFUNC(mc::AABB*, mc::Block, getOutlineAABB__FPC10BlockStateP5LevelRC8BlockPos, mc::BlockState const*, mc::Level*, mc::BlockPos const&);
    MC_VFUNC(void, mc::Block, addCollisionAABBs__FPC10BlockStateP5LevelRC8BlockPosPC4AABBPQ2_3std53vector__tm__39_P4AABBQ2_3std23allocator__tm__7_P4AABBQ2_5boost25shared_ptr__tm__8_6Entityb);
    MC_VFUNC(void, mc::Block, addCollisionAABB__FRC8BlockPosPC4AABBPQ2_3std53vector__tm__39_P4AABBQ2_3std23allocator__tm__7_P4AABBT2);
    MC_VFUNC(mc::AABB*, mc::Block, getClipAABB__FPC10BlockStateP11LevelSourceRC8BlockPos, mc::BlockState const*, mc::LevelSource*, mc::BlockPos const&);
    MC_VFUNC(void, mc::Block, isSolidRender__CFPC10BlockState);
    MC_VFUNC(void, mc::Block, mayPick__FPC10BlockStateb);
    MC_VFUNC(void, mc::Block, mayPick__Fv);
    MC_VFUNC(void, mc::Block, randomTick__FP5LevelRC8BlockPosPC10BlockStateP6Random);
    MC_VFUNC(void, mc::Block, tick__FP5LevelRC8BlockPosPC10BlockStateP6Random);
    MC_VFUNC(void, mc::Block, animateTick__FPC10BlockStateP5LevelRC8BlockPosP6Random);
    MC_VFUNC(void, mc::Block, destroy__FP5LevelRC8BlockPosPC10BlockState);
    MC_VFUNC(void, mc::Block, neighborChanged__FPC10BlockStateP5LevelRC8BlockPosP5BlockT3);
    MC_VFUNC(void, mc::Block, addLights__FP5LevelRC8BlockPos);
    MC_VFUNC(void, mc::Block, getTickDelay__FP5Level);
    MC_VFUNC(void, mc::Block, onPlace__FP5LevelRC8BlockPosPC10BlockState);
    MC_VFUNC(void, mc::Block, onRemove__FP5LevelRC8BlockPosPC10BlockState);
    MC_VFUNC(int, mc::Block, getResourceCount__FP6Random, mc::Random*);
    MC_VFUNC(mc::Item*, mc::Block, getResource__FPC10BlockStateP6Randomi, mc::BlockState const*, mc::Random*, int);
    MC_VFUNC(void, mc::Block, getDestroyProgress__FPC10BlockStateQ2_5boost25shared_ptr__tm__8_6PlayerP5LevelRC8BlockPos);
    MC_VFUNC(void, mc::Block, spawnResources__FP5LevelRC8BlockPosPC10BlockStatei, mc::Level*, mc::BlockPos const&, mc::BlockState const*, int);
    MC_VFUNC(void, mc::Block, spawnResources__FP5LevelRC8BlockPosPC10BlockStatefi, mc::Level*, mc::BlockPos const&, mc::BlockState const*, float, int);
    MC_VFUNC(void, mc::Block, popExperience__FP5LevelRC8BlockPosi);
    MC_VFUNC(void, mc::Block, getSpawnResourcesAuxValue__FPC10BlockState);
    MC_VFUNC(void, mc::Block, getExplosionResistance__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Block, clip__FPC10BlockStateP5LevelRC8BlockPosP4Vec3T4);
    MC_VFUNC(void, mc::Block, clip__FRC8BlockPosP4Vec3T2PC4AABB);
    MC_VFUNC(void, mc::Block, wasExploded__FP5LevelRC8BlockPosP9Explosion);
    MC_VFUNC(void, mc::Block, getRenderLayer__Fv);
    MC_VFUNC(void, mc::Block, mayPlace__FP5LevelRC8BlockPosPC9Direction);
    MC_VFUNC(void, mc::Block, mayPlace__FP5LevelRC8BlockPos);
    MC_VFUNC(void, mc::Block, mayPlaceOn__FP5LevelRC8BlockPosPC10BlockState);
    MC_VFUNC(void, mc::Block, TestUse__Fv);
    MC_VFUNC(void, mc::Block, TestUse__FP5LevelRC8BlockPosPC10BlockStateQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::Block, use__FP5LevelRC8BlockPosPC10BlockStateQ2_5boost25shared_ptr__tm__8_6PlayerQ2_15InteractionHand16EInteractionHandPC9DirectionfN27b);
    MC_VFUNC(void, mc::Block, stepOn__FP5LevelRC8BlockPosQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Block, getStateForPlacement__FP5LevelRC8BlockPosPC9DirectionfN24iQ2_5boost33shared_ptr__tm__15_12LivingEntity);
    MC_VFUNC(void, mc::Block, prepareRender__FP5LevelRC8BlockPos);
    MC_VFUNC(void, mc::Block, attack__FP5LevelRC8BlockPosQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::Block, handleEntityInside__FP5LevelRC8BlockPosQ2_5boost25shared_ptr__tm__8_6EntityP4Vec3);
    MC_VFUNC(void, mc::Block, getColor__CFv);
    MC_VFUNC(void, mc::Block, getColor__FPC10BlockState);
    MC_VFUNC(void, mc::Block, getColor__FP11LevelSourceRC8BlockPosi);
    MC_VFUNC(void, mc::Block, getColor__FP11LevelSourceRC8BlockPos);
    MC_VFUNC(void, mc::Block, getColor__FP11LevelSourceRC8BlockPosPC10BlockState);
    MC_VFUNC(void, mc::Block, getSignal__FPC10BlockStateP11LevelSourceRC8BlockPosPC9Direction);
    MC_VFUNC(void, mc::Block, isSignalSource__FPC10BlockState);
    MC_VFUNC(void, mc::Block, entityInside__FP5LevelRC8BlockPosPC10BlockStateRCQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Block, getDirectSignal__FPC10BlockStateP11LevelSourceRC8BlockPosPC9Direction);
    MC_VFUNC(void, mc::Block, waterSpreadCausesSpawn__Fv);
    MC_VFUNC(void, mc::Block, playerDestroy__FP5LevelQ2_5boost25shared_ptr__tm__8_6PlayerRC8BlockPosPC10BlockStateQ2_5boost32shared_ptr__tm__14_11BlockEntity35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Block, isSilkTouchable__Fv);
    MC_VFUNC(void, mc::Block, getSilkTouchItemInstance__FPC10BlockState, mc_boost::shared_ptr<mc::ItemInstance>&, mc::BlockState const*);
    MC_VFUNC(bool, mc::Block, canSurvive__FP5LevelRC8BlockPosPC10BlockState);
    MC_VFUNC(void, mc::Block, getResourceCountForLootBonus__FiP6Random);
    MC_VFUNC(void, mc::Block, setPlacedBy__FP5LevelRC8BlockPosPC10BlockStateQ2_5boost33shared_ptr__tm__15_12LivingEntity35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::Block, setNameAndDescriptionId__FiT1);
    MC_VFUNC(void, mc::Block, isPossibleToRespawnInThis__Fv);
    MC_VFUNC(void, mc::Block, getName__Fv);
    MC_VFUNC(void, mc::Block, getDescriptionId__Fi);
    MC_VFUNC(void, mc::Block, getUseDescriptionId__Fi);
    MC_VFUNC(void, mc::Block, triggerEvent__FPC10BlockStateP5LevelRC8BlockPosiT4);
    MC_VFUNC(void, mc::Block, isCollectStatistics__Fv);
    MC_VFUNC(void, mc::Block, shouldBlockTick__FP5LevelRC8BlockPosPC10BlockState);
    MC_VFUNC(void, mc::Block, setNotCollectStatistics__Fv);
    MC_VFUNC(mc::PushReaction, mc::Block, getPistonPushReaction__FPC10BlockState);
    MC_VFUNC(void, mc::Block, getShadeBrightness__FPC10BlockState);
    MC_VFUNC(void, mc::Block, fallOn__FP5LevelRC8BlockPosQ2_5boost25shared_ptr__tm__8_6Entityf);
    MC_VFUNC(void, mc::Block, updateEntityAfterFallOn__FP5LevelQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::Block, getCloneItemInstance__FP5LevelRC8BlockPosPC10BlockState);
    MC_VFUNC(void, mc::Block, playerWillDestroy__FP5LevelRC8BlockPosPC10BlockStateQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::Block, handleRain__FP5LevelRC8BlockPos);
    MC_VFUNC(void, mc::Block, canInstantlyTick__Fv);
    MC_VFUNC(void, mc::Block, dropFromExplosion__FP9Explosion);
    MC_VFUNC(void, mc::Block, isMatching__FP5Block);
    MC_VFUNC(void, mc::Block, hasAnalogOutputSignal__FPC10BlockState);
    MC_VFUNC(void, mc::Block, getAnalogOutputSignal__FPC10BlockStateP5LevelRC8BlockPos);
    MC_VFUNC(void, mc::Block, setIconName__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w);
    MC_VFUNC(void, mc::Block, getIconName__Fv);
    MC_VFUNC(void, mc::Block, registerIcons__FP12IconRegister);
    MC_VFUNC(void, mc::Block, getTileItemIconName__Fv);
    MC_VFUNC(void, mc::Block, getIconTexture__FPC9DirectionPC10BlockState);
    MC_VFUNC(void, mc::Block, getTexture__FP11LevelSourceRC8BlockPosPC9DirectionPC10BlockState);
    MC_VFUNC(void, mc::Block, getTexture__FPC9DirectionPC10BlockState);
    MC_VFUNC(void, mc::Block, getTexture__FPC9Direction);
    MC_VFUNC(void, mc::Block, getInventoryRenderState__FPC10BlockState);
    MC_VFUNC(void, mc::Block, createBlockStateDefinition__Fv);
    MC_VFUNC(mc::BlockStateDefinition*, mc::Block, getBlockStateDefinition__Fv);
    MC_VFUNC(void, mc::Block, getOffsetType__Fv);
    MC_VFUNC(void, mc::Block, getOffset__FPC10BlockStateP11LevelSourceRC8BlockPos);
    MC_VFUNC(void, mc::Block, getSoundType__Fv);
    MC_VFUNC(void, mc::Block, toString__Fv);
    MC_VFUNC(void, mc::Block, appendHoverText__F35not_null_ptr__tm__15_12ItemInstanceQ2_5boost25shared_ptr__tm__8_6PlayerPQ2_3std66vector__tm__52_10HtmlStringQ2_3std30allocator__tm__13_10HtmlStringb);
    MC_VFUNC(bool, mc::Block, isLiquidBlock__Fv);
};

struct VTable_Block : public mc_ghs::VTable, public VTable_Block_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class Block
{
public:
    class ThreadStorage
    {
    public:
        static ThreadStorage *__ct(ThreadStorage *ptr)
        {
            return ((ThreadStorage*(*)(ThreadStorage*))0x020C9284)(ptr);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(ThreadStorage*,bool))0x020C9380)(this, disposing);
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
    unsigned int blockId;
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
    SoundType *soundType;
    unsigned int field_0x60;
    Material *material;
    unsigned int field_0x68;
    unsigned int field_0x6C;
    unsigned int field_0x70;
    unsigned int field_0x74;
    unsigned int field_0x78;
    unsigned int field_0x7C;
    unsigned int field_0x80;
    unsigned int field_0x84;
    unsigned int field_0x88;
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_Block *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_Block*>(vtable);
    }

    static Block *byId(int id)
    {
        return ((Block*(*)(int))0x02019F40)(id);
    }
    bool isTopSolidBlocking(BlockState const *arg1)
    {
        return ((bool(*)(Block*,BlockState const*))0x02019F90)(this, arg1);
    }
    void getLightEmission(BlockState const *arg1)
    {
        ((void(*)(Block*,BlockState const*))0x020B16CC)(this, arg1);
    }
    void ParticlesSurviveWithin()
    {
        ((void(*)(Block*))0x020B16D4)(this);
    }
    bool shouldBlockTick(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        return ((bool(*)(Block*,Level*,BlockPos const&,BlockState const*))0x020B16DC)(this, arg1, arg2, arg3);
    }
    bool isLiquidBlock()
    {
        return ((bool(*)(Block*))0x020B16E4)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Block*,bool))0x020BD410)(this, disposing);
    }
    static void CreateNewThreadStorage()
    {
        ((void(*)())0x020C9318)();
    }
    static void ReleaseThreadStorage()
    {
        ((void(*)())0x020C93E8)();
    }
    void setBaseItemTypeAndMaterial(int arg1, int arg2)
    {
        ((void(*)(Block*,int,int))0x020C9430)(this, arg1, arg2);
    }
    void setDestroyTime(float arg1)
    {
        ((void(*)(Block*,float))0x020C943C)(this, arg1);
    }
    void calculateIsWaterBlocking()
    {
        ((void(*)(Block*))0x020C9460)(this);
    }
    void setThickness(float arg1)
    {
        ((void(*)(Block*,float))0x020C94F0)(this, arg1);
    }
    void _init(Material *arg1, MaterialColor const *arg2)
    {
        ((void(*)(Block*,Material*,MaterialColor const*))0x020C9538)(this, arg1, arg2);
    }
    static Block *__ct(Block *ptr, Material *arg2)
    {
        return ((Block*(*)(Block*,Material*))0x020C9644)(ptr, arg2);
    }
    void registerDefaultState(BlockState const *arg1)
    {
        ((void(*)(Block*,BlockState const*))0x020C96EC)(this, arg1);
    }
    BlockState *defaultBlockState()
    {
        return ((BlockState*(*)(Block*))0x020C9700)(this);
    }
    void DerivedInit()
    {
        ((void(*)(Block*))0x020C9708)(this);
    }
    void setIconName(const mstd::wstring &arg1)
    {
        ((void(*)(Block*,const mstd::wstring&))0x020C9840)(this, arg1);
    }
    void setSoundType(SoundType const *arg1)
    {
        ((void(*)(Block*,SoundType const*))0x020C9888)(this, arg1);
    }
    static Block *__ct(Block *ptr, Material *arg2, MaterialColor const *arg3)
    {
        return ((Block*(*)(Block*,Material*,MaterialColor const*))0x020C9890)(ptr, arg2, arg3);
    }
    static void registerBlock(int arg1, ResourceLocation const &arg2, Block *arg3)
    {
        ((void(*)(int,ResourceLocation const&,Block*))0x020C99EC)(arg1, arg2, arg3);
    }
    void setNameAndDescriptionId(int arg1, int arg2)
    {
        ((void(*)(Block*,int,int))0x020C9A84)(this, arg1, arg2);
    }
    static void registerBlock(int arg1, const mstd::wstring &arg2, Block *arg3)
    {
        ((void(*)(int,const mstd::wstring&,Block*))0x020C9A90)(arg1, arg2, arg3);
    }
    void setIndestructible()
    {
        ((void(*)(Block*))0x020C9B58)(this);
    }
    void sendBlockData(unsigned char arg1)
    {
        ((void(*)(Block*,unsigned char))0x020C9B9C)(this, arg1);
    }
    void setLightBlock(int arg1)
    {
        ((void(*)(Block*,int))0x020C9BA4)(this, arg1);
    }
    void setTicking(bool arg1)
    {
        ((void(*)(Block*,bool))0x020C9C34)(this, arg1);
    }
    static void staticCtor()
    {
        ((void(*)())0x020CA378)();
    }
    static int getId(Block *arg1)
    {
        return ((int(*)(Block*))0x020E6100)(arg1);
    }
    int getId()
    {
        return getId(this);
    }
    static void getElementId(Block *arg1)
    {
        ((void(*)(Block*))0x020E611C)(arg1);
    }
    static void getElementId(BlockState const *arg1)
    {
        ((void(*)(BlockState const*))0x020E6158)(arg1);
    }
    static void getIdWithData(BlockState const *arg1)
    {
        ((void(*)(BlockState const*))0x020E61E4)(arg1);
    }
    static void existsWithId(int arg1)
    {
        ((void(*)(int))0x020E62BC)(arg1);
    }
    static void getStateByElementId(unsigned short arg1)
    {
        ((void(*)(unsigned short))0x020E62D8)(arg1);
    }
    static void stateByIdWithData(int arg1)
    {
        ((void(*)(int))0x020E62F4)(arg1);
    }
    static Block *byItem(Item *item)
    {
        return ((Block*(*)(Item*))0x020E634C)(item);
    }
    static Block *byString(const mstd::wstring &arg1)
    {
        return ((Block*(*)(const mstd::wstring&))0x020E63C8)(arg1);
    }
    bool canProvideSupport(BlockState const *arg1, Direction const *arg2, MC_UNDEFINED_TYPE(EBlockSupportType) arg3)
    {
        return ((bool(*)(Block*,BlockState const*,Direction const*,MC_UNDEFINED_TYPE(EBlockSupportType)))0x020E65D8)(this, arg1, arg2, arg3);
    }
    bool isValidSpawn(BlockState const *arg1, mc_boost::shared_ptr<Entity> arg2)
    {
        return ((bool(*)(Block*,BlockState const*,mc_boost::shared_ptr<Entity>))0x020E685C)(this, arg1, arg2);
    }
    void GetInteractTooltip(BlockTooltipDataHolder const &arg1)
    {
        ((void(*)(Block*,BlockTooltipDataHolder const&))0x020E6864)(this, arg1);
    }
    void GetHitTooltip(BlockTooltipDataHolder const &arg1)
    {
        ((void(*)(Block*,BlockTooltipDataHolder const&))0x020E6F0C)(this, arg1);
    }
    void getMapColor(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        ((void(*)(Block*,BlockState const*,LevelSource*,BlockPos const&))0x020E7014)(this, arg1, arg2, arg3);
    }
    void getBlockState(int arg1)
    {
        ((void(*)(Block*,int))0x020E701C)(this, arg1);
    }
    void convertBlockStateToLegacyData(BlockState const *arg1)
    {
        ((void(*)(Block*,BlockState const*))0x020E702C)(this, arg1);
    }
    void setPropertyValueFromString(BlockState const *arg1, Property const *arg2, const mstd::wstring &arg3)
    {
        ((void(*)(Block*,BlockState const*,Property const*,const mstd::wstring&))0x020E7060)(this, arg1, arg2, arg3);
    }
    void fillVirtualBlockStateProperties(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        ((void(*)(Block*,BlockState const*,LevelSource*,BlockPos const&))0x020E70FC)(this, arg1, arg2, arg3);
    }
    void rotate(BlockState const *arg1, Rotation *arg2)
    {
        ((void(*)(Block*,BlockState const*,Rotation*))0x020E7104)(this, arg1, arg2);
    }
    void mirror(BlockState const *arg1, Mirror *arg2)
    {
        ((void(*)(Block*,BlockState const*,Mirror*))0x020E710C)(this, arg1, arg2);
    }
    void ClearDerivedInit()
    {
        ((void(*)(Block*))0x020E7168)(this);
    }
    void setLightEmission(float arg1)
    {
        ((void(*)(Block*,float))0x020E71C8)(this, arg1);
    }
    void setExplodeable(float arg1)
    {
        ((void(*)(Block*,float))0x020E71F4)(this, arg1);
    }
    static bool isExceptionBlockForAttaching(Block *arg1)
    {
        return ((bool(*)(Block*))0x020E7208)(arg1);
    }
    static bool isExceptionBlockForAttachingPlusPiston(Block *arg1)
    {
        return ((bool(*)(Block*))0x020E7304)(arg1);
    }
    static bool isExceptionForPistonAttaching(Block *arg1)
    {
        return ((bool(*)(Block*))0x020E7314)(arg1);
    }
    static bool isExceptionForTopSolidBlocking(Block *arg1)
    {
        return ((bool(*)(Block*))0x020E7354)(arg1);
    }
    bool isSolidBlockingCube(BlockState const *arg1)
    {
        return ((bool(*)(Block*,BlockState const*))0x020E73B4)(this, arg1);
    }
    bool isSolidBlockingCubeAndNotSignalSource(BlockState const *arg1)
    {
        return ((bool(*)(Block*,BlockState const*))0x020E7428)(this, arg1);
    }
    bool isViewBlocking(BlockState const *arg1)
    {
        return ((bool(*)(Block*,BlockState const*))0x020E74B8)(this, arg1);
    }
    bool isCubeShaped(BlockState const *arg1)
    {
        return ((bool(*)(Block*,BlockState const*))0x020E753C)(this, arg1);
    }
    bool hasCustomBreakingProgress(BlockState const *arg1)
    {
        return ((bool(*)(Block*,BlockState const*))0x020E7544)(this, arg1);
    }
    bool isPathfindable(LevelSource *arg1, BlockPos const &arg2)
    {
        return ((bool(*)(Block*,LevelSource*,BlockPos const&))0x020E754C)(this, arg1, arg2);
    }
    void getRenderShape(BlockState const *arg1)
    {
        ((void(*)(Block*,BlockState const*))0x020E7584)(this, arg1);
    }
    bool hasInHandRenderOffset()
    {
        return ((bool(*)(Block*))0x020E758C)(this);
    }
    void mayReplaceWithPlace(LevelSource *arg1, BlockPos const &arg2)
    {
        ((void(*)(Block*,LevelSource*,BlockPos const&))0x020E7594)(this, arg1, arg2);
    }
    void getBaseItemType()
    {
        ((void(*)(Block*))0x020E759C)(this);
    }
    bool isTransparent(BlockState const *arg1)
    {
        return ((bool(*)(Block*,BlockState const*))0x020E75A4)(this, arg1);
    }
    bool isIndestructible()
    {
        return ((bool(*)(Block*))0x020E75AC)(this);
    }
    void getDestroySpeed(BlockState const *arg1, Level *arg2, BlockPos const &arg3)
    {
        ((void(*)(Block*,BlockState const*,Level*,BlockPos const&))0x020E75C8)(this, arg1, arg2, arg3);
    }
    void disableMipmap()
    {
        ((void(*)(Block*))0x020E75D0)(this);
    }
    void setSemiTransparent()
    {
        ((void(*)(Block*))0x020E75DC)(this);
    }
    bool isTicking()
    {
        return ((bool(*)(Block*))0x020E75E8)(this);
    }
    bool isSlabBlock()
    {
        return ((bool(*)(Block*))0x020E75F0)(this);
    }
    bool isWaterBlocking()
    {
        return ((bool(*)(Block*))0x020E75F8)(this);
    }
    bool canContainLiquid(BlockState const *arg1)
    {
        return ((bool(*)(Block*,BlockState const*))0x020E7600)(this, arg1);
    }
    bool isStrippable()
    {
        return ((bool(*)(Block*))0x020E7638)(this);
    }
    void getStrippedBlock(BlockState const *arg1)
    {
        ((void(*)(Block*,BlockState const*))0x020E7640)(this, arg1);
    }
    void liquidCanFlowIntoFromDirection(LevelSource *arg1, BlockPos const &arg2, Direction const *arg3)
    {
        ((void(*)(Block*,LevelSource*,BlockPos const&,Direction const*))0x020E7648)(this, arg1, arg2, arg3);
    }
    void getShape(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        ((void(*)(Block*,BlockState const*,LevelSource*,BlockPos const&))0x020E7650)(this, arg1, arg2, arg3);
    }
    void getLightColor(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3, int arg4)
    {
        ((void(*)(Block*,BlockState const*,LevelSource*,BlockPos const&,int))0x020E765C)(this, arg1, arg2, arg3, arg4);
    }
    void neighbourVisibleThroughShape(AABB const *arg1, LevelSource *arg2, BlockPos const &arg3, Direction const *arg4)
    {
        ((void(*)(Block*,AABB const*,LevelSource*,BlockPos const&,Direction const*))0x020E77DC)(this, arg1, arg2, arg3, arg4);
    }
    void neighbourVisibleThroughShapes(arrayWithLength<AABB const*> const *arg1, LevelSource *arg2, BlockPos const &arg3, Direction const *arg4)
    {
        ((void(*)(Block*,arrayWithLength<AABB const*> const*,LevelSource*,BlockPos const&,Direction const*))0x020E7910)(this, arg1, arg2, arg3, arg4);
    }
    bool shouldRenderFace(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3, Direction const *arg4)
    {
        return ((bool(*)(Block*,BlockState const*,LevelSource*,BlockPos const&,Direction const*))0x020E79D0)(this, arg1, arg2, arg3, arg4);
    }
    void getShapes(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        ((void(*)(Block*,BlockState const*,LevelSource*,BlockPos const&))0x020E7AB8)(this, arg1, arg2, arg3);
    }
    bool isSolidFace(LevelSource *arg1, BlockPos const &arg2, Direction const *arg3)
    {
        return ((bool(*)(Block*,LevelSource*,BlockPos const&,Direction const*))0x020E7B40)(this, arg1, arg2, arg3);
    }
    void getBlockFaceShape(LevelSource *arg1, BlockState const *arg2, BlockPos const &arg3, Direction const *arg4)
    {
        ((void(*)(Block*,LevelSource*,BlockState const*,BlockPos const&,Direction const*))0x020E7B94)(this, arg1, arg2, arg3, arg4);
    }
    void getOutlineAABB(BlockState const *arg1, Level *arg2, BlockPos const &arg3)
    {
        ((void(*)(Block*,BlockState const*,Level*,BlockPos const&))0x020E7B9C)(this, arg1, arg2, arg3);
    }
    void addCollisionAABBs(BlockState const *arg1, Level *arg2, BlockPos const &arg3, AABB const *arg4, mstd::vector<AABB*> *arg5, mc_boost::shared_ptr<Entity> arg6, bool arg7)
    {
        ((void(*)(Block*,BlockState const*,Level*,BlockPos const&,AABB const*,mstd::vector<AABB*>*,mc_boost::shared_ptr<Entity>,bool))0x020E7BF4)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void addCollisionAABB(BlockPos const &arg1, AABB const *arg2, mstd::vector<AABB*> *arg3, AABB const *arg4)
    {
        ((void(*)(Block*,BlockPos const&,AABB const*,mstd::vector<AABB*>*,AABB const*))0x020E8260)(this, arg1, arg2, arg3, arg4);
    }
    void getClipAABB(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        ((void(*)(Block*,BlockState const*,LevelSource*,BlockPos const&))0x020E8300)(this, arg1, arg2, arg3);
    }
    bool isSolidRender(BlockState const *arg1)
    {
        return ((bool(*)(Block*,BlockState const*))0x020E831C)(this, arg1);
    }
    void mayPick(BlockState const *arg1, bool arg2)
    {
        ((void(*)(Block*,BlockState const*,bool))0x020E8324)(this, arg1, arg2);
    }
    void mayPick()
    {
        ((void(*)(Block*))0x020E8334)(this);
    }
    void randomTick(Level *arg1, BlockPos const &arg2, BlockState const *arg3, Random *arg4)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*,Random*))0x020E833C)(this, arg1, arg2, arg3, arg4);
    }
    void tick(Level *arg1, BlockPos const &arg2, BlockState const *arg3, Random *arg4)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*,Random*))0x020E834C)(this, arg1, arg2, arg3, arg4);
    }
    void animateTick(BlockState const *arg1, Level *arg2, BlockPos const &arg3, Random *arg4)
    {
        ((void(*)(Block*,BlockState const*,Level*,BlockPos const&,Random*))0x020E8350)(this, arg1, arg2, arg3, arg4);
    }
    void destroy(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*))0x020E8354)(this, arg1, arg2, arg3);
    }
    void neighborChanged(BlockState const *arg1, Level *arg2, BlockPos const &arg3, Block *arg4, BlockPos const &arg5)
    {
        ((void(*)(Block*,BlockState const*,Level*,BlockPos const&,Block*,BlockPos const&))0x020E8358)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void addLights(Level *arg1, BlockPos const &arg2)
    {
        ((void(*)(Block*,Level*,BlockPos const&))0x020E835C)(this, arg1, arg2);
    }
    void getTickDelay(Level *arg1)
    {
        ((void(*)(Block*,Level*))0x020E8360)(this, arg1);
    }
    void onPlace(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*))0x020E8368)(this, arg1, arg2, arg3);
    }
    void onRemove(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*))0x020E836C)(this, arg1, arg2, arg3);
    }
    int getResourceCount(Random *arg1)
    {
        return ((int(*)(Block*,Random*))0x020E8370)(this, arg1);
    }
    Item *getResource(BlockState const *arg1, Random *arg2, int arg3)
    {
        return ((Item*(*)(Block*,BlockState const*,Random*,int))0x020E8378)(this, arg1, arg2, arg3);
    }
    void getDestroyProgress(BlockState const *arg1, mc_boost::shared_ptr<Player> arg2, Level *arg3, BlockPos const &arg4)
    {
        ((void(*)(Block*,BlockState const*,mc_boost::shared_ptr<Player>,Level*,BlockPos const&))0x020E8388)(this, arg1, arg2, arg3, arg4);
    }
    void spawnResources(Level *arg1, BlockPos const &arg2, BlockState const *arg3, int arg4)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*,int))0x020E8540)(this, arg1, arg2, arg3, arg4);
    }
    static void popResource(Level *arg1, BlockPos const &arg2, mc_boost::shared_ptr<ItemInstance> arg3)
    {
        ((void(*)(Level*,BlockPos const&,mc_boost::shared_ptr<ItemInstance>))0x020E8558)(arg1, arg2, arg3);
    }
    void spawnResources(Level *arg1, BlockPos const &arg2, BlockState const *arg3, float arg4, int arg5)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*,float,int))0x020E8C44)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void popExperience(Level *arg1, BlockPos const &arg2, int arg3)
    {
        ((void(*)(Block*,Level*,BlockPos const&,int))0x020E90AC)(this, arg1, arg2, arg3);
    }
    void getSpawnResourcesAuxValue(BlockState const *arg1)
    {
        ((void(*)(Block*,BlockState const*))0x020E9634)(this, arg1);
    }
    void getExplosionResistance(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Block*,mc_boost::shared_ptr<Entity>))0x020E963C)(this, arg1);
    }
    void clip(BlockState const *arg1, Level *arg2, BlockPos const &arg3, Vec3 *arg4, Vec3 *arg5)
    {
        ((void(*)(Block*,BlockState const*,Level*,BlockPos const&,Vec3*,Vec3*))0x020E9650)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void clip(BlockPos const &arg1, Vec3 *arg2, Vec3 *arg3, AABB const *arg4)
    {
        ((void(*)(Block*,BlockPos const&,Vec3*,Vec3*,AABB const*))0x020E96C4)(this, arg1, arg2, arg3, arg4);
    }
    void wasExploded(Level *arg1, BlockPos const &arg2, Explosion *arg3)
    {
        ((void(*)(Block*,Level*,BlockPos const&,Explosion*))0x020E9940)(this, arg1, arg2, arg3);
    }
    void getRenderLayer()
    {
        ((void(*)(Block*))0x020E9E14)(this);
    }
    void mayPlace(Level *arg1, BlockPos const &arg2, Direction const *arg3)
    {
        ((void(*)(Block*,Level*,BlockPos const&,Direction const*))0x020E9E1C)(this, arg1, arg2, arg3);
    }
    void mayPlace(Level *arg1, BlockPos const &arg2)
    {
        ((void(*)(Block*,Level*,BlockPos const&))0x020E9E2C)(this, arg1, arg2);
    }
    void mayPlaceOn(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*))0x020E9E84)(this, arg1, arg2, arg3);
    }
    void TestUse()
    {
        ((void(*)(Block*))0x020E9E8C)(this);
    }
    void TestUse(Level *arg1, BlockPos const &arg2, BlockState const *arg3, mc_boost::shared_ptr<Player> arg4)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*,mc_boost::shared_ptr<Player>))0x020E9E94)(this, arg1, arg2, arg3, arg4);
    }
    void use(Level *arg1, BlockPos const &arg2, BlockState const *arg3, mc_boost::shared_ptr<Player> arg4, InteractionHand::EInteractionHand arg5, Direction const *arg6, float arg7, float arg8, float arg9, bool arg10)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*,mc_boost::shared_ptr<Player>,InteractionHand::EInteractionHand,Direction const*,float,float,float,bool))0x020E9E9C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10);
    }
    void stepOn(Level *arg1, BlockPos const &arg2, mc_boost::shared_ptr<Entity> arg3)
    {
        ((void(*)(Block*,Level*,BlockPos const&,mc_boost::shared_ptr<Entity>))0x020E9EA4)(this, arg1, arg2, arg3);
    }
    void getStateForPlacement(Level *arg1, BlockPos const &arg2, Direction const *arg3, float arg4, float arg5, float arg6, int arg7, mc_boost::shared_ptr<LivingEntity> arg8)
    {
        ((void(*)(Block*,Level*,BlockPos const&,Direction const*,float,float,float,int,mc_boost::shared_ptr<LivingEntity>))0x020E9EA8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void prepareRender(Level *arg1, BlockPos const &arg2)
    {
        ((void(*)(Block*,Level*,BlockPos const&))0x020E9EBC)(this, arg1, arg2);
    }
    void attack(Level *arg1, BlockPos const &arg2, mc_boost::shared_ptr<Player> arg3)
    {
        ((void(*)(Block*,Level*,BlockPos const&,mc_boost::shared_ptr<Player>))0x020E9EC0)(this, arg1, arg2, arg3);
    }
    void handleEntityInside(Level *arg1, BlockPos const &arg2, mc_boost::shared_ptr<Entity> arg3, Vec3 *arg4)
    {
        ((void(*)(Block*,Level*,BlockPos const&,mc_boost::shared_ptr<Entity>,Vec3*))0x020E9EC4)(this, arg1, arg2, arg3, arg4);
    }
    void getColor()
    {
        ((void(*)(Block*))0x020E9ECC)(this);
    }
    void getColor(BlockState const *arg1)
    {
        ((void(*)(Block*,BlockState const*))0x020E9ED8)(this, arg1);
    }
    void getColor(LevelSource *arg1, BlockPos const &arg2, int arg3)
    {
        ((void(*)(Block*,LevelSource*,BlockPos const&,int))0x020E9EE4)(this, arg1, arg2, arg3);
    }
    void getColor(LevelSource *arg1, BlockPos const &arg2)
    {
        ((void(*)(Block*,LevelSource*,BlockPos const&))0x020E9EF0)(this, arg1, arg2);
    }
    void getColor(LevelSource *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        ((void(*)(Block*,LevelSource*,BlockPos const&,BlockState const*))0x020E9F04)(this, arg1, arg2, arg3);
    }
    void getSignal(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3, Direction const *arg4)
    {
        ((void(*)(Block*,BlockState const*,LevelSource*,BlockPos const&,Direction const*))0x020E9F10)(this, arg1, arg2, arg3, arg4);
    }
    bool isSignalSource(BlockState const *arg1)
    {
        return ((bool(*)(Block*,BlockState const*))0x020E9F1C)(this, arg1);
    }
    void entityInside(Level *arg1, BlockPos const &arg2, BlockState const *arg3, mc_boost::shared_ptr<Entity> const &arg4)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*,mc_boost::shared_ptr<Entity> const&))0x020E9F24)(this, arg1, arg2, arg3, arg4);
    }
    void getDirectSignal(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3, Direction const *arg4)
    {
        ((void(*)(Block*,BlockState const*,LevelSource*,BlockPos const&,Direction const*))0x020E9F28)(this, arg1, arg2, arg3, arg4);
    }
    void waterSpreadCausesSpawn()
    {
        ((void(*)(Block*))0x020E9F34)(this);
    }
    void playerDestroy(Level *arg1, mc_boost::shared_ptr<Player> arg2, BlockPos const &arg3, BlockState const *arg4, mc_boost::shared_ptr<BlockEntity> arg5, mc_boost::shared_ptr<ItemInstance> arg6)
    {
        ((void(*)(Block*,Level*,mc_boost::shared_ptr<Player>,BlockPos const&,BlockState const*,mc_boost::shared_ptr<BlockEntity>,mc_boost::shared_ptr<ItemInstance>))0x020E9F3C)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    bool isSilkTouchable()
    {
        return ((bool(*)(Block*))0x020EA728)(this);
    }
    void getSilkTouchItemInstance(BlockState const *arg1)
    {
        ((void(*)(Block*,BlockState const*))0x020EA798)(this, arg1);
    }
    bool canSurvive(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        return ((bool(*)(Block*,Level*,BlockPos const&,BlockState const*))0x020EAB28)(this, arg1, arg2, arg3);
    }
    void getResourceCountForLootBonus(int arg1, Random *arg2)
    {
        ((void(*)(Block*,int,Random*))0x020EAB30)(this, arg1, arg2);
    }
    void setPlacedBy(Level *arg1, BlockPos const &arg2, BlockState const *arg3, mc_boost::shared_ptr<LivingEntity> arg4, mc_boost::shared_ptr<ItemInstance> arg5)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*,mc_boost::shared_ptr<LivingEntity>,mc_boost::shared_ptr<ItemInstance>))0x020EAB44)(this, arg1, arg2, arg3, arg4, arg5);
    }
    bool isPossibleToRespawnInThis()
    {
        return ((bool(*)(Block*))0x020EAB48)(this);
    }
    void getName(const mstd::wstring &name)
    {
        ((void(*)(Block*,const mstd::wstring&))0x020EABBC)(this, name);
    }
    void getDescriptionId(int arg1)
    {
        ((void(*)(Block*,int))0x020EAC54)(this, arg1);
    }
    void getUseDescriptionId(int arg1)
    {
        ((void(*)(Block*,int))0x020EAC5C)(this, arg1);
    }
    void triggerEvent(BlockState const *arg1, Level *arg2, BlockPos const &arg3, int arg4, int arg5)
    {
        ((void(*)(Block*,BlockState const*,Level*,BlockPos const&,int,int))0x020EAC64)(this, arg1, arg2, arg3, arg4, arg5);
    }
    bool isCollectStatistics()
    {
        return ((bool(*)(Block*))0x020EAC6C)(this);
    }
    void setNotCollectStatistics()
    {
        ((void(*)(Block*))0x020EAC74)(this);
    }
    PushReaction getPistonPushReaction(BlockState const *arg1)
    {
        return ((PushReaction(*)(Block*,BlockState const*))0x020EAC80)(this, arg1);
    }
    void getShadeBrightness(BlockState const *arg1)
    {
        ((void(*)(Block*,BlockState const*))0x020EAC94)(this, arg1);
    }
    void fallOn(Level *arg1, BlockPos const &arg2, mc_boost::shared_ptr<Entity> arg3, float arg4)
    {
        ((void(*)(Block*,Level*,BlockPos const&,mc_boost::shared_ptr<Entity>,float))0x020EACEC)(this, arg1, arg2, arg3, arg4);
    }
    void updateEntityAfterFallOn(Level *arg1, mc_boost::shared_ptr<Entity> arg2)
    {
        ((void(*)(Block*,Level*,mc_boost::shared_ptr<Entity>))0x020EAD88)(this, arg1, arg2);
    }
    void getCloneItemInstance(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*))0x020EADF8)(this, arg1, arg2, arg3);
    }
    void playerWillDestroy(Level *arg1, BlockPos const &arg2, BlockState const *arg3, mc_boost::shared_ptr<Player> arg4)
    {
        ((void(*)(Block*,Level*,BlockPos const&,BlockState const*,mc_boost::shared_ptr<Player>))0x020EB168)(this, arg1, arg2, arg3, arg4);
    }
    void handleRain(Level *arg1, BlockPos const &arg2)
    {
        ((void(*)(Block*,Level*,BlockPos const&))0x020EB170)(this, arg1, arg2);
    }
    bool canInstantlyTick()
    {
        return ((bool(*)(Block*))0x020EB174)(this);
    }
    void dropFromExplosion(Explosion *arg1)
    {
        ((void(*)(Block*,Explosion*))0x020EB17C)(this, arg1);
    }
    bool isMatching(Block *arg1)
    {
        return ((bool(*)(Block*,Block*))0x020EB184)(this, arg1);
    }
    static bool isMatching(Block *arg1, Block *arg2)
    {
        return ((bool(*)(Block*,Block*))0x020EB194)(arg1, arg2);
    }
    bool hasAnalogOutputSignal(BlockState const *arg1)
    {
        return ((bool(*)(Block*,BlockState const*))0x020EB1CC)(this, arg1);
    }
    void getAnalogOutputSignal(BlockState const *arg1, Level *arg2, BlockPos const &arg3)
    {
        ((void(*)(Block*,BlockState const*,Level*,BlockPos const&))0x020EB1D4)(this, arg1, arg2, arg3);
    }
    void getIconName()
    {
        ((void(*)(Block*))0x020EB61C)(this);
    }
    void registerIcons(IconRegister *arg1)
    {
        ((void(*)(Block*,IconRegister*))0x020EB9BC)(this, arg1);
    }
    void getTileItemIconName()
    {
        ((void(*)(Block*))0x020EBA48)(this);
    }
    void getIconTexture(Direction const *arg1, BlockState const *arg2)
    {
        ((void(*)(Block*,Direction const*,BlockState const*))0x020EBAE0)(this, arg1, arg2);
    }
    void getTexture(LevelSource *arg1, BlockPos const &arg2, Direction const *arg3, BlockState const *arg4)
    {
        ((void(*)(Block*,LevelSource*,BlockPos const&,Direction const*,BlockState const*))0x020EBAF0)(this, arg1, arg2, arg3, arg4);
    }
    void getTexture(Direction const *arg1, BlockState const *arg2)
    {
        ((void(*)(Block*,Direction const*,BlockState const*))0x020EBD3C)(this, arg1, arg2);
    }
    void getTexture(Direction const *arg1)
    {
        ((void(*)(Block*,Direction const*))0x020EBD44)(this, arg1);
    }
    void getFaceFlagsFast(LevelSource *arg1, BlockPos const &arg2)
    {
        ((void(*)(Block*,LevelSource*,BlockPos const&))0x020EBDAC)(this, arg1, arg2);
    }
    void getFaceFlags(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3, bool arg4)
    {
        ((void(*)(Block*,BlockState const*,LevelSource*,BlockPos const&,bool))0x020EC060)(this, arg1, arg2, arg3, arg4);
    }
    void getInventoryRenderState(BlockState const *arg1)
    {
        ((void(*)(Block*,BlockState const*))0x020EC264)(this, arg1);
    }
    void createBlockStateDefinition()
    {
        ((void(*)(Block*))0x020EC69C)(this);
    }
    BlockStateDefinition *getBlockStateDefinition()
    {
        return ((BlockStateDefinition*(*)(Block*))0x020EC6B4)(this);
    }
    void getOffsetType()
    {
        ((void(*)(Block*))0x020EC6BC)(this);
    }
    void getOffset(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        ((void(*)(Block*,BlockState const*,LevelSource*,BlockPos const&))0x020EC6C4)(this, arg1, arg2, arg3);
    }
    void getSoundType()
    {
        ((void(*)(Block*))0x020EC924)(this);
    }
    void toString()
    {
        ((void(*)(Block*))0x020EC92C)(this);
    }
    void appendHoverText(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<Player> arg2, mstd::vector<HtmlString> *arg3, bool arg4)
    {
        ((void(*)(Block*,mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<Player>,mstd::vector<HtmlString>*,bool))0x020ECB08)(this, arg1, arg2, arg3, arg4);
    }
    void instanceof(MC_UNDEFINED_TYPE(EBlockType) arg1)
    {
        ((void(*)(Block*,MC_UNDEFINED_TYPE(EBlockType)))0x020ECB0C)(this, arg1);
    }

    void invoke_isTopSolidBlocking() { getVTable()->isTopSolidBlocking__FPC10BlockState(this); }
    void invoke_canProvideSupport() { getVTable()->canProvideSupport__FPC10BlockStatePC9Direction17EBlockSupportType(this); }
    void invoke_isValidSpawn() { getVTable()->isValidSpawn__FPC10BlockStateQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_getLightEmission() { getVTable()->getLightEmission__FPC10BlockState(this); }
    void invoke_ParticlesSurviveWithin() { getVTable()->ParticlesSurviveWithin__Fv(this); }
    void invoke_GetInteractTooltip() { getVTable()->GetInteractTooltip__FRC22BlockTooltipDataHolder(this); }
    void invoke_GetHitTooltip() { getVTable()->GetHitTooltip__FRC22BlockTooltipDataHolder(this); }
    MaterialColor *invoke_getMapColor(const BlockState *arg1, LevelSource *arg2, const BlockPos &arg3) { return getVTable()->getMapColor__FPC10BlockStateP11LevelSourceRC8BlockPos(this, arg1, arg2, arg3); }
    BlockState *invoke_getBlockState(int arg1) { return getVTable()->getBlockState__Fi(this, arg1); }
    int invoke_convertBlockStateToLegacyData(BlockState const *arg1) { return getVTable()->convertBlockStateToLegacyData__FPC10BlockState(this, arg1); }
    void invoke_setPropertyValueFromString() { getVTable()->setPropertyValueFromString__FPC10BlockStatePC8PropertyRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w(this); }
    void invoke_fillVirtualBlockStateProperties() { getVTable()->fillVirtualBlockStateProperties__FPC10BlockStateP11LevelSourceRC8BlockPos(this); }
    void invoke_rotate() { getVTable()->rotate__FPC10BlockStateP8Rotation(this); }
    void invoke_mirror() { getVTable()->mirror__FPC10BlockStateP6Mirror(this); }
    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    void invoke_DerivedInit() { getVTable()->DerivedInit__Fv(this); }
    void invoke_sendBlockData() { getVTable()->sendBlockData__FUc(this); }
    void invoke_setSoundType() { getVTable()->setSoundType__FPC9SoundType(this); }
    void invoke_setLightBlock() { getVTable()->setLightBlock__Fi(this); }
    void invoke_setLightEmission() { getVTable()->setLightEmission__Ff(this); }
    void invoke_setExplodeable() { getVTable()->setExplodeable__Ff(this); }
    void invoke_isSolidBlockingCube() { getVTable()->isSolidBlockingCube__FPC10BlockState(this); }
    void invoke_isSolidBlockingCubeAndNotSignalSource() { getVTable()->isSolidBlockingCubeAndNotSignalSource__FPC10BlockState(this); }
    void invoke_isViewBlocking() { getVTable()->isViewBlocking__FPC10BlockState(this); }
    void invoke_isCubeShaped() { getVTable()->isCubeShaped__FPC10BlockState(this); }
    void invoke_hasCustomBreakingProgress() { getVTable()->hasCustomBreakingProgress__FPC10BlockState(this); }
    void invoke_isPathfindable() { getVTable()->isPathfindable__FP11LevelSourceRC8BlockPos(this); }
    void invoke_getRenderShape() { getVTable()->getRenderShape__FPC10BlockState(this); }
    void invoke_hasInHandRenderOffset() { getVTable()->hasInHandRenderOffset__Fv(this); }
    void invoke_mayReplaceWithPlace() { getVTable()->mayReplaceWithPlace__FP11LevelSourceRC8BlockPos(this); }
    void invoke_isTransparent() { getVTable()->isTransparent__FPC10BlockState(this); }
    void invoke_setDestroyTime() { getVTable()->setDestroyTime__Ff(this); }
    void invoke_setIndestructible() { getVTable()->setIndestructible__Fv(this); }
    void invoke_isIndestructible() { getVTable()->isIndestructible__Fv(this); }
    void invoke_getDestroySpeed() { getVTable()->getDestroySpeed__FPC10BlockStateP5LevelRC8BlockPos(this); }
    void invoke_setTicking() { getVTable()->setTicking__Fb(this); }
    void invoke_disableMipmap() { getVTable()->disableMipmap__Fv(this); }
    void invoke_setSemiTransparent() { getVTable()->setSemiTransparent__Fv(this); }
    void invoke_isTicking() { getVTable()->isTicking__Fv(this); }
    void invoke_isSlabBlock() { getVTable()->isSlabBlock__Fv(this); }
    void invoke_isWaterBlocking() { getVTable()->isWaterBlocking__CFv(this); }
    void invoke_canContainLiquid() { getVTable()->canContainLiquid__CFPC10BlockState(this); }
    void invoke_isStrippable() { getVTable()->isStrippable__Fv(this); }
    void invoke_getStrippedBlock() { getVTable()->getStrippedBlock__FPC10BlockState(this); }
    void invoke_liquidCanFlowIntoFromDirection() { getVTable()->liquidCanFlowIntoFromDirection__CFP11LevelSourceRC8BlockPosPC9Direction(this); }
    void invoke_getShape() { getVTable()->getShape__FPC10BlockStateP11LevelSourceRC8BlockPos(this); }
    void invoke_getLightColor() { getVTable()->getLightColor__FPC10BlockStateP11LevelSourceRC8BlockPosi(this); }
    void invoke_shouldRenderFace() { getVTable()->shouldRenderFace__FPC10BlockStateP11LevelSourceRC8BlockPosPC9Direction(this); }
    void invoke_getShapes() { getVTable()->getShapes__FPC10BlockStateP11LevelSourceRC8BlockPos(this); }
    void invoke_isSolidFace() { getVTable()->isSolidFace__FP11LevelSourceRC8BlockPosPC9Direction(this); }
    void invoke_getBlockFaceShape() { getVTable()->getBlockFaceShape__FP11LevelSourcePC10BlockStateRC8BlockPosPC9Direction(this); }
    AABB *invoke_getOutlineAABB(BlockState const *arg1, Level *arg2, BlockPos const &arg3) { return getVTable()->getOutlineAABB__FPC10BlockStateP5LevelRC8BlockPos(this, arg1, arg2, arg3); }
    void invoke_addCollisionAABBs() { getVTable()->addCollisionAABBs__FPC10BlockStateP5LevelRC8BlockPosPC4AABBPQ2_3std53vector__tm__39_P4AABBQ2_3std23allocator__tm__7_P4AABBQ2_5boost25shared_ptr__tm__8_6Entityb(this); }
    void invoke_addCollisionAABB() { getVTable()->addCollisionAABB__FRC8BlockPosPC4AABBPQ2_3std53vector__tm__39_P4AABBQ2_3std23allocator__tm__7_P4AABBT2(this); }
    AABB *invoke_getClipAABB(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3) { return getVTable()->getClipAABB__FPC10BlockStateP11LevelSourceRC8BlockPos(this, arg1, arg2, arg3); }
    void invoke_isSolidRender() { getVTable()->isSolidRender__CFPC10BlockState(this); }
    // void invoke_mayPick() { getVTable()->mayPick__FPC10BlockStateb(this); }
    // void invoke_mayPick() { getVTable()->mayPick__Fv(this); }
    void invoke_randomTick() { getVTable()->randomTick__FP5LevelRC8BlockPosPC10BlockStateP6Random(this); }
    void invoke_tick() { getVTable()->tick__FP5LevelRC8BlockPosPC10BlockStateP6Random(this); }
    void invoke_animateTick() { getVTable()->animateTick__FPC10BlockStateP5LevelRC8BlockPosP6Random(this); }
    void invoke_destroy() { getVTable()->destroy__FP5LevelRC8BlockPosPC10BlockState(this); }
    void invoke_neighborChanged() { getVTable()->neighborChanged__FPC10BlockStateP5LevelRC8BlockPosP5BlockT3(this); }
    void invoke_addLights() { getVTable()->addLights__FP5LevelRC8BlockPos(this); }
    void invoke_getTickDelay() { getVTable()->getTickDelay__FP5Level(this); }
    void invoke_onPlace() { getVTable()->onPlace__FP5LevelRC8BlockPosPC10BlockState(this); }
    void invoke_onRemove() { getVTable()->onRemove__FP5LevelRC8BlockPosPC10BlockState(this); }
    int invoke_getResourceCount(Random *random) { return getVTable()->getResourceCount__FP6Random(this, random); }
    Item *invoke_getResource(BlockState const *arg1, Random *arg2, int arg3) { return getVTable()->getResource__FPC10BlockStateP6Randomi(this, arg1, arg2, arg3); }
    void invoke_getDestroyProgress() { getVTable()->getDestroyProgress__FPC10BlockStateQ2_5boost25shared_ptr__tm__8_6PlayerP5LevelRC8BlockPos(this); }
    void invoke_spawnResources(Level *level, BlockPos const &pos, BlockState const *state, int fortuneLevel) { getVTable()->spawnResources__FP5LevelRC8BlockPosPC10BlockStatei(this, level, pos, state, fortuneLevel); }
    void invoke_spawnResources(Level *level, BlockPos const &pos, BlockState const *state, float unk_f0, int unk_i0) { getVTable()->spawnResources__FP5LevelRC8BlockPosPC10BlockStatefi(this, level, pos, state, unk_f0, unk_i0); }
    void invoke_popExperience() { getVTable()->popExperience__FP5LevelRC8BlockPosi(this); }
    void invoke_getSpawnResourcesAuxValue() { getVTable()->getSpawnResourcesAuxValue__FPC10BlockState(this); }
    void invoke_getExplosionResistance() { getVTable()->getExplosionResistance__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    // void invoke_clip() { getVTable()->clip__FPC10BlockStateP5LevelRC8BlockPosP4Vec3T4(this); }
    // void invoke_clip() { getVTable()->clip__FRC8BlockPosP4Vec3T2PC4AABB(this); }
    void invoke_wasExploded() { getVTable()->wasExploded__FP5LevelRC8BlockPosP9Explosion(this); }
    void invoke_getRenderLayer() { getVTable()->getRenderLayer__Fv(this); }
    // void invoke_mayPlace() { getVTable()->mayPlace__FP5LevelRC8BlockPosPC9Direction(this); }
    // void invoke_mayPlace() { getVTable()->mayPlace__FP5LevelRC8BlockPos(this); }
    void invoke_mayPlaceOn() { getVTable()->mayPlaceOn__FP5LevelRC8BlockPosPC10BlockState(this); }
    // void invoke_TestUse() { getVTable()->TestUse__Fv(this); }
    // void invoke_TestUse() { getVTable()->TestUse__FP5LevelRC8BlockPosPC10BlockStateQ2_5boost25shared_ptr__tm__8_6Player(this); }
    void invoke_use() { getVTable()->use__FP5LevelRC8BlockPosPC10BlockStateQ2_5boost25shared_ptr__tm__8_6PlayerQ2_15InteractionHand16EInteractionHandPC9DirectionfN27b(this); }
    void invoke_stepOn() { getVTable()->stepOn__FP5LevelRC8BlockPosQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_getStateForPlacement() { getVTable()->getStateForPlacement__FP5LevelRC8BlockPosPC9DirectionfN24iQ2_5boost33shared_ptr__tm__15_12LivingEntity(this); }
    void invoke_prepareRender() { getVTable()->prepareRender__FP5LevelRC8BlockPos(this); }
    void invoke_attack() { getVTable()->attack__FP5LevelRC8BlockPosQ2_5boost25shared_ptr__tm__8_6Player(this); }
    void invoke_handleEntityInside() { getVTable()->handleEntityInside__FP5LevelRC8BlockPosQ2_5boost25shared_ptr__tm__8_6EntityP4Vec3(this); }
    // void invoke_getColor() { getVTable()->getColor__CFv(this); }
    // void invoke_getColor() { getVTable()->getColor__FPC10BlockState(this); }
    // void invoke_getColor() { getVTable()->getColor__FP11LevelSourceRC8BlockPosi(this); }
    // void invoke_getColor() { getVTable()->getColor__FP11LevelSourceRC8BlockPos(this); }
    // void invoke_getColor() { getVTable()->getColor__FP11LevelSourceRC8BlockPosPC10BlockState(this); }
    void invoke_getSignal() { getVTable()->getSignal__FPC10BlockStateP11LevelSourceRC8BlockPosPC9Direction(this); }
    void invoke_isSignalSource() { getVTable()->isSignalSource__FPC10BlockState(this); }
    void invoke_entityInside() { getVTable()->entityInside__FP5LevelRC8BlockPosPC10BlockStateRCQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_getDirectSignal() { getVTable()->getDirectSignal__FPC10BlockStateP11LevelSourceRC8BlockPosPC9Direction(this); }
    void invoke_waterSpreadCausesSpawn() { getVTable()->waterSpreadCausesSpawn__Fv(this); }
    void invoke_playerDestroy() { getVTable()->playerDestroy__FP5LevelQ2_5boost25shared_ptr__tm__8_6PlayerRC8BlockPosPC10BlockStateQ2_5boost32shared_ptr__tm__14_11BlockEntity35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_isSilkTouchable() { getVTable()->isSilkTouchable__Fv(this); }
    void invoke_getSilkTouchItemInstance(mc_boost::shared_ptr<ItemInstance> &result, BlockState const *blockState) { getVTable()->getSilkTouchItemInstance__FPC10BlockState(this, result, blockState); }
    mc_boost::shared_ptr<ItemInstance> invoke_getSilkTouchItemInstance(BlockState const *blockState);
    bool invoke_canSurvive() { return getVTable()->canSurvive__FP5LevelRC8BlockPosPC10BlockState(this); }
    void invoke_getResourceCountForLootBonus() { getVTable()->getResourceCountForLootBonus__FiP6Random(this); }
    void invoke_setPlacedBy() { getVTable()->setPlacedBy__FP5LevelRC8BlockPosPC10BlockStateQ2_5boost33shared_ptr__tm__15_12LivingEntity35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_setNameAndDescriptionId() { getVTable()->setNameAndDescriptionId__FiT1(this); }
    void invoke_isPossibleToRespawnInThis() { getVTable()->isPossibleToRespawnInThis__Fv(this); }
    void invoke_getName() { getVTable()->getName__Fv(this); }
    void invoke_getDescriptionId() { getVTable()->getDescriptionId__Fi(this); }
    void invoke_getUseDescriptionId() { getVTable()->getUseDescriptionId__Fi(this); }
    void invoke_triggerEvent() { getVTable()->triggerEvent__FPC10BlockStateP5LevelRC8BlockPosiT4(this); }
    void invoke_isCollectStatistics() { getVTable()->isCollectStatistics__Fv(this); }
    void invoke_shouldBlockTick() { getVTable()->shouldBlockTick__FP5LevelRC8BlockPosPC10BlockState(this); }
    void invoke_setNotCollectStatistics() { getVTable()->setNotCollectStatistics__Fv(this); }
    PushReaction invoke_getPistonPushReaction() { return getVTable()->getPistonPushReaction__FPC10BlockState(this); }
    void invoke_getShadeBrightness() { getVTable()->getShadeBrightness__FPC10BlockState(this); }
    void invoke_fallOn() { getVTable()->fallOn__FP5LevelRC8BlockPosQ2_5boost25shared_ptr__tm__8_6Entityf(this); }
    void invoke_updateEntityAfterFallOn() { getVTable()->updateEntityAfterFallOn__FP5LevelQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_getCloneItemInstance() { getVTable()->getCloneItemInstance__FP5LevelRC8BlockPosPC10BlockState(this); }
    void invoke_playerWillDestroy() { getVTable()->playerWillDestroy__FP5LevelRC8BlockPosPC10BlockStateQ2_5boost25shared_ptr__tm__8_6Player(this); }
    void invoke_handleRain() { getVTable()->handleRain__FP5LevelRC8BlockPos(this); }
    void invoke_canInstantlyTick() { getVTable()->canInstantlyTick__Fv(this); }
    void invoke_dropFromExplosion() { getVTable()->dropFromExplosion__FP9Explosion(this); }
    void invoke_isMatching() { getVTable()->isMatching__FP5Block(this); }
    void invoke_hasAnalogOutputSignal() { getVTable()->hasAnalogOutputSignal__FPC10BlockState(this); }
    void invoke_getAnalogOutputSignal() { getVTable()->getAnalogOutputSignal__FPC10BlockStateP5LevelRC8BlockPos(this); }
    void invoke_setIconName() { getVTable()->setIconName__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w(this); }
    void invoke_getIconName() { getVTable()->getIconName__Fv(this); }
    void invoke_registerIcons() { getVTable()->registerIcons__FP12IconRegister(this); }
    void invoke_getTileItemIconName() { getVTable()->getTileItemIconName__Fv(this); }
    void invoke_getIconTexture() { getVTable()->getIconTexture__FPC9DirectionPC10BlockState(this); }
    // void invoke_getTexture() { getVTable()->getTexture__FP11LevelSourceRC8BlockPosPC9DirectionPC10BlockState(this); }
    // void invoke_getTexture() { getVTable()->getTexture__FPC9DirectionPC10BlockState(this); }
    // void invoke_getTexture() { getVTable()->getTexture__FPC9Direction(this); }
    void invoke_getInventoryRenderState() { getVTable()->getInventoryRenderState__FPC10BlockState(this); }
    void invoke_createBlockStateDefinition() { getVTable()->createBlockStateDefinition__Fv(this); }
    BlockStateDefinition *invoke_getBlockStateDefinition() { return getVTable()->getBlockStateDefinition__Fv(this); }
    void invoke_getOffsetType() { getVTable()->getOffsetType__Fv(this); }
    void invoke_getOffset() { getVTable()->getOffset__FPC10BlockStateP11LevelSourceRC8BlockPos(this); }
    void invoke_getSoundType() { getVTable()->getSoundType__Fv(this); }
    void invoke_toString() { getVTable()->toString__Fv(this); }
    void invoke_appendHoverText() { getVTable()->appendHoverText__F35not_null_ptr__tm__15_12ItemInstanceQ2_5boost25shared_ptr__tm__8_6PlayerPQ2_3std66vector__tm__52_10HtmlStringQ2_3std30allocator__tm__13_10HtmlStringb(this); }
    bool invoke_isLiquidBlock() { return getVTable()->isLiquidBlock__Fv(this); }
};
MC_CHECK_SIZE(Block, 0x90);

} // namespace mc
