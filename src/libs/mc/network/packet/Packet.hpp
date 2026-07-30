#pragma once
#include "../../internal/common.h"
#include "../../internal/ghs/VTable.hpp"
#define mcfunc(ret, addr, ...) ((ret (*)(__VA_ARGS__))addr)

namespace mc {
    class Packet;
}

// linking for minecraft internal functions
namespace mc_link {
}

// vtable defines for minecraft internal classes
namespace mc_vtbl {
    class VTable_Packet {

    };
}

namespace mc {

class alignas(4) Packet {
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    mc_ghs::VTable *vtable;

    Packet(){
        ((int(*)(void*))0x026FF6C0)((void*)this);
    } // []
    int handle(void* arg0){
        return ((int(*)(void*,void*))0x02705D08)((void*)this,arg0);
    } // []
    int getEstimatedSize(){
        return ((int(*)(void*))0x02705D0C)((void*)this);
    } // []
    int canBeInvalidated(){
        return ((int(*)(void*))0x02705D14)((void*)this);
    } // []
    int isAync(){
        return ((int(*)(void*))0x02705D24)((void*)this);
    } // []
    void deletePacket(bool disposing = false){
        ((int(*)(void*, bool))0x027CD034)((void*)this, disposing);
    } // []
    ~Packet(){
        ((int(*)(void*))0x027CD034)((void*)this);
    } // []

    
};
MC_CHECK_SIZE(Packet, 0x10);

class alignas(4) OB_Packet {
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    mc_ghs::VTable *vtable;

    OB_Packet(){
        ((int(*)(void*))(0x026FF6C0))((void*)this);
    } // []
    int handle(void* arg0){
        return ((int(*)(void*,void*))(0x02705D08))((void*)this,arg0);
    } // []
    int getEstimatedSize(){
        return ((int(*)(void*))(0x02705D0C))((void*)this);
    } // []
    int canBeInvalidated(){
        return ((int(*)(void*))(0x02705D14))((void*)this);
    } // []
    int isAync(){
        return ((int(*)(void*))(0x02705D24))((void*)this);
    } // []
    void deletePacket(){
        ((int(*)(void*))(0x027CD034))((void*)this);
    } // []
    ~OB_Packet(){
        ((int(*)(void*))(0x027CD034))((void*)this);
    } // []
    
};
MC_CHECK_SIZE(OB_Packet, 0x10);

}