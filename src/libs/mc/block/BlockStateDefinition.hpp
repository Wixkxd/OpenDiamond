#pragma once

#include <libs/mc/world/level/material/PushReaction.hpp>
#include <libs/mc/util/BlockPos.hpp>
#include "RenderShapes.hpp"
#include "BlockState.hpp"
#include <libs/mc/internal/common.h>
#include <libs/mc/internal/std/vector.hpp>

#include <vector>

namespace mc
{

class Level;
class Boxed;
class Block;
class BlockState;
class Direction;
class LevelSource;
class Rotation;
class Mirror;
class Property;
class MaterialColor;

class BlockStateDefinition
{
public:
    class BlockStateImpl : public BlockState
    {
    public:
        void triggerEvent(Level *arg1, BlockPos const &arg2, int arg3, int arg4)
        {
            ((void(*)(BlockStateImpl*,Level*,BlockPos const&,int,int))0x020BE744)(this, arg1, arg2, arg3, arg4);
        }
        void neighborChanged(Level *arg1, BlockPos const &arg2, Block *arg3, BlockPos const &arg4)
        {
            ((void(*)(BlockStateImpl*,Level*,BlockPos const&,Block*,BlockPos const&))0x020BE788)(this, arg1, arg2, arg3, arg4);
        }
        static BlockStateImpl *__ct(BlockStateImpl *ptr, BlockStateDefinition *arg2, unsigned short arg3)
        {
            return ((BlockStateImpl*(*)(BlockStateImpl*,BlockStateDefinition*,unsigned short))0x020EC274)(ptr, arg2, arg3);
        }
        void valuesContainsKey(Property const *arg1)
        {
            ((void(*)(BlockStateImpl*,Property const*))0x0217C150)(this, arg1);
        }
        void getProperties()
        {
            ((void(*)(BlockStateImpl*))0x0217C164)(this);
        }
        bool hasProperty(Property const *arg1)
        {
            return ((bool(*)(BlockStateImpl*,Property const*))0x0217C178)(this, arg1);
        }
        void getBoxedValue(Property const *arg1)
        {
            ((void(*)(BlockStateImpl*,Property const*))0x0217C18C)(this, arg1);
        }
        const BlockState *setBoxedValue(Property const *arg1, Boxed *arg2)
        {
            return ((const BlockState*(*)(BlockStateImpl*,Property const*,Boxed*))0x0217C1EC)(this, arg1, arg2);
        }
        void getValues()
        {
            ((void(*)(BlockStateImpl*))0x0217C2A0)(this);
        }
        Block *getBlock()
        {
            return ((Block*(*)(BlockStateImpl*))0x0217C2B8)(this);
        }
        void equals(BlockState const *arg1)
        {
            ((void(*)(BlockStateImpl*,BlockState const*))0x0217C2C0)(this, arg1);
        }
        bool hashCode()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C2D0)(this);
        }
        Material *getMaterial()
        {
            return ((Material*(*)(BlockStateImpl*))0x0217C2D8)(this);
        }
        bool isSolid()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C2E4)(this);
        }
        bool isValidSpawn(mc_boost::shared_ptr<Entity> arg1)
        {
            return ((bool(*)(BlockStateImpl*,mc_boost::shared_ptr<Entity>))0x0217C2F0)(this, arg1);
        }
        void getLightBlock()
        {
            ((void(*)(BlockStateImpl*))0x0217C3FC)(this);
        }
        void getLightEmission()
        {
            ((void(*)(BlockStateImpl*))0x0217C408)(this);
        }
        bool isTranslucent()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C420)(this);
        }
        bool isTransparent()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C42C)(this);
        }
        bool doesPropagate()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C444)(this);
        }
        MaterialColor *getMapColor(LevelSource *arg1, BlockPos const &arg2)
        {
            return ((MaterialColor*(*)(BlockStateImpl*,LevelSource*,BlockPos const&))0x0217C450)(this, arg1, arg2);
        }
        void rotate(Rotation *arg1)
        {
            ((void(*)(BlockStateImpl*,Rotation*))0x0217C4AC)(this, arg1);
        }
        void mirror(Mirror *arg1)
        {
            ((void(*)(BlockStateImpl*,Mirror*))0x0217C4CC)(this, arg1);
        }
        bool isCubeShaped()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C4EC)(this);
        }
        bool hasCustomBreakingProgress()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C504)(this);
        }
        RenderShape getRenderShape()
        {
            return ((RenderShape(*)(BlockStateImpl*))0x0217C51C)(this);
        }
        void getLightColor(LevelSource *arg1, BlockPos const &arg2)
        {
            ((void(*)(BlockStateImpl*,LevelSource*,BlockPos const&))0x0217C534)(this, arg1, arg2);
        }
        void getShadeBrightness()
        {
            ((void(*)(BlockStateImpl*))0x0217C55C)(this);
        }
        bool isSolidBlockingCube()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C574)(this);
        }
        bool isSolidBlockingCubeAndNotSignalSource()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C58C)(this);
        }
        bool isSolidBlockingBlock()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C5A4)(this);
        }
        bool canProvideSupport(Direction const *arg1, MC_UNDEFINED_TYPE(EBlockSupportType) arg2)
        {
            return ((bool(*)(BlockStateImpl*,Direction const*,MC_UNDEFINED_TYPE(EBlockSupportType)))0x0217C640)(this, arg1, arg2);
        }
        bool isSignalSource()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C664)(this);
        }
        void getSignal(LevelSource *arg1, BlockPos const &arg2, Direction const *arg3)
        {
            ((void(*)(BlockStateImpl*,LevelSource*,BlockPos const&,Direction const*))0x0217C67C)(this, arg1, arg2, arg3);
        }
        bool hasAnalogOutputSignal()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C6A4)(this);
        }
        void getAnalogOutputSignal(Level *arg1, BlockPos const &arg2)
        {
            ((void(*)(BlockStateImpl*,Level*,BlockPos const&))0x0217C6BC)(this, arg1, arg2);
        }
        void getDestroySpeed(Level *arg1, BlockPos const &arg2)
        {
            ((void(*)(BlockStateImpl*,Level*,BlockPos const&))0x0217C6E0)(this, arg1, arg2);
        }
        void getDestroyProgress(mc_boost::shared_ptr<Player> arg1, Level *arg2, BlockPos const &arg3)
        {
            ((void(*)(BlockStateImpl*,mc_boost::shared_ptr<Player>,Level*,BlockPos const&))0x0217C704)(this, arg1, arg2, arg3);
        }
        void getDirectSignal(LevelSource *arg1, BlockPos const &arg2, Direction const *arg3)
        {
            ((void(*)(BlockStateImpl*,LevelSource*,BlockPos const&,Direction const*))0x0217C82C)(this, arg1, arg2, arg3);
        }
        PushReaction getPistonPushReaction()
        {
            return ((PushReaction(*)(BlockStateImpl*))0x0217C854)(this);
        }
        const BlockState *fillVirtualBlockStateProperties(LevelSource *arg1, BlockPos const &arg2)
        {
            return ((const BlockState*(*)(BlockStateImpl*,LevelSource*,BlockPos const&))0x0217C86C)(this, arg1, arg2);
        }
        AABB *getOutlineAABB(Level *arg1, BlockPos const &arg2)
        {
            return ((AABB*(*)(BlockStateImpl*,Level*,BlockPos const&))0x0217C890)(this, arg1, arg2);
        }
        bool shouldRenderFace(LevelSource *arg1, BlockPos const &arg2, Direction const *arg3)
        {
            return ((bool(*)(BlockStateImpl*,LevelSource*,BlockPos const&,Direction const*))0x0217C8B4)(this, arg1, arg2, arg3);
        }
        bool isSolidRender()
        {
            return ((bool(*)(BlockStateImpl*))0x0217C8DC)(this);
        }
        AABB *getClipAABB(LevelSource *arg1, BlockPos const &arg2)
        {
            return ((AABB*(*)(BlockStateImpl*,LevelSource*,BlockPos const&))0x0217C8F4)(this, arg1, arg2);
        }
        void addCollissionAABBs(Level *arg1, BlockPos const &arg2, AABB const *arg3, std::vector<AABB*> *arg4, mc_boost::shared_ptr<Entity> arg5, bool arg6)
        {
            ((void(*)(BlockStateImpl*,Level*,BlockPos const&,AABB const*,std::vector<AABB*>*,mc_boost::shared_ptr<Entity>,bool))0x0217C918)(this, arg1, arg2, arg3, arg4, arg5, arg6);
        }
        AABB *getShape(LevelSource *arg1, BlockPos const &arg2)
        {
            return ((AABB*(*)(BlockStateImpl*,LevelSource*,BlockPos const&))0x0217CA38)(this, arg1, arg2);
        }
        void clip(Level *arg1, BlockPos const &arg2, Vec3 *arg3, Vec3 *arg4)
        {
            ((void(*)(BlockStateImpl*,Level*,BlockPos const&,Vec3*,Vec3*))0x0217CA5C)(this, arg1, arg2, arg3, arg4);
        }
        bool isTopSolidBlocking()
        {
            return ((bool(*)(BlockStateImpl*))0x0217CA8C)(this);
        }
        void getOffset(LevelSource *arg1, BlockPos const &arg2)
        {
            ((void(*)(BlockStateImpl*,LevelSource*,BlockPos const&))0x0217CAA4)(this, arg1, arg2);
        }
        bool isViewBlocking()
        {
            return ((bool(*)(BlockStateImpl*))0x0217CAC8)(this);
        }
        int getBlockFaceShape(LevelSource *arg1, BlockPos const &arg2, Direction const *arg3)
        {
            return ((int(*)(BlockStateImpl*,LevelSource*,BlockPos const&,Direction const*))0x0217CAE0)(this, arg1, arg2, arg3);
        }
    };

    mc::Block *block;
    mstd::vector<const Property*> properties;
    arrayWithLength<const BlockState*> states;
    unsigned int field_0x1C;
    unsigned int field_0x20;

    void any()
    {
        ((void(*)(BlockStateDefinition*))0x020C96F4)(this);
    }
    void getPossibleBlockStates()
    {
        ((void(*)(BlockStateDefinition*))0x020C99D0)(this);
    }
    void getBlock()
    {
        ((void(*)(BlockStateDefinition*))0x020EC26C)(this);
    }
    static BlockStateDefinition *__ct(BlockStateDefinition *ptr, Block *arg2)
    {
        return ((BlockStateDefinition*(*)(BlockStateDefinition*,Block*))0x020EC568)(ptr, arg2);
    }
    void getProperties()
    {
        ((void(*)(BlockStateDefinition*))0x020FAE08)(this);
    }
    void getPropertyValues()
    {
        ((void(*)(BlockStateDefinition*))0x02104AAC)(this);
    }
    void _init(Block *arg1, Property const * *arg2, unsigned int arg3)
    {
        ((void(*)(BlockStateDefinition*,Block*,Property const**,unsigned int))0x02107D08)(this, arg1, arg2, arg3);
    }
    static void PROPERTY_TO_STRING_FUNCTION(Property const *arg1)
    {
        ((void(*)(Property const*))0x0217BDD8)(arg1);
    }
    bool hasProperty(Property const *arg1)
    {
        return ((bool(*)(BlockStateDefinition*,Property const*))0x0217BEA8)(this, arg1);
    }
    void getPropertyValue(Property const *arg1, unsigned short arg2)
    {
        ((void(*)(BlockStateDefinition*,Property const*,unsigned short))0x0217BEE0)(this, arg1, arg2);
    }
    void getNeighbour(Property const *arg1, Boxed *arg2, unsigned short arg3)
    {
        ((void(*)(BlockStateDefinition*,Property const*,Boxed*,unsigned short))0x0217BF50)(this, arg1, arg2, arg3);
    }
    void getValues(unsigned short arg1)
    {
        ((void(*)(BlockStateDefinition*,unsigned short))0x0217C048)(this, arg1);
    }
};
MC_CHECK_SIZE(BlockStateDefinition, 0x24);

}
