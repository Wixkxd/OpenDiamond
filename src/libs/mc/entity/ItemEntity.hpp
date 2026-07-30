#pragma once

#include "../item/ItemInstance.hpp"
#include "Entity.hpp"

namespace mc_link
{
    static const uint32_t GetType__10ItemEntityFv = 0x0252D668;
} // namespace mc_link


namespace mc {

class ItemEntity : public Entity {
public:
    static ItemEntity *__ct(Level *level, double x, double y, double z, mc_boost::shared_ptr<ItemInstance> item){
        return ((ItemEntity*(*)(ItemEntity*,Level*,double,double,double,mc_boost::shared_ptr<ItemInstance>*))0x024D3B60)(nullptr,level, x, y, z, &item);
    }
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x0252D668)();
    }
    int init(){
        return ((int(*)(void*))0x024D3414)((void*)this);
    }
    int setDefaultPickUpDelay(){
        return ((int(*)(void*))0x024D3D54)((void*)this);
    }
    int makeStepSound(){
        return ((int(*)(void*))0x024DC214)((void*)this);
    }
    ItemEntity(void* arg0){
        ((int(*)(void*,void*))0x024DC21C)((void*)this,arg0);
    }
    int defineSynchedData(){
        return ((int(*)(void*))0x024DC3A8)((void*)this);
    }
    void getItem(mc_boost::shared_ptr<ItemInstance> &item){
        ((void(*)(void*,mc_boost::shared_ptr<ItemInstance>&))0x024DC620)((void*)this, item);
    }
    int setUnderwaterMovement(){
        return ((int(*)(void*))0x024DC884)((void*)this);
    }
    int mergeWithNeighbours(){
        return ((int(*)(void*))0x024DDFEC)((void*)this);
    }
    int tick(){
        return ((int(*)(void*))0x024DE240)((void*)this);
    }
    int setShortLifeTime(){
        return ((int(*)(void*))0x024DEB94)((void*)this);
    }
    int updateInWaterState(){
        return ((int(*)(void*))0x024DEBA0)((void*)this);
    }
    int burn(int arg0){
        return ((int(*)(void*,int))0x024DEDD0)((void*)this,arg0);
    }
    // int hurt(void* arg0,/*Unknown*/ arg1){
    //     return ((int(*)(void*,void*,/*Unknown*/))0x024DEE28)((void*)this,arg0,arg1);
    // } // ['float{float}']
    void getThrower(mstd::wstring *nnid) {
            ((void(*)(ItemEntity*, mstd::wstring*))0x024DF110)(this, nnid);
    }
    int getOwner(){
        return ((int(*)(void*))0x024DF188)((void*)this);
    }
    int addAdditonalSaveData(void* arg0){
        return ((int(*)(void*,void*))0x024DF200)((void*)this,arg0);
    }
    int readAdditionalSaveData(void* arg0){
        return ((int(*)(void*,void*))0x024DF868)((void*)this,arg0);
    }
    int getName(){
        return ((int(*)(void*))0x024E0D80)((void*)this);
    }
    int changeDimension(int arg0){
        return ((int(*)(void*,int))0x024E0E68)((void*)this,arg0);
    }
    bool isAttackable(){
        return ((bool(*)(void*))0x024E10E4)((void*)this);
    }
    int setNoPickUpDelay(){
        return ((int(*)(void*))0x024E1124)((void*)this);
    }
    int setNeverPickUp(){
        return ((int(*)(void*))0x024E1130)((void*)this);
    }
    int setPickUpDelay(int arg0){
        return ((int(*)(void*,int))0x024E113C)((void*)this,arg0);
    }
    int hasPickUpDelay(){
        return ((int(*)(void*))0x024E1144)((void*)this);
    }
    int setExtendedLifetime(){
        return ((int(*)(void*))0x024E1158)((void*)this);
    }
    int makeFakeItem(){
        return ((int(*)(void*))0x024E1164)((void*)this);
    }
    ~ItemEntity(){
        ((int(*)(void*))0x0252B6A0)((void*)this);
    }
    };
}