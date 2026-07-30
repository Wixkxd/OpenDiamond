#pragma once

#include "../internal/std/string.hpp"
#include "../world/level/Level.hpp"
#include "../util/BlockPos.hpp"
#include "../util/Direction.hpp"
#include "../util/Random.hpp"
#include "../util/InteractionHand.hpp"
#include "../util/mth/AABB.hpp"
#include "Block.hpp"


namespace mc {
    class BlockState;
    class Shape;
    class Explosion;
    class Rotation;
    class Mirror;
    class IconRegister;
}

namespace mc {

class StairBlock : public Block {
public:
    class Shape {
    public:
        void getId() {
            ((void(*)(Shape*))0x02926180)(this);
        }
        static Shape *__ct(void *ptr, const mstd::wstring &arg2, int arg3) {
            return ((Shape*(*)(void*,const mstd::wstring&,int))0x029298F0)(ptr, arg2, arg3);
        }
        Shape(const mstd::wstring &arg1, int arg2) {
            ((void(*)(Shape*,const mstd::wstring&,int))0x029298F0)(this, arg1, arg2);
        }
        void toString() {
            ((void(*)(Shape*))0x02929994)(this);
        }
        void getSerializedName() {
            ((void(*)(Shape*))0x02929A0C)(this);
        }
    };
    class Half {
    public:
        static Half *__ct(void *ptr, const mstd::wstring &arg2) {
            return ((Half*(*)(void*,const mstd::wstring&))0x0292976C)(ptr, arg2);
        }
        Half(const mstd::wstring &arg1) {
            ((void(*)(Half*,const mstd::wstring&))0x0292976C)(this, arg1);
        }
        void toString() {
            ((void(*)(Half*))0x02929800)(this);
        }
        void getSerializedName() {
            ((void(*)(Half*))0x02929878)(this);
        }
    };

