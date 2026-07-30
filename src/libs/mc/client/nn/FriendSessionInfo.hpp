#pragma once

#include <cassert>
#include "GameSessionData.hpp"

#include "utils/force_inline.hpp"

namespace nn{

class FriendSessionInfo {
public:

    unsigned int sessionId_0;
    unsigned int sessionId_1;
    unsigned int sessionId_2;
    unsigned int sessionId_3;
    char nnid[16];
    unsigned int field_0x1C;
    unsigned int *field_0x20;
    wchar_t *name;
    unsigned int field_0x28;
    GameSessionData session_data;
    unsigned int field_0x104;

    FORCE_INLINE FriendSessionInfo(){

    }

    FORCE_INLINE FriendSessionInfo(unsigned int sessionId){
        sessionId_0 = sessionId;
        sessionId_1 = sessionId;
        sessionId_2 = 0x0;
        sessionId_3 = 0x3;
        nnid[0] = 'n';
        nnid[1] = 'u';
        nnid[2] = 'l';
        nnid[3] = 'l';
        nnid[4] = '\0';
        field_0x1C = 0x0;
        field_0x20 = new unsigned int(0x08810000);
        name = new wchar_t[0x10]{L'n', L'u', L'l', L'l', L'\0'};
        field_0x28 = 0x07000000;
        GameSessionData::Ctor(&session_data);
        field_0x104 = 0;
    }
    
    FORCE_INLINE ~FriendSessionInfo(){
        delete field_0x20;
        delete[] name;
    }

    FORCE_INLINE void *operator new(unsigned int size) {
        return ((void*(*)(unsigned int))0x0382AACC)(size);
    }

    FORCE_INLINE void operator delete(void *ptr) {
        ((void(*)(void*))0x0382ABB4)(ptr);
    }
};
static_assert(sizeof(FriendSessionInfo) == 0x108, "Size");

}