#pragma once

#include "Entity.hpp"

namespace mc_link
{
    static const uint32_t GetType__13TippableArrowFv = 0x02A131A4;
} // namespace mc_link


namespace mc {
    class TippableArrow : public Entity {
    public:
        static unsigned int create(Level *arg1) {
            return ((unsigned int(*)(Level*))0x023E6160)(arg1);
        }
        static unsigned int staticCtor() {
            return ((unsigned int(*)())0x029F96BC)();
        }
        unsigned int init() {
            return ((unsigned int(*)(TippableArrow*))0x029F9780)(this);
        }
        static TippableArrow *__ct(TippableArrow *ptr, Level *arg2) {
            return ((TippableArrow*(*)(TippableArrow*,Level*))0x029F97CC)(ptr, arg2);
        }
        static TippableArrow *__ct(TippableArrow *ptr, Level *arg2, double arg3, double arg4, double arg5) {
            return ((TippableArrow*(*)(TippableArrow*,Level*,double,double,double))0x029F988C)(ptr, arg2, arg3, arg4, arg5);
        }
        static TippableArrow *__ct(TippableArrow *ptr, Level *arg2, mc_boost::shared_ptr<LivingEntity> arg3) {
            return ((TippableArrow*(*)(TippableArrow*,Level*,mc_boost::shared_ptr<LivingEntity>))0x029F99A4)(ptr, arg2, arg3);
        }
        static unsigned int getCustomColor(mc_boost::shared_ptr<ItemInstance> const &arg1) {
            return ((unsigned int(*)(mc_boost::shared_ptr<ItemInstance> const&))0x029F9B24)(arg1);
        }
        unsigned int updateColor() {
            return ((unsigned int(*)(TippableArrow*))0x029F9C04)(this);
        }
        unsigned int setFixedColor(int arg1) {
            return ((unsigned int(*)(TippableArrow*,int))0x029F9D58)(this, arg1);
        }
        unsigned int setEffectsFromItem(mc_boost::shared_ptr<ItemInstance> const &arg1) {
            return ((unsigned int(*)(TippableArrow*,mc_boost::shared_ptr<ItemInstance> const&))0x029F9DF0)(this, arg1);
        }
        unsigned int addEffect(MobEffectInstance *arg1) {
            return ((unsigned int(*)(TippableArrow*,MobEffectInstance*))0x029FA160)(this, arg1);
        }
        unsigned int defineSynchedData() {
            return ((unsigned int(*)(TippableArrow*))0x029FA364)(this);
        }
        unsigned int getColor() {
            return ((unsigned int(*)(TippableArrow*))0x029FA3F4)(this);
        }
        unsigned int makeParticle(int arg1) {
            return ((unsigned int(*)(TippableArrow*,int))0x029FA474)(this, arg1);
        }
        unsigned int tick() {
            return ((unsigned int(*)(TippableArrow*))0x029FA97C)(this);
        }
        static unsigned int addDataWalkers(DataFixerUpper *arg1) {
            return ((unsigned int(*)(DataFixerUpper*))0x029FACC4)(arg1);
        }
        unsigned int addAdditonalSaveData(CompoundTag *arg1) {
            return ((unsigned int(*)(TippableArrow*,CompoundTag*))0x029FACE0)(this, arg1);
        }
        unsigned int readAdditionalSaveData(CompoundTag *arg1) {
            return ((unsigned int(*)(TippableArrow*,CompoundTag*))0x029FAF9C)(this, arg1);
        }
        unsigned int doPostHurtEffects(mc_boost::shared_ptr<LivingEntity> const &arg1) {
            return ((unsigned int(*)(TippableArrow*,mc_boost::shared_ptr<LivingEntity> const&))0x029FB330)(this, arg1);
        }
        unsigned int getPickupItem() {
            return ((unsigned int(*)(TippableArrow*))0x029FB80C)(this);
        }
        unsigned int handleEntityEvent(unsigned char arg1, int arg2) {
            return ((unsigned int(*)(TippableArrow*,unsigned char,int))0x029FC300)(this, arg1, arg2);
        }
        void __dt(bool disposing = true) {
            ((void(*)(TippableArrow*,bool))0x02A0F19C)(this, disposing);
        }
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__13TippableArrowFv)
            ();
        }
    };
}