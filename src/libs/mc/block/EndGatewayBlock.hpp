#pragma once

#include "Block.hpp"


namespace mc
{

class Level;
class LevelSource;
class BlockPos;
class Direction;
class BlockState;
class Random;
class Material;

class EndGatewayBlock : public Block
{
public:
    void newBlockEntity(Level *arg1, int arg2)
    {
        ((void(*)(EndGatewayBlock*,Level*,int))0x0231A568)(this, arg1, arg2);
    }
    static EndGatewayBlock *__ct(EndGatewayBlock *ptr, Material *arg1)
    {
        return ((EndGatewayBlock*(*)(EndGatewayBlock*,Material*))0x0236B09C)(ptr, arg1);
    }
    bool shouldRenderFace(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3, Direction const *arg4)
    {
        return ((bool(*)(EndGatewayBlock*,BlockState const*,LevelSource*,BlockPos const&,Direction const*))0x0236B154)(this, arg1, arg2, arg3, arg4);
    }
    void getClipAABB(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        ((void(*)(EndGatewayBlock*,BlockState const*,LevelSource*,BlockPos const&))0x0236B210)(this, arg1, arg2, arg3);
    }
    bool isSolidRender(BlockState const *arg1)
    {
        return ((bool(*)(EndGatewayBlock*,BlockState const*))0x0236B21C)(this, arg1);
    }
    bool isCubeShaped(BlockState const *arg1)
    {
        return ((bool(*)(EndGatewayBlock*,BlockState const*))0x0236B224)(this, arg1);
    }
    int getResourceCount(Random *arg1)
    {
        return ((int(*)(EndGatewayBlock*,Random*))0x0236B22C)(this, arg1);
    }
    void animateTick(BlockState const *arg1, Level *arg2, BlockPos const &arg3, Random *arg4)
    {
        ((void(*)(EndGatewayBlock*,BlockState const*,Level*,BlockPos const&,Random*))0x0236B234)(this, arg1, arg2, arg3, arg4);
    }
    void getCloneItemInstance(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        ((void(*)(EndGatewayBlock*,Level*,BlockPos const&,BlockState const*))0x0236BEB4)(this, arg1, arg2, arg3);
    }
    void getMapColor(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        ((void(*)(EndGatewayBlock*,BlockState const*,LevelSource*,BlockPos const&))0x0236BF74)(this, arg1, arg2, arg3);
    }
    void getBlockFaceShape(LevelSource *arg1, BlockState const *arg2, BlockPos const &arg3, Direction const *arg4)
    {
        ((void(*)(EndGatewayBlock*,LevelSource*,BlockState const*,BlockPos const&,Direction const*))0x0236BF80)(this, arg1, arg2, arg3, arg4);
    }
    bool isWaterBlocking()
    {
        return ((bool(*)(EndGatewayBlock*))0x0236BF88)(this);
    }
    void waterSpreadCausesSpawn()
    {
        ((void(*)(EndGatewayBlock*))0x0236BF90)(this);
    }
    bool canContainLiquid(BlockState const *arg1)
    {
        return ((bool(*)(EndGatewayBlock*,BlockState const*))0x0236BF98)(this, arg1);
    }
    void createBlockStateDefinition()
    {
        ((void(*)(EndGatewayBlock*))0x0236BFA0)(this);
    }
    BlockState *getBlockState(int arg1)
    {
        return ((BlockState*(*)(EndGatewayBlock*,int))0x0236C064)(this, arg1);
    }
    void convertBlockStateToLegacyData(BlockState const *arg1)
    {
        ((void(*)(EndGatewayBlock*,BlockState const*))0x0236C120)(this, arg1);
    }
    ~EndGatewayBlock()
    {
        ((void(*)(EndGatewayBlock*))0x023E3130)(this);
    }
};

} // namespace mc
