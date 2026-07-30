#include "MCXuidBannedPatch.h"

hook::ReplaceFunc<bool, mc::PlayerList *, mc::PlayerUID *> mc_patch::playerList_isXuidBannedPatchFuncObj;
MCPlayerInfoList *mc_patch::mcBannedPlayerInfoListObj;
MCPlayerInfoList *mc_patch::mcIPBannedPlayerInfoListObj;