#pragma once

#include <libs/mc/world/level/material/PushReaction.hpp>
#include <libs/mc/util/BlockPos.hpp>
#include <libs/mc/util/Direction.hpp>
#include "Block.hpp"
#include "SoundType.hpp"

#include <cmath>

// Forward declaration
namespace mc {
    class Material;
    class IconRegister;
    class BlockTooltipDataHolder;
    class Rotation;
    class Mirror;
    class BlockState;
    class LevelSource;
}

namespace mc {

class DoorBlock : public Block {
public:
    class DoorHalf {
    public:
        unsigned int toString() {
            return ((unsigned int(*)(DoorHalf*))0x022B6CD4)(this);
        }
        unsigned int getSerializedName() {
            return ((unsigned int(*)(DoorHalf*))0x022B6CE4)(this);
        }
    };
    class HingeSide {
    public:
        unsigned int toString() {
            return ((unsigned int(*)(HingeSide*))0x022B6D9C)(this);
        }
        unsigned int getSerializedName() {
            return ((unsigned int(*)(HingeSide*))0x022B6DAC)(this);
        }
    };
    static unsigned int blockStaticCtor() {
        return ((unsigned int(*)())0x022B332C)();
    }
    // DoorBlock(Material *arg1) : Block(arg1) {
    //     ((void(*)(DoorBlock*,Material*))0x022B35B8)(this, arg1);
    // }
    unsigned int getShape(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3) {
        return ((unsigned int(*)(DoorBlock*,BlockState const*,LevelSource*,BlockPos const&))0x022B38D8)(this, arg1, arg2, arg3);
    }
    unsigned int getName() {
        return ((unsigned int(*)(DoorBlock*))0x022B3B00)(this);
    }
    bool isSolidRender(BlockState const *arg1) {
        return ((bool(*)(DoorBlock*,BlockState const*))0x022B3BC0)(this, arg1);
    }
    static bool isOpenFromData(int arg1) {
        return ((bool(*)(int))0x022B3BC8)(arg1);
    }
    static bool isUpperFromData(int arg1) {
        return ((bool(*)(int))0x022B3BD0)(arg1);
    }
    static unsigned int getLowerData(int arg1) {
        return ((unsigned int(*)(int))0x022B3BD8)(arg1);
    }
    static unsigned int getCompositeData(LevelSource *arg1, BlockPos const &arg2) {
        return ((unsigned int(*)(LevelSource*,BlockPos const&))0x022B3BE0)(arg1, arg2);
    }
    bool isPathfindable(LevelSource *arg1, BlockPos const &arg2) {
        return ((bool(*)(DoorBlock*,LevelSource*,BlockPos const&))0x022B3DE0)(this, arg1, arg2);
    }
    bool isCubeShaped(BlockState const *arg1) {
        return ((bool(*)(DoorBlock*,BlockState const*))0x022B3E24)(this, arg1);
    }
    unsigned int getCloseSound() {
        return ((unsigned int(*)(DoorBlock*))0x022B3E2C)(this);
    }
    unsigned int getOpenSound() {
        return ((unsigned int(*)(DoorBlock*))0x022B3E4C)(this);
    }
    unsigned int getMapColor(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3) {
        return ((unsigned int(*)(DoorBlock*,BlockState const*,LevelSource*,BlockPos const&))0x022B3E6C)(this, arg1, arg2, arg3);
    }
    unsigned int TestUse() {
        return ((unsigned int(*)(DoorBlock*))0x022B414C)(this);
    }
    unsigned int use(Level *arg1, BlockPos const &arg2, BlockState const *arg3, mc_boost::shared_ptr<Player> arg4, InteractionHand::EInteractionHand arg5, Direction const *arg6, float arg7, float arg8, float arg9, bool arg10) {
        return ((unsigned int(*)(DoorBlock*,Level*,BlockPos const&,BlockState const*,mc_boost::shared_ptr<Player>,InteractionHand::EInteractionHand,Direction const*,float,float,float,bool))0x022B4164)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10);
    }
    unsigned int setOpen(Level *arg1, BlockPos const &arg2, bool arg3) {
        return ((unsigned int(*)(DoorBlock*,Level*,BlockPos const&,bool))0x022B469C)(this, arg1, arg2, arg3);
    }
    bool CanSurvive(BlockState const *arg1) {
        return ((bool(*)(DoorBlock*,BlockState const*))0x022B4A68)(this, arg1);
    }
    unsigned int neighborChanged(BlockState const *arg1, Level *arg2, BlockPos const &arg3, Block *arg4, BlockPos const &arg5) {
        return ((unsigned int(*)(DoorBlock*,BlockState const*,Level*,BlockPos const&,Block*,BlockPos const&))0x022B4AEC)(this, arg1, arg2, arg3, arg4, arg5);
    }
    unsigned int getItem() {
        return ((unsigned int(*)(DoorBlock*))0x022B50D8)(this);
    }
    unsigned int getResource(BlockState const *arg1, Random *arg2, int arg3) {
        return ((unsigned int(*)(DoorBlock*,BlockState const*,Random*,int))0x022B518C)(this, arg1, arg2, arg3);
    }
    unsigned int mayPlace(Level *arg1, BlockPos const &arg2) {
        return ((unsigned int(*)(DoorBlock*,Level*,BlockPos const&))0x022B519C)(this, arg1, arg2);
    }
    PushReaction getPistonPushReaction(BlockState const *arg1) {
        return ((PushReaction(*)(DoorBlock*,BlockState const*))0x022B52AC)(this, arg1);
    }
    unsigned int getCloneItemInstance(Level *arg1, BlockPos const &arg2, BlockState const *arg3) {
        return ((unsigned int(*)(DoorBlock*,Level*,BlockPos const&,BlockState const*))0x022B52B4)(this, arg1, arg2, arg3);
    }
    unsigned int playerWillDestroy(Level *arg1, BlockPos const &arg2, BlockState const *arg3, mc_boost::shared_ptr<Player> arg4) {
        return ((unsigned int(*)(DoorBlock*,Level*,BlockPos const&,BlockState const*,mc_boost::shared_ptr<Player>))0x022B5610)(this, arg1, arg2, arg3, arg4);
    }
    unsigned int getRenderLayer() {
        return ((unsigned int(*)(DoorBlock*))0x022B5868)(this);
    }
    unsigned int fillVirtualBlockStateProperties(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3) {
        return ((unsigned int(*)(DoorBlock*,BlockState const*,LevelSource*,BlockPos const&))0x022B5870)(this, arg1, arg2, arg3);
    }
    unsigned int getBlockState(int arg1) {
        return ((unsigned int(*)(DoorBlock*,int))0x022B5C3C)(this, arg1);
    }
    unsigned int convertBlockStateToLegacyData(BlockState const *arg1) {
        return ((unsigned int(*)(DoorBlock*,BlockState const*))0x022B6068)(this, arg1);
    }
    unsigned int GetInteractTooltip(BlockTooltipDataHolder const &arg1) {
        return ((unsigned int(*)(DoorBlock*,BlockTooltipDataHolder const&))0x022B6268)(this, arg1);
    }
    unsigned int rotate(BlockState const *arg1, Rotation *arg2) {
        return ((unsigned int(*)(DoorBlock*,BlockState const*,Rotation*))0x022B634C)(this, arg1, arg2);
    }
    unsigned int mirror(BlockState const *arg1, Mirror *arg2) {
        return ((unsigned int(*)(DoorBlock*,BlockState const*,Mirror*))0x022B6498)(this, arg1, arg2);
    }
    static bool isOpen(LevelSource *arg1, BlockPos const &arg2) {
        return ((bool(*)(LevelSource*,BlockPos const&))0x022B656C)(arg1, arg2);
    }
    static unsigned int getFacingFromData(int arg1) {
        return ((unsigned int(*)(int))0x022B65A8)(arg1);
    }
    static unsigned int getFacing(LevelSource *arg1, BlockPos const &arg2) {
        return ((unsigned int(*)(LevelSource*,BlockPos const&))0x022B65E8)(arg1, arg2);
    }
    unsigned int createBlockStateDefinition() {
        return ((unsigned int(*)(DoorBlock*))0x022B6624)(this);
    }
    unsigned int getBlockFaceShape(LevelSource *arg1, BlockState const *arg2, BlockPos const &arg3, Direction const *arg4) {
        return ((unsigned int(*)(DoorBlock*,LevelSource*,BlockState const*,BlockPos const&,Direction const*))0x022B671C)(this, arg1, arg2, arg3, arg4);
    }
    static bool isDoor(Block *arg1) {
        return ((bool(*)(Block*))0x022B6724)(arg1);
    }
    unsigned int getTexture(Direction const *arg1, BlockState const *arg2) {
        return ((unsigned int(*)(DoorBlock*,Direction const*,BlockState const*))0x022B6794)(this, arg1, arg2);
    }
    unsigned int getTexture(LevelSource *arg1, BlockPos const &arg2, Direction const *arg3, BlockState const *arg4) {
        return ((unsigned int(*)(DoorBlock*,LevelSource*,BlockPos const&,Direction const*,BlockState const*))0x022B679C)(this, arg1, arg2, arg3, arg4);
    }
    unsigned int registerIcons(IconRegister *arg1) {
        return ((unsigned int(*)(DoorBlock*,IconRegister*))0x022B6A88)(this, arg1);
    }
    unsigned int getRenderShape(BlockState const *arg1) {
        return ((unsigned int(*)(DoorBlock*,BlockState const*))0x022B6CCC)(this, arg1);
    }
    ~DoorBlock() {
        ((void(*)(DoorBlock*))0x0230469C)(this);
    }
};

}