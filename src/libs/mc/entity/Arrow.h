#include "Entity.hpp"
#include "AbstractRotatedItemProjectile.hpp"

namespace mc {
    class DataFixerUpper;
    class HitResult;
}

namespace mc {
    class Arrow : public AbstractRotatedItemProjectile {
    public:
        static unsigned int addDataWalkers(DataFixerUpper *arg1, unsigned long long arg2) {
            return ((unsigned int(*)(DataFixerUpper*,unsigned long long))0x020606C0)(arg1, arg2);
        }
        static unsigned int addDataWalkers(DataFixerUpper *arg1) {
            return ((unsigned int(*)(DataFixerUpper*))0x020606C4)(arg1);
        }
        unsigned int onHitEntity(HitResult const *arg1) {
            return ((unsigned int(*)(Arrow*,HitResult const*))0x020606C8)(this, arg1);
        }
        unsigned int _init() {
            return ((unsigned int(*)(Arrow*))0x02061DE8)(this);
        }
        static Arrow *__ct(void *ptr, Level *arg2) {
            return ((Arrow*(*)(void*,Level*))0x02061DF8)(ptr, arg2);
        }
        static Arrow *__ct(void *ptr, Level *arg2, mc_boost::shared_ptr<LivingEntity> arg3) {
            return ((Arrow*(*)(void*,Level*,mc_boost::shared_ptr<LivingEntity>))0x02061EA0)(ptr, arg2, arg3);
        }
        static Arrow *__ct(void *ptr, Level *arg2, double arg3, double arg4, double arg5) {
            return ((Arrow*(*)(void*,Level*,double,double,double))0x02062008)(ptr, arg2, arg3, arg4, arg5);
        }
        unsigned int addAdditonalSaveData(CompoundTag *arg1) {
            return ((unsigned int(*)(Arrow*,CompoundTag*))0x02062108)(this, arg1);
        }
        unsigned int readAdditionalSaveData(CompoundTag *arg1) {
            return ((unsigned int(*)(Arrow*,CompoundTag*))0x02062264)(this, arg1);
        }
        unsigned int setKnockback(int arg1) {
            return ((unsigned int(*)(Arrow*,int))0x02062500)(this, arg1);
        }
        unsigned int setEnchantPower(int arg1) {
            return ((unsigned int(*)(Arrow*,int))0x02062508)(this, arg1);
        }
        unsigned int setEnchantmentEffectsFromEntity(mc_boost::shared_ptr<LivingEntity> const &arg1, float arg2) {
            return ((unsigned int(*)(Arrow*,mc_boost::shared_ptr<LivingEntity> const&,float))0x02062510)(this, arg1, arg2);
        }
        void __dt(bool disposing = true) {
            ((void(*)(Arrow*,bool))0x020B0ED4)(this, disposing);
        }
    };
}