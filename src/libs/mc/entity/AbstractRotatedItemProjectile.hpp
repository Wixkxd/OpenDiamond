#pragma once

#include <libs/mc/entity/Entity.hpp>

namespace mc {
    class MoverTypep;
}

namespace mc
{

class AbstractRotatedItemProjectile : public Entity
{
public:
    unsigned int shoot(double arg1, double arg2, double arg3, float arg4, float arg5) {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*,double,double,double,float,float))0x02005D44)(this, arg1, arg2, arg3, arg4, arg5);
    }
    unsigned int shootFromRotation(mc_boost::shared_ptr<Entity> arg1, float arg2, float arg3, float arg4, float arg5, float arg6) {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*,mc_boost::shared_ptr<Entity>,float,float,float,float,float))0x02005F44)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    unsigned int setFlag(int arg1, bool arg2) {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*,int,bool))0x020061DC)(this, arg1, arg2);
    }
    unsigned int setCritArrow(bool arg1) {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*,bool))0x02006308)(this, arg1);
    }
    unsigned int onHit(HitResult const *arg1) {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*,HitResult const*))0x020063F0)(this, arg1);
    }
    static unsigned int staticCtor() {
        return ((unsigned int(*)())0x0205C9D4)();
    }
    unsigned int _init() {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*))0x0205CA94)(this);
    }
    static AbstractRotatedItemProjectile *__ct(AbstractRotatedItemProjectile *ptr, Level *arg2) {
        return ((AbstractRotatedItemProjectile*(*)(AbstractRotatedItemProjectile*,Level*))0x0205CB30)(ptr, arg2);
    }
    static AbstractRotatedItemProjectile *__ct(AbstractRotatedItemProjectile *ptr, Level *arg2, double arg3, double arg4, double arg5) {
        return ((AbstractRotatedItemProjectile*(*)(AbstractRotatedItemProjectile*,Level*,double,double,double))0x0205CCBC)(ptr, arg2, arg3, arg4, arg5);
    }
    static AbstractRotatedItemProjectile *__ct(AbstractRotatedItemProjectile *ptr, Level *arg2, mc_boost::shared_ptr<LivingEntity> arg3) {
        return ((AbstractRotatedItemProjectile*(*)(AbstractRotatedItemProjectile*,Level*,mc_boost::shared_ptr<LivingEntity>))0x0205CEB4)(ptr, arg2, arg3);
    }
    unsigned int defineSynchedData() {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*))0x0205D1FC)(this);
    }
    unsigned int getOnHitSound() {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*))0x0205D27C)(this);
    }
    unsigned int doPostHurtEffects(mc_boost::shared_ptr<LivingEntity> const &arg1) {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*,mc_boost::shared_ptr<LivingEntity> const&))0x0205D288)(this, arg1);
    }
    unsigned int findHitEntity(Vec3 *arg1, Vec3 *arg2) {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*,Vec3*,Vec3*))0x0205D28C)(this, arg1, arg2);
    }
    unsigned int checkDespawn() {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*))0x0205D91C)(this);
    }
    unsigned int makeStepSound() {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*))0x0205D940)(this);
    }
    unsigned int getWaterInertia() {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*))0x0205D948)(this);
    }
    bool canChangeDimensions() {
        return ((bool(*)(AbstractRotatedItemProjectile*))0x0205D954)(this);
    }
    bool shouldRenderAtSqrDistance(double arg1) {
        return ((bool(*)(AbstractRotatedItemProjectile*,double))0x0205D95C)(this, arg1);
    }
    bool isNoPhysics() {
        return ((bool(*)(AbstractRotatedItemProjectile*))0x0205DA18)(this);
    }
    bool isCritArrow() {
        return ((bool(*)(AbstractRotatedItemProjectile*))0x0205DAC4)(this);
    }
    unsigned int tick() {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*))0x0205DB48)(this);
    }
    unsigned int lerpTo(double arg1, double arg2, double arg3, float arg4, float arg5, int arg6, bool arg7) {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*,double,double,double,float,float,int,bool))0x0205EEC4)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    //unsigned int lerpMotion(double arg1, double arg2, double arg3) {
    //    return ((unsigned int(*)(AbstractRotatedItemProjectile*,double,double,double))0x0205EF4C)(this, arg1, arg2, arg3);
    //}
    //unsigned int move(MoverType arg1, double arg2, double arg3, double arg4, bool arg5) {
    //    return ((unsigned int(*)(AbstractRotatedItemProjectile*,MoverType,double,double,double,bool))0x0205F084)(this, arg1, arg2, arg3, arg4, arg5);
    //}
    unsigned int addAdditonalSaveData(CompoundTag *arg1) {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*,CompoundTag*))0x0205F224)(this, arg1);
    }
    unsigned int readAdditionalSaveData(CompoundTag *arg1) {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*,CompoundTag*))0x0205F854)(this, arg1);
    }
    unsigned int playerTouch(mc_boost::shared_ptr<Player> arg1) {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*,mc_boost::shared_ptr<Player>))0x02060154)(this, arg1);
    }
    bool isAttackable() {
        return ((bool(*)(AbstractRotatedItemProjectile*))0x02060690)(this);
    }
    unsigned int getEyeHeight() {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*))0x02060698)(this);
    }
    unsigned int setNoPhysics(bool arg1) {
        return ((unsigned int(*)(AbstractRotatedItemProjectile*,bool))0x020606A4)(this, arg1);
    }
    void __dt(bool disposing = true) {
        ((void(*)(AbstractRotatedItemProjectile*,bool))0x020B0D28)(this, disposing);
    }
    bool shouldTick() {
        return ((bool(*)(AbstractRotatedItemProjectile*))0x020B2390)(this);
    }
    // bool shouldTick() {
    //     return ((bool(*)(AbstractRotatedItemProjectile*))0x0297CEE0)(this);
    // }
    // bool shouldTick() {
    //     return ((bool(*)(AbstractRotatedItemProjectile*))0x02A102FC)(this);
    // }
};

}