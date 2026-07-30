#pragma once

#include <cmath>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/util/BlockPos.hpp>
#include <libs/mc/util/Direction.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/util/Random.hpp>
#include "Block.hpp"

// Forward declaration
namespace mc {
    class Material;
    class IconRegister;
    class MaterialColor;
    class BlockTooltipDataHolder;
    class Rotation;
    class Mirror;
    class BlockState;
    class LevelSource;
}

namespace mc {

class HalfSlabBlock : public Block {
public:
    class Half {
    public:
        static Half *__ct(void *ptr, const mstd::wstring &arg2) {
            return ((Half*(*)(void*,const mstd::wstring&))0x02483BF0)(ptr, arg2);
        }
        Half(const mstd::wstring &arg1) {
            ((void(*)(Half*,const mstd::wstring&))0x02483BF0)(this, arg1);
        }
        bool toString() {
            return ((bool(*)(Half*))0x02483C84)(this);
        }
        bool getSerializedName() {
            return ((bool(*)(Half*))0x02483CFC)(this);
        }
    };

    static bool blockStaticCtor() {
        return ((bool(*)())0x02482C74)();
    }
    bool DerivedInit() {
        return ((bool(*)(HalfSlabBlock*))0x02482DC4)(this);
    }
    bool _init() {
        return ((bool(*)(HalfSlabBlock*))0x02482E2C)(this);
    }
    // static HalfSlabBlock *__ct(void *ptr, Material *arg2) {
    //     return ((HalfSlabBlock*(*)(void*,Material*))0x02482E48)(ptr, arg2);
    // }
    // HalfSlabBlock(Material *arg1) {
    //     ((void(*)(HalfSlabBlock*,Material*))0x02482E48)(this, arg1);
    // }
    // static HalfSlabBlock *__ct(void *ptr, Material *arg2, MaterialColor const *arg3) {
    //     return ((HalfSlabBlock*(*)(void*,Material*,MaterialColor const*))0x02482ED8)(ptr, arg2, arg3);
    // }
    // HalfSlabBlock(Material *arg1, MaterialColor const *arg2) {
    //     ((void(*)(HalfSlabBlock*,Material*,MaterialColor const*))0x02482ED8)(this, arg1, arg2);
    // }
    bool isSilkTouchable() {
        return ((bool(*)(HalfSlabBlock*))0x02482F78)(this);
    }
    bool getShape(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3) {
        return ((bool(*)(HalfSlabBlock*,BlockState const*,LevelSource*,BlockPos const&))0x02482F80)(this, arg1, arg2, arg3);
    }
    bool isTopSolidBlocking(BlockState const *arg1) {
        return ((bool(*)(HalfSlabBlock*,BlockState const*))0x02483058)(this, arg1);
    }
    bool getBlockFaceShape(LevelSource *arg1, BlockState const *arg2, BlockPos const &arg3, Direction const *arg4) {
        return ((bool(*)(HalfSlabBlock*,LevelSource*,BlockState const*,BlockPos const&,Direction const*))0x02483118)(this, arg1, arg2, arg3, arg4);
    }
    bool isSolidRender(BlockState const *arg1) {
        return ((bool(*)(HalfSlabBlock*,BlockState const*))0x02483254)(this, arg1);
    }
    bool getStateForPlacement(Level *arg1, BlockPos const &arg2, Direction const *arg3, float arg4, float arg5, float arg6, int arg7, mc_boost::shared_ptr<LivingEntity> arg8) {
        return ((bool(*)(HalfSlabBlock*,Level*,BlockPos const&,Direction const*,float,float,float,int,mc_boost::shared_ptr<LivingEntity>))0x02483264)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    int getResourceCount(Random *arg1) {
        return ((int(*)(HalfSlabBlock*,Random*))0x024834D4)(this, arg1);
    }
    bool isCubeShaped(BlockState const *arg1) {
        return ((bool(*)(HalfSlabBlock*,BlockState const*))0x0248351C)(this, arg1);
    }
    static bool isHalfSlab(Block *arg1) {
        return ((bool(*)(Block*))0x0248352C)(arg1);
    }
    static bool isHalfSlab(BlockState const *arg1) {
        return ((bool(*)(BlockState const*))0x0248358C)(arg1);
    }
    bool shouldRenderFace(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3, Direction const *arg4) {
        return ((bool(*)(HalfSlabBlock*,BlockState const*,LevelSource*,BlockPos const&,Direction const*))0x024835C8)(this, arg1, arg2, arg3, arg4);
    }
    bool isPathfindable(LevelSource *arg1, BlockPos const &arg2) {
        return ((bool(*)(HalfSlabBlock*,LevelSource*,BlockPos const&))0x024838F4)(this, arg1, arg2);
    }
    bool isSlabBlock() {
        return ((bool(*)(HalfSlabBlock*))0x02483A0C)(this);
    }
    static bool isFullSlab(Block *arg1) {
        return ((bool(*)(Block*))0x02483A14)(arg1);
    }
    static bool GetDoubleSlabBlockFromSlab(Block *arg1) {
        return ((bool(*)(Block*))0x02483A74)(arg1);
    }
    bool liquidCanFlowIntoFromDirection(LevelSource *arg1, BlockPos const &arg2, Direction const *arg3) {
        return ((bool(*)(HalfSlabBlock*,LevelSource*,BlockPos const&,Direction const*))0x02483B04)(this, arg1, arg2, arg3);
    }
    static bool isBottomSlab(int arg1) {
        return ((bool(*)(int))0x02483BE0)(arg1);
    }
    void __dt(bool disposing = true) {
        ((void(*)(HalfSlabBlock*,bool))0x0252C18C)(this, disposing);
    }
    ~HalfSlabBlock() {
        ((void(*)(HalfSlabBlock*))0x0252C18C)(this);
    }
};

}