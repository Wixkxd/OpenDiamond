#include "MCKickPlayerByShortIdHook.h"

hook::ReplaceFunc<void, mc::PlayerList *, unsigned char> mc_patch::playerList_kickPlayerByShortIdObj;
MCPlayerInfoList *mc_patch::mcBanPlayerInfoListObj;
MCPlayerInfoList *mc_patch::mcTmpBanPlayerInfoListObj;
bool mc_patch::isMCKickPlayerByShortIdHookEnable = true;