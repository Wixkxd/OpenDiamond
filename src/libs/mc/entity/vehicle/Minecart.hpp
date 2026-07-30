#pragma once

#include "../Entity.hpp"


namespace mc_boost
{

template<typename T>
class shared_ptr;

} // namespace mc_boost

namespace mc
{

class Level;
class DamageSource;
class EntityTooltipDataHolder;

class Minecart : public Entity
{
public:
    class Type
    {
    public:
        void getName()
        {
            ((void(*)(Type*))0x023E4DE4)(this);
        } // NOTE: Arguments may be incorrect
    };

    static void staticCtor()
    {
        ((void(*)())0x02610B00)();
    }
    ~Minecart()
    {
        ((void(*)(Minecart*))0x026174A0)(this);
    }
    void _init()
    {
        ((void(*)(Minecart*))0x02652578)(this);
    }
    // Minecart(Level *arg1)
    // {
    //     ((void(*)(Minecart*,Level*))0x0265261C)(this, arg1);
    // }
    void setPos(double arg1, double arg2, double arg3)
    {
        ((void(*)(Minecart*,double,double,double))0x026526BC)(this, arg1, arg2, arg3);
    }
    // Minecart(Level *arg1, double arg2, double arg3, double arg4)
    // {
    //     ((void(*)(Minecart*,Level*,double,double,double))0x02652748)(this, arg1, arg2, arg3, arg4);
    // }
    static void createMinecart(Level *arg1, double arg2, double arg3, double arg4, Minecart::Type const *arg5)
    {
        ((void(*)(Level*,double,double,double,Minecart::Type const*))0x02653AA0)(arg1, arg2, arg3, arg4, arg5);
    }
    void makeStepSound()
    {
        ((void(*)(Minecart*))0x026551A4)(this);
    }
    void defineSynchedData()
    {
        ((void(*)(Minecart*))0x026551AC)(this);
    }
    void getCollideAgainstBox(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Minecart*,mc_boost::shared_ptr<Entity>))0x026553C4)(this, arg1);
    }
    void getCollideBox()
    {
        ((void(*)(Minecart*))0x02655634)(this);
    }
    void getBoundingBoxForCulling()
    {
        ((void(*)(Minecart*))0x0265563C)(this);
    }
    bool isPushable(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((bool(*)(Minecart*,mc_boost::shared_ptr<Entity>))0x02655780)(this, arg1);
    }
    void getRideHeight()
    {
        ((void(*)(Minecart*))0x02655788)(this);
    }
    void hurt(DamageSource const *arg1, float arg2)
    {
        ((void(*)(Minecart*,DamageSource const*,float))0x02655794)(this, arg1, arg2);
    }
    void destroy(DamageSource const *arg1)
    {
        ((void(*)(Minecart*,DamageSource const*))0x026561C0)(this, arg1);
    }
    void animateHurt()
    {
        ((void(*)(Minecart*))0x02656818)(this);
    }
    bool isPickable()
    {
        return ((bool(*)(Minecart*))0x026568E0)(this);
    }
    void getMotionDirection()
    {
        ((void(*)(Minecart*))0x026568F0)(this);
    }
    void onAboveBubbleCol(bool arg1)
    {
        ((void(*)(Minecart*,bool))0x0265696C)(this, arg1);
    }
    bool shouldTick()
    {
        return ((bool(*)(Minecart*))0x02656A70)(this);
    }
    void tick()
    {
        ((void(*)(Minecart*))0x02656A78)(this);
    }
    void getMaxSpeed()
    {
        ((void(*)(Minecart*))0x02658A1C)(this);
    }
    void activateMinecart(int arg1, int arg2, int arg3, bool arg4)
    {
        ((void(*)(Minecart*,int,int,int,bool))0x02658A28)(this, arg1, arg2, arg3, arg4);
    }
    void comeOffTrack()
    {
        ((void(*)(Minecart*))0x02658A2C)(this);
    }
    void moveAlongTrack(BlockPos const &arg1, BlockState const *arg2)
    {
        ((void(*)(Minecart*,BlockPos const&,BlockState const*))0x02658B7C)(this, arg1, arg2);
    }
    void applyNaturalSlowdown()
    {
        ((void(*)(Minecart*))0x02659E00)(this);
    }
    void getPosOffs(double arg1, double arg2, double arg3, double arg4)
    {
        ((void(*)(Minecart*,double,double,double,double))0x02659E9C)(this, arg1, arg2, arg3, arg4);
    }
    Vec3 *getPos(double arg1, double arg2, double arg3)
    {
        return ((Vec3*(*)(Minecart*,double,double,double))0x0265A528)(this, arg1, arg2, arg3);
    }
    void addAdditonalSaveData(CompoundTag *arg1)
    {
        ((void(*)(Minecart*,CompoundTag*))0x0265A9FC)(this, arg1);
    }
    void readAdditionalSaveData(CompoundTag *arg1)
    {
        ((void(*)(Minecart*,CompoundTag*))0x0265AD64)(this, arg1);
    }
    void push(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Minecart*,mc_boost::shared_ptr<Entity>))0x0265B1FC)(this, arg1);
    }
    bool isInterpolating()
    {
        return ((bool(*)(Minecart*))0x0265C1E8)(this);
    }
    void getLerpToYRot()
    {
        ((void(*)(Minecart*))0x0265C1FC)(this);
    }
    void getLerpToXRot()
    {
        ((void(*)(Minecart*))0x0265C204)(this);
    }
    void lerpTo(double arg1, double arg2, double arg3, float arg4, float arg5, int arg6, bool arg7)
    {
        ((void(*)(Minecart*,double,double,double,float,float,int,bool))0x0265C20C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void lerpMotion(double arg1, double arg2, double arg3)
    {
        ((void(*)(Minecart*,double,double,double))0x0265C304)(this, arg1, arg2, arg3);
    }
    void setDamage(float arg1)
    {
        ((void(*)(Minecart*,float))0x0265C320)(this, arg1);
    }
    void getDamage()
    {
        ((void(*)(Minecart*))0x0265C3C0)(this);
    }
    void setHurtTime(int arg1)
    {
        ((void(*)(Minecart*,int))0x0265C440)(this, arg1);
    }
    void getHurtTime()
    {
        ((void(*)(Minecart*))0x0265C4D0)(this);
    }
    void setHurtDir(int arg1)
    {
        ((void(*)(Minecart*,int))0x0265C550)(this, arg1);
    }
    void getHurtDir()
    {
        ((void(*)(Minecart*))0x0265C5E0)(this);
    }
    void getDisplayBlockState()
    {
        ((void(*)(Minecart*))0x0265C660)(this);
    }
    void getDefaultDisplayBlockState()
    {
        ((void(*)(Minecart*))0x0265C7DC)(this);
    }
    void getDisplayOffset()
    {
        ((void(*)(Minecart*))0x0265C7F4)(this);
    }
    void getDefaultDisplayOffset()
    {
        ((void(*)(Minecart*))0x0265C95C)(this);
    }
    void setDisplayBlockState(BlockState const *arg1)
    {
        ((void(*)(Minecart*,BlockState const*))0x0265C964)(this, arg1);
    }
    void setDisplayOffset(int arg1)
    {
        ((void(*)(Minecart*,int))0x0265CAC4)(this, arg1);
    }
    bool hasCustomDisplay()
    {
        return ((bool(*)(Minecart*))0x0265CC04)(this);
    }
    void setCustomDisplay(bool arg1)
    {
        ((void(*)(Minecart*,bool))0x0265CD24)(this, arg1);
    }
    void GetHitTooltip(EntityTooltipDataHolder const &arg1)
    {
        ((void(*)(Minecart*,EntityTooltipDataHolder const&))0x0265CE40)(this, arg1);
    }
    void getControllingPassenger()
    {
        ((void(*)(Minecart*))0x0265CE5C)(this);
    }
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x026C4348)();
    }
};

} // namespace mc
