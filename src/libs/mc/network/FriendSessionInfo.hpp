#ifndef __FRIEND_SESSION_INFO_H__
#define __FRIEND_SESSION_INFO_H__

#include <cassert>
#include <mc/network/GameSessionData.hpp>

class FriendSessionInfo {
public:

    unsigned int sessionId_0;
    unsigned int sessionId_1;
    unsigned int sessionId_2;
    unsigned int sessionId_3;
    char nnid[17];
    void *field_0x24;
    wchar_t *name;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    GameSessionData session_data;

};
static_assert(sizeof(FriendSessionInfo) == 0x108, "Size");

#endif