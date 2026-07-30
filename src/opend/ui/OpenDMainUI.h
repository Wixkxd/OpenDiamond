#pragma once

#include <map>
#include <vector>

#include "OpenDiamondConfig.h"

#include "ghui/ghui.h"
#include "interfaces/category/OpenDCategory.h"
#ifndef MICRO_DIAMOND_ENABLED
#include "interfaces/category/OpenDMessageCategory.h"
#include "interfaces/category/OpenDPlayerCategory.h"
#endif
#include "interfaces/category/OpenDSettingsCategory.h"
#include "interfaces/module/OpenDToggleModule.h"
#include "interfaces/tab/OpenDTab.h"
#include "string/EOpenDMessageTable.h"
#include "texture/EOpenDTextureId.h"
#include "minecraft/MCHookEvent.h"

class OpenD;
class OpenDTaskBarUI;

class OpenDMainUI : public MCHookEvent
{
    OpenD *opend;
    class OpenDTaskBarUI *taskBar;
    bool isShowMainMenu;
    bool isShowMainMenuPressButton;
    bool isItemCategoryFreeOldState;
    bool isConfigMenuOpen;
    std::vector<OpenDCategory *> categories;
    std::vector<OpenDModule *> allModules; // 全モジュールを管理
    bool isHostingPublicMinigame;

public:
    OpenDMainUI(OpenD *opend);
    virtual ~OpenDMainUI();

    inline std::vector<OpenDCategory *> GetCategories(){ return categories; }
    inline std::vector<OpenDModule *> GetAllModules(){ return allModules; }
    inline bool IsShowMainMenu() { return isShowMainMenu; }
    inline void SetShowMainMenu(bool isShow) { isShowMainMenu = isShow; }
    inline void NotifyConfigMenuOpen() { isConfigMenuOpen = true; }
    void CollectAllModules(); // 全カテゴリから全モジュールを収集
    void ExecuteModulesWithPriority(); // 優先度順でモジュール実行
    void MainMenu();
    void OpenDLogo();
    void Update();
    
    // MCHookEvent override
    void IUIScene_StartGame_StartGame_Hook_GetArg(mc::IUI_StartGame *this__, int arg1) override;
    void UIScene_MainMenu__ct_Hook_EndCall() override;
};
