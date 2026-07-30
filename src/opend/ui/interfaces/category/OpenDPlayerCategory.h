#pragma once

#include <deque>
#include <string>

#include "../../ghui/ghui.h"
#include "../../minecraft/MCPlayerInfoList.h"
#include "../../minecraft/MCPlayerTeam.h"
#include "../../string/EOpenDMessageTable.h"
#include "../../texture/EOpenDTextureId.h"

#include "OpenDCategory.h"

class OpenD;

class OpenDPlayerCategory : public OpenDCategory
{
    enum Page
    {
        OPEN_D_CHEAT_FORM_PAGE_CURRENT_PLAYERS,
        OPEN_D_CHEAT_FORM_PAGE_MET_PLAYERS,
        OPEN_D_CHEAT_FORM_PAGE_TMP_BAN,
        OPEN_D_CHEAT_FORM_PAGE_BAN,
        OPEN_D_CHEAT_FORM_PAGE_IPBAN
    };

    MCPlayerInfoList metPlayerList;
    MCPlayerInfoList tmpBanPlayerList;
    MCPlayerInfoList generalBanPlayerList;
    MCPlayerInfoList banPlayerList;
    MCPlayerInfoList crashBanPlayerList;
    MCPlayerInfoList generalIpBanPlayerList;
    MCPlayerInfoList ipBanPlayerList;
    MCPlayerInfoList ipCrashBanPlayerList;
    MCPlayerInfoList mutePlayerList;

    MCPlayerInfoList bannedPlayers;
    MCPlayerInfoList crashedPlayers;

    MCPlayerInfo selectedPopupPlayerInfo;
    Page selectedPopupPage = OPEN_D_CHEAT_FORM_PAGE_CURRENT_PLAYERS;

    float nnidColumnWidthSize = 0.0f;
    float miiColumnWidthSize = 0.0f;

    std::string insertPlayerNameInMsg(const char *name, EOpenDMessageTable msg);
    bool playerListTable();
    void playerListPopup(MCPlayerInfo &playerInfo, Page moderatePage = OPEN_D_CHEAT_FORM_PAGE_CURRENT_PLAYERS);
    void playerListModerate(MCPlayerInfo &playerInfo);
    void playerListCommand(MCPlayerInfo &playerInfo);
    void playerListMute(MCPlayerInfo &playerInfo);
    void playerListTeam(MCPlayerInfo &playerInfo);
    void playerListUnModerate(MCPlayerInfo &playerInfo, Page moderatePage);
    void PushPlayerColor(int smallId);
    void PopPlayerColor();
    void playerList(Page page);

public:
    OpenDPlayerCategory(OpenD *opend);
    ~OpenDPlayerCategory();

    virtual void CategoryBackground();
    virtual void CategoryForeground();
};