    static void blockStaticCtor() {
        ((void(*)())0x029258E8)();
    }
    // static StairBlock *__ct(void *ptr, BlockState const *arg2) {
    //     return ((StairBlock*(*)(void*,BlockState const*))0x02925BD8)(ptr, arg2);
    // }
    // StairBlock(BlockState const *arg1) {
    //     ((void(*)(StairBlock*,BlockState const*))0x02925BD8)(this, arg1);
    // }
    void addCollisionAABBs(BlockState const *arg1, Level *arg2, BlockPos const &arg3, AABB const *arg4, std::vector<AABB*, std::allocator<AABB*>> *arg5, mc_boost::shared_ptr<Entity> arg6, bool arg7) {
        ((void(*)(StairBlock*,BlockState const*,Level*,BlockPos const&,AABB const*,std::vector<AABB*>*,mc_boost::shared_ptr<Entity>,bool))0x02925EA8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    static void getStepAABB(BlockState const *arg1) {
        ((void(*)(BlockState const*))0x02925F80)(arg1);
    }
    static void getCornerAABB(BlockState const *arg1) {
        ((void(*)(BlockState const*))0x02926188)(arg1);
    }
    void getBlockFaceShape(LevelSource *arg1, BlockState const *arg2, BlockPos const &arg3, Direction const *arg4) {
        ((void(*)(StairBlock*,LevelSource*,BlockState const*,BlockPos const&,Direction const*))0x02926534)(this, arg1, arg2, arg3, arg4);
    }
    void getSpawnResourcesAuxValue(BlockState const *arg1) {
        ((void(*)(StairBlock*,BlockState const*))0x02926788)(this, arg1);
    }
    void getShapes(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3) {
        ((void(*)(StairBlock*,BlockState const*,LevelSource*,BlockPos const&))0x02926790)(this, arg1, arg2, arg3);
    }
    bool isSolidRender(BlockState const *arg1) {
        return ((bool(*)(StairBlock*,BlockState const*))0x02926978)(this, arg1);
    }
    bool isCubeShaped(BlockState const *arg1) {
        return ((bool(*)(StairBlock*,BlockState const*))0x02926980)(this, arg1);
    }
    void addLights(Level *arg1, BlockPos const &arg2) {
        ((void(*)(StairBlock*,Level*,BlockPos const&))0x02926988)(this, arg1, arg2);
    }
    void animateTick(BlockState const *arg1, Level *arg2, BlockPos const &arg3, Random *arg4) {
        ((void(*)(StairBlock*,BlockState const*,Level*,BlockPos const&,Random*))0x0292699C)(this, arg1, arg2, arg3, arg4);
    }
    void attack(Level *arg1, BlockPos const &arg2, mc_boost::shared_ptr<Player> arg3) {
        ((void(*)(StairBlock*,Level*,BlockPos const&,mc_boost::shared_ptr<Player>))0x029269B0)(this, arg1, arg2, arg3);
    }
    void destroy(Level *arg1, BlockPos const &arg2, BlockState const *arg3) {
        ((void(*)(StairBlock*,Level*,BlockPos const&,BlockState const*))0x02926AA8)(this, arg1, arg2, arg3);
    }
    void getLightColor(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3, int arg4) {
        ((void(*)(StairBlock*,BlockState const*,LevelSource*,BlockPos const&,int))0x02926ABC)(this, arg1, arg2, arg3, arg4);
    }
    void getExplosionResistance(mc_boost::shared_ptr<Entity> arg1) {
        ((void(*)(StairBlock*,mc_boost::shared_ptr<Entity>))0x02926AD0)(this, arg1);
    }
    void getRenderLayer() {
        ((void(*)(StairBlock*))0x02926BE8)(this);
    }
    void getTickDelay(Level *arg1) {
        ((void(*)(StairBlock*,Level*))0x02926BFC)(this, arg1);
    }
    void getOutlineAABB(BlockState const *arg1, Level *arg2, BlockPos const &arg3) {
        ((void(*)(StairBlock*,BlockState const*,Level*,BlockPos const&))0x02926C10)(this, arg1, arg2, arg3);
    }
    void handleEntityInside(Level *arg1, BlockPos const &arg2, mc_boost::shared_ptr<Entity> arg3, Vec3 *arg4) {
        ((void(*)(StairBlock*,Level*,BlockPos const&,mc_boost::shared_ptr<Entity>,Vec3*))0x02926C2C)(this, arg1, arg2, arg3, arg4);
    }
    void mayPick() {
        ((void(*)(StairBlock*))0x02926D34)(this);
    }
    void mayPick(BlockState const *arg1, bool arg2) {
        ((void(*)(StairBlock*,BlockState const*,bool))0x02926D48)(this, arg1, arg2);
    }
    void mayPlace(Level *arg1, BlockPos const &arg2) {
        ((void(*)(StairBlock*,Level*,BlockPos const&))0x02926D5C)(this, arg1, arg2);
    }
    void onPlace(Level *arg1, BlockPos const &arg2, BlockState const *arg3) {
        ((void(*)(StairBlock*,Level*,BlockPos const&,BlockState const*))0x02926D70)(this, arg1, arg2, arg3);
    }
    void onRemove(Level *arg1, BlockPos const &arg2, BlockState const *arg3) {
        ((void(*)(StairBlock*,Level*,BlockPos const&,BlockState const*))0x02926E00)(this, arg1, arg2, arg3);
    }
    void prepareRender(Level *arg1, BlockPos const &arg2) {
        ((void(*)(StairBlock*,Level*,BlockPos const&))0x02926E14)(this, arg1, arg2);
    }
    void stepOn(Level *arg1, BlockPos const &arg2, mc_boost::shared_ptr<Entity> arg3) {
        ((void(*)(StairBlock*,Level*,BlockPos const&,mc_boost::shared_ptr<Entity>))0x02926E28)(this, arg1, arg2, arg3);
    }
    void tick(Level *arg1, BlockPos const &arg2, BlockState const *arg3, Random *arg4) {
        ((void(*)(StairBlock*,Level*,BlockPos const&,BlockState const*,Random*))0x02926F20)(this, arg1, arg2, arg3, arg4);
    }
    void use(Level *arg1, BlockPos const &arg2, BlockState const *arg3, mc_boost::shared_ptr<Player> arg4, InteractionHand::EInteractionHand arg5, Direction const *arg6, float arg7, float arg8, float arg9, bool arg10) {
        ((void(*)(StairBlock*,Level*,BlockPos const&,BlockState const*,mc_boost::shared_ptr<Player>,InteractionHand::EInteractionHand,Direction const*,float,float,float,bool))0x02926F34)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10);
    }
    void wasExploded(Level *arg1, BlockPos const &arg2, Explosion *arg3) {
        ((void(*)(StairBlock*,Level*,BlockPos const&,Explosion*))0x02927084)(this, arg1, arg2, arg3);
    }
    bool isTopSolidBlocking(BlockState const *arg1) {
        return ((bool(*)(StairBlock*,BlockState const*))0x02927098)(this, arg1);
    }
    void getMapColor(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3) {
        ((void(*)(StairBlock*,BlockState const*,LevelSource*,BlockPos const&))0x02927118)(this, arg1, arg2, arg3);
    }
    void getStateForPlacement(Level *arg1, BlockPos const &arg2, Direction const *arg3, float arg4, float arg5, float arg6, int arg7, mc_boost::shared_ptr<LivingEntity> arg8) {
        ((void(*)(StairBlock*,Level*,BlockPos const&,Direction const*,float,float,float,int,mc_boost::shared_ptr<LivingEntity>))0x02927134)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void _neighboringBlockCheckForCreatingBarrierInDirection(LevelSource *arg1, BlockPos const &arg2, BlockState const *arg3, Direction const *arg4) {
        ((void(*)(StairBlock*,LevelSource*,BlockPos const&,BlockState const*,Direction const*))0x029274D0)(this, arg1, arg2, arg3, arg4);
    }
    void liquidCanFlowIntoFromDirection(LevelSource *arg1, BlockPos const &arg2, Direction const *arg3) {
        ((void(*)(StairBlock*,LevelSource*,BlockPos const&,Direction const*))0x029275D0)(this, arg1, arg2, arg3);
    }
    void clip(BlockState const *arg1, Level *arg2, BlockPos const &arg3, Vec3 *arg4, Vec3 *arg5) {
        ((void(*)(StairBlock*,BlockState const*,Level*,BlockPos const&,Vec3*,Vec3*))0x029281E0)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void getBlockState(int arg1) {
        ((void(*)(StairBlock*,int))0x02928378)(this, arg1);
    }
    void convertBlockStateToLegacyData(BlockState const *arg1) {
        ((void(*)(StairBlock*,BlockState const*))0x02928568)(this, arg1);
    }
    static bool isStairs(BlockState const *arg1) {
        return ((bool(*)(BlockState const*))0x02928660)(arg1);
    }
    static bool canTakeShape(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3, Direction const *arg4) {
        return ((bool(*)(BlockState const*,LevelSource*,BlockPos const&,Direction const*))0x029286C8)(arg1, arg2, arg3, arg4);
    }
    static void getStairsShape(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3) {
        ((void(*)(BlockState const*,LevelSource*,BlockPos const&))0x02928874)(arg1, arg2, arg3);
    }
    void fillVirtualBlockStateProperties(BlockState const *arg1, LevelSource *arg2, BlockPos const &arg3) {
        ((void(*)(StairBlock*,BlockState const*,LevelSource*,BlockPos const&))0x02928D30)(this, arg1, arg2, arg3);
    }
    static bool isStairs(int arg1) {
        return ((bool(*)(int))0x02928DF8)(arg1);
    }
    void rotate(BlockState const *arg1, Rotation *arg2) {
        ((void(*)(StairBlock*,BlockState const*,Rotation*))0x02928E88)(this, arg1, arg2);
    }
    void mirror(BlockState const *arg1, Mirror *arg2) {
        ((void(*)(StairBlock*,BlockState const*,Mirror*))0x02928F7C)(this, arg1, arg2);
    }
    void createBlockStateDefinition() {
        ((void(*)(StairBlock*))0x02929664)(this);
    }
    void getTexture(Direction const *arg1, BlockState const *arg2) {
        ((void(*)(StairBlock*,Direction const*,BlockState const*))0x02929744)(this, arg1, arg2);
    }
    void registerIcons(IconRegister *arg1) {
        ((void(*)(StairBlock*,IconRegister*))0x02929760)(this, arg1);
    }
    void getRenderShape(BlockState const *arg1) {
        ((void(*)(StairBlock*,BlockState const*))0x02929764)(this, arg1);
    }
    // void __dt(bool disposing = true) {
    //     ((void(*)(StairBlock*,bool))0x0297C53C)(this, disposing);
    // }
    // ~StairBlock() {
    //     ((void(*)(StairBlock*))0x0297C53C)(this);
    // }
};

}