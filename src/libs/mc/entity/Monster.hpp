#pragma once

#include "PathfinderMob.hpp"


namespace mc_boost
{

template<typename T>
class shared_ptr;

} // namespace mc_boost

namespace mc
{

class Level;
class DamageSource;
class Entity;
class BlockPos;
class Player;

class Monster : public PathfinderMob
{
public:
    static Monster *__ct(void *ptr, Level *arg1)
    {
        return ((Monster*(*)(void*,Level*))0x02696154)(ptr, arg1);
    }
    ~Monster()
    {
        ((void(*)(Monster*))0x026C2A0C)(this);
    }
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x020B2364)();
    }
    void getSoundSource()
    {
        ((void(*)(Monster*))0x026961F0)(this);
    }
    void aiStep()
    {
        ((void(*)(Monster*))0x026961F8)(this);
    }
    void tick()
    {
        ((void(*)(Monster*))0x02696274)(this);
    }
    void getSwimSound()
    {
        ((void(*)(Monster*))0x026963A4)(this);
    }
    void getSwimSplashSound()
    {
        ((void(*)(Monster*))0x026963B0)(this);
    }
    void hurt(DamageSource const *arg1, float arg2)
    {
        ((void(*)(Monster*,DamageSource const*,float))0x026963BC)(this, arg1, arg2);
    }
    void getHurtSound(DamageSource const *arg1)
    {
        ((void(*)(Monster*,DamageSource const*))0x02696454)(this, arg1);
    }
    void getDeathSound()
    {
        ((void(*)(Monster*))0x02696460)(this);
    }
    void getFallDamageSound(int arg1)
    {
        ((void(*)(Monster*,int))0x0269646C)(this, arg1);
    }
    void doHurtTarget(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Monster*,mc_boost::shared_ptr<Entity>))0x0269648C)(this, arg1);
    }
    void getWalkTargetValue(BlockPos const &arg1)
    {
        ((void(*)(Monster*,BlockPos const&))0x02697258)(this, arg1);
    }
    bool isDarkEnoughToSpawn()
    {
        return ((bool(*)(Monster*))0x02697294)(this);
    }
    void checkSpawnRules()
    {
        ((void(*)(Monster*))0x02697470)(this);
    }
    void registerAttributes()
    {
        ((void(*)(Monster*))0x02697508)(this);
    }
    bool shouldDropExperience()
    {
        return ((bool(*)(Monster*))0x0269756C)(this);
    }
    bool isPreventingPlayerRest(mc_boost::shared_ptr<Player> arg1)
    {
        return ((bool(*)(Monster*,mc_boost::shared_ptr<Player>))0x02697574)(this, arg1);
    }
};

} // namespace mc
