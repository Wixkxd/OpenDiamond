#pragma once

#include <deque>
#include <string>

void MCChatPacketHandlePatchInit();
void MCChatPacketHandlePatchShutdown();
void MCChatPacketHandlePatch(bool enable);
void MCChatPacketHandleUpdate();
std::deque<std::string> &MCChatPacketHandlePatchGetMsgs();
void MCChatPacketHandlePatchSetMsgLimit(unsigned int msgLimit);
