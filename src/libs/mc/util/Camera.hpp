#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mc
{

class Entity;
class LivingEntity;
class Player;
class Vec3;

class Camera
{
public:
    static void prepare(mc_boost::shared_ptr<Player> arg1, bool arg2)
    {
        ((void(*)(mc_boost::shared_ptr<Player>,bool))0x0302A838)(arg1, arg2);
    }
    static Vec3 *getCameraPos(mc_boost::shared_ptr<Entity> arg1, double arg2)
    {
        return ((Vec3*(*)(mc_boost::shared_ptr<Entity>,double))0x0302AC44)(arg1, arg2);
    }
    static void getCameraBlockPos(mc_boost::shared_ptr<LivingEntity> arg1, double arg2)
    {
        ((void(*)(mc_boost::shared_ptr<LivingEntity>,double))0x0302AEE8)(arg1, arg2);
    }
    static void getBlockAt(Level *arg1, mc_boost::shared_ptr<Entity> arg2, float arg3)
    {
        ((void(*)(Level*,mc_boost::shared_ptr<Entity>,float))0x0302B024)(arg1, arg2, arg3);
    }
    static void UpdatePlayerOffsets(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<Player>))0x0302B2EC)(arg1);
    }
};

}
