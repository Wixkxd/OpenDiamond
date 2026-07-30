#pragma once

#include <libs/mc/world/level/material/PushReaction.hpp>
#include "Entity.hpp"

namespace mc_link
{
    static const uint32_t GetType__15AreaEffectCloudFv = 0x020B3CDC;
} // namespace mc_link

namespace mc {
    class Potion;
    class ParticleType;
}
namespace mc {
    class EntityDataAccessor_Base;
    class MobEffectInstance;
    class AreaEffectCloud : public Entity {
    public:
        AreaEffectCloud(Level *arg1, double x , double y , double z){
            ((void(*)(AreaEffectCloud*,Level*,double, double, double))0x02085C58)(this, arg1, x, y, z);
        }
        AreaEffectCloud(Level *arg1){
            ((void(*)(AreaEffectCloud*,Level*))0x02085B3C)(this, arg1);
        }
        void __dt(bool disposing = true) {
            ((void(*)(AreaEffectCloud*,bool))0x02007550)(this, disposing);
        }
        static unsigned int staticCtor() {
            return ((unsigned int(*)())0x02082004)();
        }
        void setRadius(float arg1) {
            return ((void(*)(AreaEffectCloud*,float))0x02082644)(this, arg1);
        }
        unsigned int _init() {
            return ((unsigned int(*)(AreaEffectCloud*))0x02082814)(this);
        }
        unsigned int updateColor() {
            return ((unsigned int(*)(AreaEffectCloud*))0x020828EC)(this);
        }
        unsigned int getRadius() {
            return ((unsigned int(*)(AreaEffectCloud*))0x02082BA8)(this);
        }
        unsigned int getOwner() {
            return ((unsigned int(*)(AreaEffectCloud*))0x02082CD8)(this);
        }
        unsigned int applyMobEffects() {
            return ((unsigned int(*)(AreaEffectCloud*))0x02083088)(this);
        }
        bool isWaiting() {
            return ((bool(*)(AreaEffectCloud*))0x020841C0)(this);
        }
        unsigned int getParticle() {
            return ((unsigned int(*)(AreaEffectCloud*))0x020842E0)(this);
        }
        unsigned int getColor() {
            return ((unsigned int(*)(AreaEffectCloud*))0x02084414)(this);
        }
        unsigned int getParticleParam1() {
            return ((unsigned int(*)(AreaEffectCloud*))0x02084534)(this);
        }
        unsigned int getParticleParam2() {
            return ((unsigned int(*)(AreaEffectCloud*))0x02084654)(this);
        }
        unsigned int generateParticles() {
            return ((unsigned int(*)(AreaEffectCloud*))0x02084774)(this);
        }
        unsigned int suckInNearbyPlayers() {
            return ((unsigned int(*)(AreaEffectCloud*))0x02085290)(this);
        }
        static AreaEffectCloud *__ct(AreaEffectCloud *ptr, Level *arg2) {
            return ((AreaEffectCloud*(*)(AreaEffectCloud*,Level*))0x02085B3C)(ptr, arg2);
        }
        static AreaEffectCloud *__ct(void *ptr, Level *arg2, double arg3, double arg4, double arg5) {
            return ((AreaEffectCloud*(*)(void*,Level*,double,double,double))0x02085C58)(ptr, arg2, arg3, arg4, arg5);
        }
        unsigned int defineSynchedData() {
            return ((unsigned int(*)(AreaEffectCloud*))0x02085DE0)(this);
        }
        void setPotion(Potion *arg1) {
            return ((void(*)(AreaEffectCloud*,Potion*))0x020864B0)(this, arg1);
        }
        unsigned int addEffect(MobEffectInstance *arg1) {
            return ((unsigned int(*)(AreaEffectCloud*,MobEffectInstance*))0x020864D0)(this, arg1);
        }
        unsigned int setFixedColor(int arg1) {
            return ((unsigned int(*)(AreaEffectCloud*,int))0x02086534)(this, arg1);
        }
        void setParticle(ParticleType const *arg1) {
            return ((void(*)(AreaEffectCloud*,ParticleType const*))0x02086658)(this, arg1);
        }
        unsigned int setParticleParam1(int arg1) {
            return ((unsigned int(*)(AreaEffectCloud*,int))0x02086794)(this, arg1);
        }
        unsigned int setParticleParam2(int arg1) {
            return ((unsigned int(*)(AreaEffectCloud*,int))0x020868B0)(this, arg1);
        }
        void setParticleSpawnRateOnTick(int arg1) {
            return ((void(*)(AreaEffectCloud*,int))0x020869CC)(this, arg1);
        }
        unsigned int setWaiting(bool arg1) {
            return ((unsigned int(*)(AreaEffectCloud*,bool))0x02086AF8)(this, arg1);
        }
        int getDuration() {
            return ((int(*)(AreaEffectCloud*))0x02086C14)(this);
        }
        void setDuration(int arg1) {
            return ((void(*)(AreaEffectCloud*,int))0x02086C1C)(this, arg1);
        }
        unsigned int tick() {
            return ((unsigned int(*)(AreaEffectCloud*))0x02086C24)(this);
        }
        void setRadiusOnUse(float arg1) {
            return ((void(*)(AreaEffectCloud*,float))0x02086E98)(this, arg1);
        }
        void setRadiusPerTick(float arg1) {
            return ((void(*)(AreaEffectCloud*,float))0x02086EA0)(this, arg1);
        }
        unsigned int setWaitTime(int arg1) {
            return ((unsigned int(*)(AreaEffectCloud*,int))0x02086EA8)(this, arg1);
        }
        unsigned int setOwner(mc_boost::shared_ptr<LivingEntity> arg1) {
            return ((unsigned int(*)(AreaEffectCloud*,mc_boost::shared_ptr<LivingEntity>))0x02086EB0)(this, arg1);
        }
        unsigned int readAdditionalSaveData(CompoundTag *arg1) {
            return ((unsigned int(*)(AreaEffectCloud*,CompoundTag*))0x02087094)(this, arg1);
        }
        unsigned int addAdditonalSaveData(CompoundTag *arg1) {
            return ((unsigned int(*)(AreaEffectCloud*,CompoundTag*))0x02087BE0)(this, arg1);
        }
        unsigned int onSyncedDataUpdated(EntityDataAccessor_Base const *arg1) {
            return ((unsigned int(*)(AreaEffectCloud*,EntityDataAccessor_Base const*))0x0208859C)(this, arg1);
        }
        PushReaction getPistonPushReaction() {
            return ((PushReaction(*)(AreaEffectCloud*))0x02088628)(this);
        }
        static unsigned int create(Level *arg1) {
            return ((unsigned int(*)(Level*))0x023E60B8)(arg1);
        }
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__15AreaEffectCloudFv)
            ();
        }
    };
}