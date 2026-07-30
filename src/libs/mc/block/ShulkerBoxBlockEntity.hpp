#pragma once

#include "../internal/boost/shared_ptr.hpp"
#include "../internal/std/vector.hpp"
#include "../item/ItemInstance.hpp"

#include "BlockEntity.hpp"
#include "RandomizableLockableContainerBlockEntity.hpp"

namespace mc{

class ShulkerBoxBlockEntity : public RandomizableLockableContainerBlockEntity{
public:
    int init(void* arg0){
        return ((int(*)(void*,void*))0x02877564)((void*)this,arg0);
    } // []
    static ShulkerBoxBlockEntity *__ct(ShulkerBoxBlockEntity *ptr) {
        return ((ShulkerBoxBlockEntity*(*)(ShulkerBoxBlockEntity*))0x028C6294)(ptr);
    }
    unsigned int startOpen(mc_boost::shared_ptr<Player> arg1) {
        return ((unsigned int(*)(ShulkerBoxBlockEntity*,mc_boost::shared_ptr<Player>))0x028788A4)(this, arg1);
    }
    unsigned int stopOpen(mc_boost::shared_ptr<Player> arg1) {
        return ((unsigned int(*)(ShulkerBoxBlockEntity*,mc_boost::shared_ptr<Player>))0x02878AA0)(this, arg1);
    }
    ShulkerBoxBlockEntity(){
        ((int(*)(void*))0x028C6294)((void*)this);
    } // []
    int getName(){
        return ((int(*)(void*))0x02877EF8)((void*)this);
    } // []
    int getCustomName(){
        return ((int(*)(void*))0x0287802C)((void*)this);
    } // []
    ~ShulkerBoxBlockEntity(){
        ((int(*)(void*))0x028783F4)((void*)this);
    } // []
    int getContainerSize(){
        return ((int(*)(void*))0x028785D8)((void*)this);
    } // []
    int isEmpty(){
        return ((int(*)(void*))0x028785F4)((void*)this);
    } // []
    int getMaxStackSize(){
        return ((int(*)(void*))0x02878850)((void*)this);
    } // []
    int setChanged(){
        return ((int(*)(void*))0x0287886C)((void*)this);
    } // []
    int clearContent(){
        return ((int(*)(void*))0x02878CE0)((void*)this);
    } // []
    int getTypeId(bool arg0){
        return ((int(*)(void*,bool))0x028792A0)((void*)this,arg0);
    } // []
    int getSlotsForFace(void* arg0){
        return ((int(*)(void*,void*))0x0287935C)((void*)this,arg0);
    } // []
    int getAnimationStatus(){
        return ((int(*)(void*))0x028C1C7C)((void*)this);
    } // []
    int setDestroyedByCreativePlayer(bool arg0){
        return ((int(*)(void*,bool))0x028C2568)((void*)this,arg0);
    } // []
    int isCleared(){
        return ((int(*)(void*))0x028C2B70)((void*)this);
    } // []
    int isDestroyedByCreativePlayer(){
        return ((int(*)(void*))0x028C2B78)((void*)this);
    } // []
    int shouldDrop(){
        return ((int(*)(void*))0x028C2B80)((void*)this);
    } // []
    int saveToTag(void* arg0){
        return ((int(*)(void*,void*))0x028C2C18)((void*)this,arg0);
    } // []
    // int getProgress(/*Unknown*/ arg0){
    //     return ((int(*)(void*,/*Unknown*/))0x028C4DF8)((void*)this,arg0);
    // } // ['float{float}']
    int getBoundingBox(void* arg0){
        return ((int(*)(void*,void*))0x028C4EE0)((void*)this,arg0);
    } // []
    int getTopBoundingBox(void* arg0){
        return ((int(*)(void*,void*))0x028C64C8)((void*)this,arg0);
    } // []
    int moveCollidedEntities(){
        return ((int(*)(void*))0x028C6590)((void*)this);
    } // []
    int updateAnimation(){
        return ((int(*)(void*))0x028C6C10)((void*)this);
    } // []
    int tick(){
        return ((int(*)(void*))0x028C6D2C)((void*)this);
    } // []
    int loadFromTag(void* arg0){
        return ((int(*)(void*,void*))0x028C6EB4)((void*)this,arg0);
    } // []
    int load(void* arg0){
        return ((int(*)(void*,void*))0x028C72B8)((void*)this,arg0);
    } // []
    int save(void* arg0){
        return ((int(*)(void*,void*))0x028C7314)((void*)this,arg0);
    } // []
    mstd::vector<mc_boost::shared_ptr<mc::ItemInstance>> *getItems(){
        return ((mstd::vector<mc_boost::shared_ptr<mc::ItemInstance>>*(*)(void*))0x028C7370)((void*)this);
    } // []
    int getColor(){
        return ((int(*)(void*))0x028C754C)((void*)this);
    } // []
    int getUpdatePacket(){
        return ((int(*)(void*))0x028C75A8)((void*)this);
    } // []
    int clone(){
        return ((int(*)(void*))0x028C7930)((void*)this);
    } // []
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x028D13F0)();
    }
};

}