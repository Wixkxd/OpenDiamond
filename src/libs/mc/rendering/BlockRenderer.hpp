#pragma once

#include <libs/mc/util/Direction.hpp>

namespace mc
{

class AABB;
class Block;
class BlockColors;
class BlockEntity;
class BlockState;
class Level;
class LevelSource;
class TextureAtlasSprite;

class BlockRenderer
{
public:
    class BoxDesc
    {
    };
    
    class BoxUV
    {
    };

    BlockColors *blockColors;
    LevelSource *levelSource;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned char field_0x10;
    bool noCullling;
    unsigned char field_0x12;
    unsigned char field_0x13;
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
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
    int field_0x4C;
    int field_0x50;
    int field_0x54;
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
    unsigned int field_0xC4;
    unsigned int field_0xC8;
    unsigned int field_0xCC;
    unsigned int field_0xD0;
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
    unsigned int field_0x168;
    unsigned int field_0x16C;
    unsigned int field_0x170;
    unsigned int field_0x174;
    unsigned int field_0x178;
    unsigned int field_0x17C;

    void _init()
    {
        ((void(*)(BlockRenderer*))0x02FE5ED8)(this);
    }
    static BlockRenderer *__ct(BlockRenderer *ptr, BlockColors *arg2)
    {
        return ((BlockRenderer*(*)(BlockRenderer*,BlockColors*))0x02FE5FB0)(ptr, arg2);
    }
    static bool canRender(int arg1)
    {
        return ((bool(*)(int))0x02FE60C0)(arg1);
    }
    void getTextureOrMissing(TextureAtlasSprite *arg1)
    {
        ((void(*)(BlockRenderer*,TextureAtlasSprite*))0x02FE6198)(this, arg1);
    }
    void getTexture(BlockState const *arg1, Direction const *arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,Direction const*))0x02FE61C0)(this, arg1, arg2);
    }
    void setShape(AABB const *arg1)
    {
        ((void(*)(BlockRenderer*,AABB const*))0x02FE6244)(this, arg1);
    }
    bool hasFixedTexture()
    {
        return ((bool(*)(BlockRenderer*))0x02FE62E8)(this);
    }
    void renderFaceDown(BlockState const *arg1, double arg2, double arg3, double arg4, TextureAtlasSprite *arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(BlockRenderer*,BlockState const*,double,double,double,TextureAtlasSprite*,float,float,float,float))0x02FE62F8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void renderFaceDown(BlockState const *arg1, double arg2, double arg3, double arg4, TextureAtlasSprite *arg5)
    {
        ((void(*)(BlockRenderer*,BlockState const*,double,double,double,TextureAtlasSprite*))0x02FE6BB0)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void renderFaceUp(BlockState const *arg1, double arg2, double arg3, double arg4, TextureAtlasSprite *arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(BlockRenderer*,BlockState const*,double,double,double,TextureAtlasSprite*,float,float,float,float))0x02FE6D60)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void renderFaceUp(BlockState const *arg1, double arg2, double arg3, double arg4, TextureAtlasSprite *arg5)
    {
        ((void(*)(BlockRenderer*,BlockState const*,double,double,double,TextureAtlasSprite*))0x02FE75FC)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void renderNorth(BlockState const *arg1, double arg2, double arg3, double arg4, TextureAtlasSprite *arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(BlockRenderer*,BlockState const*,double,double,double,TextureAtlasSprite*,float,float,float,float))0x02FE77AC)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void renderNorth(BlockState const *arg1, double arg2, double arg3, double arg4, TextureAtlasSprite *arg5)
    {
        ((void(*)(BlockRenderer*,BlockState const*,double,double,double,TextureAtlasSprite*))0x02FE8084)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void renderSouth(BlockState const *arg1, double arg2, double arg3, double arg4, TextureAtlasSprite *arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(BlockRenderer*,BlockState const*,double,double,double,TextureAtlasSprite*,float,float,float,float))0x02FE8230)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void renderSouth(BlockState const *arg1, double arg2, double arg3, double arg4, TextureAtlasSprite *arg5)
    {
        ((void(*)(BlockRenderer*,BlockState const*,double,double,double,TextureAtlasSprite*))0x02FE8B0C)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void renderWest(BlockState const *arg1, double arg2, double arg3, double arg4, TextureAtlasSprite *arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(BlockRenderer*,BlockState const*,double,double,double,TextureAtlasSprite*,float,float,float,float))0x02FE8CB8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void renderWest(BlockState const *arg1, double arg2, double arg3, double arg4, TextureAtlasSprite *arg5)
    {
        ((void(*)(BlockRenderer*,BlockState const*,double,double,double,TextureAtlasSprite*))0x02FE9590)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void renderEast(BlockState const *arg1, double arg2, double arg3, double arg4, TextureAtlasSprite *arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(BlockRenderer*,BlockState const*,double,double,double,TextureAtlasSprite*,float,float,float,float))0x02FE973C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void renderEast(BlockState const *arg1, double arg2, double arg3, double arg4, TextureAtlasSprite *arg5)
    {
        ((void(*)(BlockRenderer*,BlockState const*,double,double,double,TextureAtlasSprite*))0x02FEA014)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void tesselateCrossTexture(TextureAtlasSprite *arg1, TextureAtlasSprite *arg2, float arg3, float arg4, float arg5, float arg6)
    {
        ((void(*)(BlockRenderer*,TextureAtlasSprite*,TextureAtlasSprite*,float,float,float,float))0x02FEA1C0)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void tesselateCrossTexture(BlockState const *arg1, float arg2, float arg3, float arg4, float arg5)
    {
        ((void(*)(BlockRenderer*,BlockState const*,float,float,float,float))0x02FEA6F0)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void tesselateStemTexture(BlockState const *arg1, float arg2, float arg3, float arg4, float arg5)
    {
        ((void(*)(BlockRenderer*,BlockState const*,float,float,float,float))0x02FEA7EC)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void setShape(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6)
    {
        ((void(*)(BlockRenderer*,float,float,float,float,float,float))0x02FEAC60)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void tesselateRowTexture(BlockState const *arg1, float arg2, float arg3, float arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,float,float,float))0x02FEACD4)(this, arg1, arg2, arg3, arg4);
    }
    void tesselateTorch(BlockState const *arg1, float arg2, float arg3, float arg4, float arg5, float arg6)
    {
        ((void(*)(BlockRenderer*,BlockState const*,float,float,float,float,float))0x02FEB444)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void fjRenderCubes(BlockState const *arg1, BlockRenderer::BoxDesc const *arg2, unsigned int arg3, BlockRenderer::BoxUV const *arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockRenderer::BoxDesc const*,unsigned int,BlockRenderer::BoxUV const*))0x02FEBC8C)(this, arg1, arg2, arg3, arg4);
    }
    void getLightColor(Block *arg1, LevelSource *arg2, BlockPos const &arg3)
    {
        ((void(*)(BlockRenderer*,Block*,LevelSource*,BlockPos const&))0x02FEC444)(this, arg1, arg2, arg3);
    }
    void getTexture(Block *arg1, Direction const *arg2)
    {
        ((void(*)(BlockRenderer*,Block*,Direction const*))0x02FEC624)(this, arg1, arg2);
    }
    void getTexture(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3, Direction const *arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,LevelSource*,BlockPos const&,Direction const*))0x02FEC67C)(this, arg1, arg2, arg3, arg4);
    }
    bool isSolidBlockingAt(LevelSource *arg1, BlockPos const &arg2)
    {
        return ((bool(*)(BlockRenderer*,LevelSource*,BlockPos const&))0x02FEC700)(this, arg1, arg2);
    }
    void getShadeBrightness(LevelSource *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,LevelSource*,BlockPos const&))0x02FEC8AC)(this, arg1, arg2);
    }
    void blend(int arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(BlockRenderer*,int,int,int,int))0x02FEC900)(this, arg1, arg2, arg3, arg4);
    }
    void blend(int arg1, int arg2, int arg3, int arg4, double arg5, double arg6, double arg7, double arg8)
    {
        ((void(*)(BlockRenderer*,int,int,int,int,double,double,double,double))0x02FEC944)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void AOCalculate(Block *arg1, LevelSource *arg2, BlockPos const &arg3, Direction::EDirection arg4, bool arg5, int arg6, bool arg7, float arg8, float arg9, float arg10, bool arg11)
    {
        ((void(*)(BlockRenderer*,Block*,LevelSource*,BlockPos const&,Direction::EDirection,bool,int,bool,float,float,float,bool))0x02FECA44)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11);
    }
    void tesselateBlockInWorldWithAmbienceOcclusionTexLighting(BlockState const *arg1, BlockPos const &arg2, float arg3, float arg4, float arg5, int arg6, bool arg7)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,float,float,float,int,bool))0x02FED918)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    bool hasLightOverride()
    {
        return ((bool(*)(BlockRenderer*))0x02FEEAE0)(this);
    }
    void tesselateBlockInWorld(BlockState const *arg1, BlockPos const &arg2, float arg3, float arg4, float arg5)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,float,float,float))0x02FEEAF4)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void tesselateBlockInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FEFAE8)(this, arg1, arg2);
    }
    void tesselateAnvilPiece(BlockState const *arg1, BlockPos const &arg2, int arg3, float arg4, float arg5, float arg6, float arg7, bool arg8, bool arg9)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,int,float,float,float,float,bool,bool))0x02FEFD00)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void tesselateAnvilInWorld(BlockState const *arg1, BlockPos const &arg2, bool arg3)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,bool))0x02FF01E8)(this, arg1, arg2, arg3);
    }
    void setFixedTexture(TextureAtlasSprite *arg1)
    {
        ((void(*)(BlockRenderer*,TextureAtlasSprite*))0x02FF04C4)(this, arg1);
    }
    void clearFixedTexture()
    {
        ((void(*)(BlockRenderer*))0x02FF04CC)(this);
    }
    void tesselateHopperInWorld(BlockState const *arg1, BlockPos const &arg2, bool arg3)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,bool))0x02FF04D8)(this, arg1, arg2, arg3);
    }
    void renderAllFaces(BlockState const *arg1)
    {
        ((void(*)(BlockRenderer*,BlockState const*))0x02FF15CC)(this, arg1);
    }
    void tesselateEndRodCenter(BlockState const *arg1, float arg2, float arg3, float arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,float,float,float))0x02FF19FC)(this, arg1, arg2, arg3, arg4);
    }
    void tesselateEndRodBase(BlockState const *arg1, float arg2, float arg3, float arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,float,float,float))0x02FF2B00)(this, arg1, arg2, arg3, arg4);
    }
    void tesselateEndRod(BlockState const *arg1, float arg2, float arg3, float arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,float,float,float))0x02FF3C04)(this, arg1, arg2, arg3, arg4);
    }
    void renderBlock(BlockState const *arg1, float arg2, float arg3, bool arg4, bool arg5)
    {
        ((void(*)(BlockRenderer*,BlockState const*,float,float,bool,bool))0x02FF3CB8)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void prepare(LevelSource *arg1)
    {
        ((void(*)(BlockRenderer*,LevelSource*))0x02FF8094)(this, arg1);
    }
    static BlockRenderer *__ct(BlockRenderer *ptr, LevelSource *arg2, int arg3, int arg4, int arg5, unsigned int *arg6)
    {
        return ((BlockRenderer*(*)(BlockRenderer*,LevelSource*,int,int,int,unsigned int*))0x02FF80B0)(ptr, arg2, arg3, arg4, arg5, arg6);
    }
    static BlockRenderer *__ct(BlockRenderer *ptr, LevelSource *arg2)
    {
        return ((BlockRenderer*(*)(BlockRenderer*,LevelSource*))0x02FF81B4)(ptr, arg2);
    }
    BlockRenderer(LevelSource *arg1)
    {
        ((void(*)(BlockRenderer*,LevelSource*))0x02FF81B4)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(BlockRenderer*,bool))0x02FF826C)(this, disposing);
    }
    void setLightOverride(int arg1)
    {
        ((void(*)(BlockRenderer*,int))0x02FF82D8)(this, arg1);
    }
    void clearLightOverride()
    {
        ((void(*)(BlockRenderer*))0x02FF82E0)(this);
    }
    void setFixedShape(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6)
    {
        ((void(*)(BlockRenderer*,float,float,float,float,float,float))0x02FF82EC)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void clearFixedShape()
    {
        ((void(*)(BlockRenderer*))0x02FF8358)(this);
    }
    void tesselateBlockInWorld(BlockState const *arg1, BlockPos const &arg2, int arg3)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,int))0x02FF8364)(this, arg1, arg2, arg3);
    }
    void tesselateTrapDoorInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FF85C0)(this, arg1, arg2);
    }
    void tesselateSlimeBlockInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FF8DF0)(this, arg1, arg2);
    }
    void tesselateTreeInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FF8EB8)(this, arg1, arg2);
    }
    void tesselateQuartzInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FF8F9C)(this, arg1, arg2);
    }
    void tesselateHorizontalDirectionalInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FF90A8)(this, arg1, arg2);
    }
    void getWaterHeight(BlockPos const &arg1, Material *arg2)
    {
        ((void(*)(BlockRenderer*,BlockPos const&,Material*))0x02FF9350)(this, arg1, arg2);
    }
    void tesselateWaterInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FF9700)(this, arg1, arg2);
    }
    void tesselateCactusInWorld(BlockState const *arg1, BlockPos const &arg2, float arg3, float arg4, float arg5)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,float,float,float))0x02FFADDC)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void tesselateCactusInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FFB7A0)(this, arg1, arg2);
    }
    void tesselateCrossInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FFB8E0)(this, arg1, arg2);
    }
    void tesselateSunflowerCrossTexture(BlockState const *arg1, float arg2, float arg3, float arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,float,float,float))0x02FFBBA8)(this, arg1, arg2, arg3, arg4);
    }
    void tesselateSunflowerDirTexture(BlockState const *arg1, float arg2, float arg3, float arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,float,float,float))0x02FFC05C)(this, arg1, arg2, arg3, arg4);
    }
    void tesselateDoublePlantInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FFC500)(this, arg1, arg2);
    }
    void tesselateKelpInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FFC968)(this, arg1, arg2);
    }
    void tessellateCoralFanInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FFCD50)(this, arg1, arg2);
    }
    void tessellateCoralFanHangInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FFDCD8)(this, arg1, arg2);
    }
    void tesselateStemDirTexture(BlockState const *arg1, Direction const *arg2, float arg3, float arg4, float arg5, float arg6)
    {
        ((void(*)(BlockRenderer*,BlockState const*,Direction const*,float,float,float,float))0x02FFEBD0)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void tesselateStemInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FFF0F0)(this, arg1, arg2);
    }
    void tesselateLilypadInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FFF404)(this, arg1, arg2);
    }
    void tesselateRowInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FFFA2C)(this, arg1, arg2);
    }
    void tesselateTorchInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FFFB88)(this, arg1, arg2);
    }
    void tesselateFireInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x02FFFE04)(this, arg1, arg2);
    }
    void tesselateDustInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x030015D4)(this, arg1, arg2);
    }
    void tesselateLadderInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03003634)(this, arg1, arg2);
    }
    void tesselateDoorInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03003DE8)(this, arg1, arg2);
    }
    void tesselateRailInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03004784)(this, arg1, arg2);
    }
    void tesselateStairsInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03004E94)(this, arg1, arg2);
    }
    void tesselateEggInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03004F64)(this, arg1, arg2);
    }
    void tesselateFenceInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03005A8C)(this, arg1, arg2);
    }
    void tesselateWallInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x0300600C)(this, arg1, arg2);
    }
    void tesselateLeverInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x030064FC)(this, arg1, arg2);
    }
    void tesselateTripwireSourceInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03007784)(this, arg1, arg2);
    }
    void tesselateTripwireInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03009B30)(this, arg1, arg2);
    }
    void tesselateBedInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x0300AE30)(this, arg1, arg2);
    }
    void tesselateDiodeInWorld(BlockState const *arg1, BlockPos const &arg2, Direction const *arg3)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,Direction const*))0x0300BE60)(this, arg1, arg2, arg3);
    }
    void tesselateDiodeInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x0300C388)(this, arg1, arg2);
    }
    void tesselateRepeaterInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x0300C438)(this, arg1, arg2);
    }
    void tesselateComparatorInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x0300CD84)(this, arg1, arg2);
    }
    void tesselatePistonBaseInWorld(BlockState const *arg1, BlockPos const &arg2, bool arg3, BlockState const *arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,bool,BlockState const*))0x0300D25C)(this, arg1, arg2, arg3, arg4);
    }
    void renderPistonArmUpDown(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8)
    {
        ((void(*)(BlockRenderer*,float,float,float,float,float,float,float,float))0x0300D908)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void renderPistonArmNorthSouth(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8)
    {
        ((void(*)(BlockRenderer*,float,float,float,float,float,float,float,float))0x0300DBB8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void renderPistonArmEastWest(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8)
    {
        ((void(*)(BlockRenderer*,float,float,float,float,float,float,float,float))0x0300DE68)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void tesselatePistonExtensionInWorld(BlockState const *arg1, BlockPos const &arg2, bool arg3, BlockState const *arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,bool,BlockState const*))0x0300E118)(this, arg1, arg2, arg3, arg4);
    }
    void tesselateThinFenceInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x0300F178)(this, arg1, arg2);
    }
    void tesselateVineInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x030114B4)(this, arg1, arg2);
    }
    void tesselateFenceGateInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x030121AC)(this, arg1, arg2);
    }
    void tesselateCauldronInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x0301331C)(this, arg1, arg2);
    }
    void tesselateFlowerPotInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03013CC0)(this, arg1, arg2);
    }
    void tesselateAnvilInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x0301535C)(this, arg1, arg2);
    }
    void tesselateBrewingStandInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03015518)(this, arg1, arg2);
    }
    void tesselateAirPortalFrameInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03015DDC)(this, arg1, arg2);
    }
    void tesselateCocoaInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x030160B0)(this, arg1, arg2);
    }
    void tesselateBeaconInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03017034)(this, arg1, arg2);
    }
    void tesselateHopperInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x030172E4)(this, arg1, arg2);
    }
    void tesselateEndRodInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x030174B8)(this, arg1, arg2);
    }
    void tesselateChorusFlowerInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03017608)(this, arg1, arg2);
    }
    void tesselateChorusPlantInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x030178D0)(this, arg1, arg2);
    }
    void tesselateObserverInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03018010)(this, arg1, arg2);
    }
    void tesselateTurtleEgg(BlockState const *arg1, BlockPos const &arg2, float arg3, float arg4, float arg5)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,float,float,float))0x03018344)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void tesselateTurtleEggInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x03019F40)(this, arg1, arg2);
    }
    void tessellateSeagrassInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x0301A158)(this, arg1, arg2);
    }
    void tessellateIndividualSeaPickleInWorld(BlockState const *arg1, BlockPos const &arg2, double arg3, Vec3 const *arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,double,Vec3 const*))0x0301AA34)(this, arg1, arg2, arg3, arg4);
    }
    void tessellateSeaPickleInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x0301C1B0)(this, arg1, arg2);
    }
    void tesselateCommandBlockInWorld(BlockState const *arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&))0x0301C590)(this, arg1, arg2);
    }
    void tesselateInWorld(BlockState const *arg1, BlockPos const &arg2, BlockState const *arg3, mc_boost::shared_ptr<BlockEntity> arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,BlockState const*,mc_boost::shared_ptr<BlockEntity>))0x0301C900)(this, arg1, arg2, arg3, arg4);
    }
    void tesselateInWorldFixedTexture(BlockState const *arg1, BlockPos const &arg2, TextureAtlasSprite *arg3)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,TextureAtlasSprite*))0x0301D860)(this, arg1, arg2, arg3);
    }
    void tesselateInWorldNoCulling(BlockState const *arg1, BlockPos const &arg2, BlockState const *arg3, mc_boost::shared_ptr<BlockEntity> arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,BlockState const*,mc_boost::shared_ptr<BlockEntity>))0x0301D978)(this, arg1, arg2, arg3, arg4);
    }
    void tesselatePistonBaseForceExtended(BlockState const *arg1, BlockPos const &arg2, BlockState const *arg3)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,BlockState const*))0x0301DA80)(this, arg1, arg2, arg3);
    }
    void tesselatePistonArmNoCulling(BlockState const *arg1, BlockPos const &arg2, bool arg3, BlockState const *arg4)
    {
        ((void(*)(BlockRenderer*,BlockState const*,BlockPos const&,bool,BlockState const*))0x0301DACC)(this, arg1, arg2, arg3, arg4);
    }
    void renderBlock(BlockState const *arg1, Level *arg2, BlockPos const &arg3)
    {
        ((void(*)(BlockRenderer*,BlockState const*,Level*,BlockPos const&))0x0301DB14)(this, arg1, arg2, arg3);
    }
    void renderCube(BlockState const *arg1, float arg2)
    {
        ((void(*)(BlockRenderer*,BlockState const*,float))0x0301DE9C)(this, arg1, arg2);
    }
};
MC_CHECK_SIZE(BlockRenderer, 0x180);

} // namespace mc
