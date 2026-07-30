#pragma once

#include "Bush.hpp"

// TODO: VTable解析

namespace mc
{

class CropBlock : public Bush
{
public:
    unsigned int field_0x90;
    unsigned int field_0x94;
    unsigned int field_0x98;
    unsigned int field_0x9C;
    unsigned int field_0xA0;
    unsigned int field_0xA4;
    unsigned int field_0xA8;
    unsigned int field_0xAC;
    unsigned int field_0xB0;

    bool isMaxAge(BlockState const *arg1)
    {
        return ((bool(*)(CropBlock*,BlockState const*))0x0220E4C8)(this, arg1);
    }
    bool isValidBonemealTarget(Level *arg1, BlockPos const &arg2, BlockState const *arg3, bool arg4)
    {
        return ((bool(*)(CropBlock*,Level*,BlockPos const&,BlockState const*,bool))0x0220E574)(this, arg1, arg2, arg3, arg4);
    }
    bool isBonemealSuccess(Level *arg1, Random *arg2, BlockPos const &arg3, BlockState const *arg4)
    {
        return ((bool(*)(CropBlock*,Level*,Random*,BlockPos const&,BlockState const*))0x0220E5C0)(this, arg1, arg2, arg3, arg4);
    }
    void performBonemeal(Level *arg1, Random *arg2, BlockPos const &arg3, BlockState const *arg4)
    {
        ((void(*)(CropBlock*,Level*,Random*,BlockPos const&,BlockState const*))0x0220E5DC)(this, arg1, arg2, arg3, arg4);
    }
    void DerivedInit()
    {
        ((void(*)(CropBlock*))0x02239760)(this);
    }
    static CropBlock *__ct(CropBlock *ptr, bool arg2)
    {
        return ((CropBlock*(*)(CropBlock*,bool))0x02239870)(ptr, arg2);
    }
    void getShape(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        ((void(*)(CropBlock*,BlockState const*,LevelSource*,BlockPos const&))0x02239974)(this, arg1, arg2, arg3);
    }
    void mayPlaceOn(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        ((void(*)(CropBlock*,Level*,BlockPos const&,BlockState const*))0x022399FC)(this, arg1, arg2, arg3);
    }
    void getAgeProperty()
    {
        ((void(*)(CropBlock*))0x02239A40)(this);
    }
    void getMaxAge()
    {
        ((void(*)(CropBlock*))0x02239A4C)(this);
    }
    void getAge(BlockState const *arg1)
    {
        ((void(*)(CropBlock*,BlockState const*))0x02239A54)(this, arg1);
    }
    void getStateForAge(int arg1)
    {
        ((void(*)(CropBlock*,int))0x02239AD0)(this, arg1);
    }
    static void getGrowthSpeed(Block *arg1, Level *arg2, BlockPos const &arg3)
    {
        ((void(*)(Block*,Level*,BlockPos const&))0x02239BA0)(arg1, arg2, arg3);
    }
    void tick(Level *arg1, BlockPos const &arg2, BlockState const *arg3, Random *arg4)
    {
        ((void(*)(CropBlock*,Level*,BlockPos const&,BlockState const*,Random*))0x0223A148)(this, arg1, arg2, arg3, arg4);
    }
    void growCrops(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        ((void(*)(CropBlock*,Level*,BlockPos const&,BlockState const*))0x0223A290)(this, arg1, arg2, arg3);
    }
    void getBonemealAgeIncrease(Level *arg1)
    {
        ((void(*)(CropBlock*,Level*))0x0223A368)(this, arg1);
    }
    bool canSurvive(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        return ((bool(*)(CropBlock*,Level*,BlockPos const&,BlockState const*))0x0223A384)(this, arg1, arg2, arg3);
    }
    void getBaseSeedId()
    {
        ((void(*)(CropBlock*))0x0223A470)(this);
    }
    void getBasePlantId()
    {
        ((void(*)(CropBlock*))0x0223A47C)(this);
    }
    void spawnResources(Level *arg1, BlockPos const &arg2, BlockState const *arg3, float arg4, int arg5)
    {
        ((void(*)(CropBlock*,Level*,BlockPos const&,BlockState const*,float,int))0x0223A488)(this, arg1, arg2, arg3, arg4, arg5);
    }
    Item *getResource(BlockState const *arg1, Random *arg2, int arg3)
    {
        return ((Item*(*)(CropBlock*,BlockState const*,Random*,int))0x0223A8E0)(this, arg1, arg2, arg3);
    }
    void getCloneItemInstance(Level *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        ((void(*)(CropBlock*,Level*,BlockPos const&,BlockState const*))0x0223A954)(this, arg1, arg2, arg3);
    }
    void getBlockState(int arg1)
    {
        ((void(*)(CropBlock*,int))0x0223ACB0)(this, arg1);
    }
    void convertBlockStateToLegacyData(BlockState const *arg1)
    {
        ((void(*)(CropBlock*,BlockState const*))0x0223ACC0)(this, arg1);
    }
    void GetInteractTooltip(BlockTooltipDataHolder const &arg1)
    {
        ((void(*)(CropBlock*,BlockTooltipDataHolder const&))0x0223ACD0)(this, arg1);
    }
    bool canContainLiquid(BlockState const *arg1)
    {
        return ((bool(*)(CropBlock*,BlockState const*))0x0223AE34)(this, arg1);
    }
    void createBlockStateDefinition()
    {
        ((void(*)(CropBlock*))0x0223B00C)(this);
    }
    void getTexture(Direction const *arg1, BlockState const *arg2)
    {
        ((void(*)(CropBlock*,Direction const*,BlockState const*))0x0223B0D0)(this, arg1, arg2);
    }
    void registerIcons(IconRegister *arg1)
    {
        ((void(*)(CropBlock*,IconRegister*))0x0223B16C)(this, arg1);
    }
    void getRenderShape(BlockState const *arg1)
    {
        ((void(*)(CropBlock*,BlockState const*))0x0223B45C)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(CropBlock*,bool))0x0228194C)(this, disposing);
    }
};
MC_CHECK_SIZE(CropBlock, 0xB4);

} // namespace mc
