#pragma once

#include "Block.hpp"

// TODO: VTable解析

namespace mc
{

class BlockPos;
class BlockState;
class Direction;
class Material;
class Random;

class Bush : public Block
{
public:
    void _init()
    {
        ((void(*)(Bush*))0x020ECBFC)(this);
    }
    static Bush *__ct(Bush *ptr)
    {
        return ((Bush*(*)(Bush*))0x020ECC10)(ptr);
    }
    static Bush *__ct(Bush *ptr, Material *arg2)
    {
        return ((Bush*(*)(Bush*,Material*))0x020ECC98)(ptr, arg2);
    }
    static Bush *__ct(Bush *ptr, Material *arg2, MaterialColor const *arg3)
    {
        return ((Bush*(*)(Bush*,Material*,MaterialColor const*))0x020ECD28)(ptr, arg2, arg3);
    }
    bool mayPlace(Level *arg1, BlockPos const &arg2)
    {
        return ((bool(*)(Bush*,Level*,BlockPos const&))0x020ECDC8)(this, arg1, arg2);
    }
    bool mayPlaceOn(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        return ((bool(*)(Bush*,Level*,BlockPos const&,BlockState const*))0x020ECE8C)(this, arg1, arg2, arg3);
    }
    void neighborChanged(BlockState const *arg1, Level *arg2, BlockPos const &arg3, Block *arg4, BlockPos const &arg5)
    {
        ((void(*)(Bush*,BlockState const*,Level*,BlockPos const&,Block*,BlockPos const&))0x020ECF34)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void tick(Level *arg1, BlockPos const &arg2, BlockState const *arg3, Random *arg4)
    {
        ((void(*)(Bush*,Level*,BlockPos const&,BlockState const*,Random*))0x020ECFCC)(this, arg1, arg2, arg3, arg4);
    }
    void checkAlive(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        ((void(*)(Bush*,Level*,BlockPos const&,BlockState const*))0x020ECFDC)(this, arg1, arg2, arg3);
    }
    bool canSurvive(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        return ((bool(*)(Bush*,Level*,BlockPos const&,BlockState const*))0x020ED128)(this, arg1, arg2, arg3);
    }
    void getShape(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        ((void(*)(Bush*,BlockState const*,LevelSource*,BlockPos const&))0x020ED1C0)(this, arg1, arg2, arg3);
    }
    void getClipAABB(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        ((void(*)(Bush*,BlockState const*,LevelSource*,BlockPos const&))0x020ED1CC)(this, arg1, arg2, arg3);
    }
    void waterSpreadCausesSpawn()
    {
        ((void(*)(Bush*))0x020ED1D4)(this);
    }
    bool isSolidRender(BlockState const *arg1)
    {
        return ((bool(*)(Bush*,BlockState const*))0x020ED1DC)(this, arg1);
    }
    bool isCubeShaped(BlockState const *arg1)
    {
        return ((bool(*)(Bush*,BlockState const*))0x020ED1E4)(this, arg1);
    }
    void getRenderLayer()
    {
        ((void(*)(Bush*))0x020ED1EC)(this);
    }
    void getBlockFaceShape(LevelSource *arg1, BlockState const *arg2, BlockPos const &arg3, Direction const *arg4)
    {
        ((void(*)(Bush*,LevelSource*,BlockState const*,BlockPos const&,Direction const*))0x020ED1F4)(this, arg1, arg2, arg3, arg4);
    }
    void getRenderShape(BlockState const *arg1)
    {
        ((void(*)(Bush*,BlockState const*))0x020ED1FC)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Bush*,bool))0x021A3DA0)(this, disposing);
    }
};
MC_CHECK_SIZE(Bush, 0x90);

} // namespace mc
