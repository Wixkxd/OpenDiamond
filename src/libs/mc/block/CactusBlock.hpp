#pragma once

#include "Block.hpp"

namespace mc
{

class CactusBlock : public Block
{
public:
    static AABB *&DEFAULT_CLIP_AABB;

    unsigned int field_0x90;
    unsigned int field_0x94;

    static CactusBlock *__ct(CactusBlock *ptr)
    {
        return ((CactusBlock*(*)(CactusBlock*))0x020C9C3C)(ptr);
    }
    void tick(Level *arg1, BlockPos const &arg2, BlockState const *arg3, Random *arg4)
    {
        ((void(*)(CactusBlock*,Level*,BlockPos const&,BlockState const*,Random*))0x0210A88C)(this, arg1, arg2, arg3, arg4);
    }
    AABB *getClipAABB(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        return ((AABB*(*)(CactusBlock*,BlockState const*,LevelSource*,BlockPos const&))0x0210AB68)(this, arg1, arg2, arg3);
    }
    AABB *getOutlineAABB(BlockState const *arg1, Level *arg2, BlockPos const &arg3)
    {
        return ((AABB*(*)(CactusBlock*,BlockState const*,Level*,BlockPos const&))0x0210AB74)(this, arg1, arg2, arg3);
    }
    bool isCubeShaped(BlockState const *arg1)
    {
        return ((bool(*)(CactusBlock*,BlockState const*))0x0210AB90)(this, arg1);
    }
    bool isSolidRender(BlockState const *arg1)
    {
        return ((bool(*)(CactusBlock*,BlockState const*))0x0210AB98)(this, arg1);
    }
    bool mayPlace(Level *arg1, BlockPos const &arg2)
    {
        return ((bool(*)(CactusBlock*,Level*,BlockPos const&))0x0210ABA0)(this, arg1, arg2);
    }
    void neighborChanged(BlockState const *arg1, Level *arg2, BlockPos const &arg3, Block *arg4, BlockPos const &arg5)
    {
        ((void(*)(CactusBlock*,BlockState const*,Level*,BlockPos const&,Block*,BlockPos const&))0x0210AC38)(this, arg1, arg2, arg3, arg4, arg5);
    }
    bool canSurvive(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        return ((bool(*)(CactusBlock*,Level*,BlockPos const&,BlockState const*))0x0210ACAC)(this, arg1, arg2, arg3);
    }
    void entityInside(Level *arg1, BlockPos const &arg2, BlockState const *arg3, mc_boost::shared_ptr<Entity> const &arg4)
    {
        ((void(*)(CactusBlock*,Level*,BlockPos const&,BlockState const*,mc_boost::shared_ptr<Entity> const&))0x0210AE70)(this, arg1, arg2, arg3, arg4);
    }
    void getRenderLayer()
    {
        ((void(*)(CactusBlock*))0x0210AEF4)(this);
    }
    void getBlockState(int arg1)
    {
        ((void(*)(CactusBlock*,int))0x0210AEFC)(this, arg1);
    }
    void convertBlockStateToLegacyData(BlockState const *arg1)
    {
        ((void(*)(CactusBlock*,BlockState const*))0x0210AFB8)(this, arg1);
    }
    void createBlockStateDefinition()
    {
        ((void(*)(CactusBlock*))0x0210B024)(this);
    }
    void getBlockFaceShape(LevelSource *arg1, BlockState const *arg2, BlockPos const &arg3, Direction const *arg4)
    {
        ((void(*)(CactusBlock*,LevelSource*,BlockState const*,BlockPos const&,Direction const*))0x0210B0E8)(this, arg1, arg2, arg3, arg4);
    }
    bool shouldBlockTick(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        return ((bool(*)(CactusBlock*,Level*,BlockPos const&,BlockState const*))0x0210B0F0)(this, arg1, arg2, arg3);
    }
    void getTexture(Direction const *arg1, BlockState const *arg2)
    {
        ((void(*)(CactusBlock*,Direction const*,BlockState const*))0x0210B150)(this, arg1, arg2);
    }
    void registerIcons(IconRegister *arg1)
    {
        ((void(*)(CactusBlock*,IconRegister*))0x0210B188)(this, arg1);
    }
    void getRenderShape(BlockState const *arg1)
    {
        ((void(*)(CactusBlock*,BlockState const*))0x0210B34C)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(CactusBlock*,bool))0x021A4448)(this, disposing);
    }
};
MC_CHECK_SIZE(CactusBlock, 0x98);

} // namespace mc
