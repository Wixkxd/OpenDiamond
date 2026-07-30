#include "OpenDMainUI.h"

#include <algorithm>
#include <string>

#include <utils/VPadInput.h>
#include <libs/mc/mc.h>

#include "interfaces/OpenDTaskBarUI.h"
#include "minecraft/MCModules.h"

#include "OpenD.h"

extern bool OpenDScreenButtonDisabled;
extern unsigned int OpenDMainMenuToggleButton;
extern bool OpenDMainMenuToggleButtonIsInputting;

OpenDMainUI::OpenDMainUI(OpenD *opend)
    : opend(opend), taskBar(new OpenDTaskBarUI(opend, &categories)), isShowMainMenu(true), isShowMainMenuPressButton(false), isItemCategoryFreeOldState(false), isConfigMenuOpen(false), isHostingPublicMinigame(false){
                                                                                                                                                                    categories =
#include "OpenDModules.hpp"
    
    // 全モジュールを初期収集
    CollectAllModules();
}

OpenDMainUI::~OpenDMainUI()
{
    delete taskBar;
    taskBar = nullptr;

    for (auto &category : categories)
        delete category;
    categories.clear();
    allModules.clear();
}

void OpenDMainUI::MainMenu()
{
    if (opend->getUiMode() == OpenD::UiMode::GamePad)
    {
        GHUI::SetNextFormPos({0.0f, 0.0f});
        GHUI::SetNextFormSize(GHUI::GetIO().DisplaySize);
        GHUI::PushStyleVar(GHUIStyleVar_FormPadding, {20.0f, 20.0f});
        GHUI::PushStyleColor(GHUICol_FormBg, {0.0f, 0.0f, 0.0f, 0.0f});
        GHUI::Begin(("MainMenu"), nullptr, GHUIFormFlags_NoMove | GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoResize | GHUIFormFlags_NoNav | GHUIFormFlags_NoScrollbar);
        GHUI::PopStyleColor();

        if (taskBar->IsLogoButtonActive())
        {
            isShowMainMenu = !isShowMainMenu;
        }

        for (auto &category : categories)
        {
            if (category->GetNameMsgId() != taskBar->GetCurrentCategoryMsgId())
                continue;
            category->SafeCategoryForeground();
        }

        taskBar->Update();

        GHUI::End();
        GHUI::PopStyleVar();
    }
    else if (opend->getUiMode() == OpenD::UiMode::Controller)
    {
        GHUI::SetNextFormPos({0.0f, 0.0f});
        GHUI::SetNextFormSize({384, 288}); // 1280x720
        GHUI::PushStyleVar(GHUIStyleVar_FormPadding, {20.0f, 20.0f});
        GHUI::PushStyleColor(GHUICol_FormBg, {0.0f, 0.0f, 0.0f, 0.85f});
        GHUI::Begin(("ControllerMenu"), nullptr, GHUIFormFlags_NoMove | GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoResize  | GHUIFormFlags_NoScrollbar);
        GHUI::PopStyleColor();
        for (auto &category : categories)
        {
            if (category->GetNameMsgId() == OPEN_D_MESSAGE_MESSAGE || 
                category->GetNameMsgId() == OPEN_D_MESSAGE_PLAYER || 
                category->GetNameMsgId() == OPEN_D_MESSAGE_SETTINGS
            )
                continue;
            category->SafeCategoryForeground();
        }

        for (auto &category : categories)
        {
            if (category->GetNameMsgId() == OPEN_D_MESSAGE_SETTINGS)
            {
                GHUI::Separator();
                category->SafeCategoryForeground();
                break;
            }
        }

        GHUI::End();
        GHUI::PopStyleVar();
    }
}

void OpenDMainUI::OpenDLogo()
{
    if (OpenDScreenButtonDisabled)
        return;

    GHVec2 taskBarPos = GHUI::GetIO().DisplaySize - GHUI::GetStyle().OpenDTaskBarSize - 20.0f;

    GHUI::SetNextFormPos(taskBarPos);
    GHUI::SetNextFormSize(100.0f);
    GHUI::PushStyleVar(GHUIStyleVar_FormPadding, GHVec2{5.0f});
    GHUI::PushStyleColor(GHUICol_FormBg, {0.0f, 0.0f, 0.0f, 0.0f});
    GHUI::Begin(("OpenDLogo"), nullptr, GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoResize | GHUIFormFlags_NoNav);
    GHUI::PopStyleColor();
    GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[GHUICol_Button]);
    GHVec4 accentColor = opend->getOpenDStyleColors()[GHUICol_ButtonHovered];
    accentColor.w = 0.5f; // アルファ値を設定
    GHUI::PushStyleColor(GHUICol_ButtonActive, accentColor);
    GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[GHUICol_ButtonHovered]);
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_OPEN_D_LOGO], {74.0f, 74.0f}, {0, 0}, {1, 1}, -1, {0, 0, 0, 0}, {1, 1, 1, 1}))
    {
        isShowMainMenu = !isShowMainMenu;
    }
    GHUI::PopStyleColor(3);
    GHUI::End();
    GHUI::PopStyleVar();
}

void OpenDMainUI::Update()
{
    if ((VPadInputHold() & OpenDMainMenuToggleButton) == OpenDMainMenuToggleButton && !OpenDMainMenuToggleButtonIsInputting)
    {
        if (!isShowMainMenuPressButton)
        {
            isShowMainMenu = !isShowMainMenu;
            isShowMainMenuPressButton = true;
        }
    }
    else
        isShowMainMenuPressButton = false;

    // 全モジュールが未収集の場合のみ収集（通常は不要、コンストラクタで実行済み）
    if (allModules.empty())
    {
        CollectAllModules();
    }
    
    // グローバル優先度制御でModuleBackground()を実行
    ExecuteModulesWithPriority();
    
    // カテゴリのMain()のみ実行（ModuleBackgroundは除去）
    for (auto &category : categories)
    {
        category->SafeCategoryBackground();
    }

    if (isShowMainMenu || isConfigMenuOpen)
    {
        if (!isConfigMenuOpen)
            MainMenu();
        // タッチ無効
        kernel_write_value(0x03409934, 0x4E800020);
        // DRCIcon無効
        kernel_write_value(0x02F25814, 0x38600000);
        kernel_write_value(0x02F2590C, 0x38600001);
    }
    else
    {
        OpenDLogo();
        // タッチ無効
        kernel_write_value(0x03409934, 0x7C0802A6);
        // DRCIcon無効
        kernel_write_value(0x02F25814, 0x88630729);
        kernel_write_value(0x02F2590C, 0x8863072A);
    }

    isConfigMenuOpen = false;

#if OPEND_EDITION == OPEND_EDITION_FREE
    GHDrawList *drawList = GHUI::GetBackgroundDrawList();
    float originSize = drawList->_Data->FontSize;

    drawList->_Data->FontSize *= 0.75f;
    drawList->AddText({0.0f, 695.0f}, 0xFF000000, ("OpenDiamond " OPEND_VER_STRING " Open Source Edition [Author: kouya_katope]"));
    drawList->_Data->FontSize = originSize;

    if (isHostingPublicMinigame)
    {
        if (!isItemCategoryFreeOldState)
        {
            for (auto &category : categories)
            {
                if (category->GetConfigName() == std::string(("Item")))
                {
                    for (auto &module : category->GetModules())
                    {
                        module->PushDisableModuleFlag(OPEN_D_MESSAGE_ITEM, OPEN_D_MESSAGE_ITEM_UNAVAILABLE);
                    }
                }
            }
            isItemCategoryFreeOldState = true;
        }
    }
    else if (isItemCategoryFreeOldState)
    {
        for (auto &category : categories)
        {
            if (category->GetConfigName() == std::string(("Item")))
            {
                for (auto &module : category->GetModules())
                {
                    module->PopDisableModuleFlag(OPEN_D_MESSAGE_ITEM, OPEN_D_MESSAGE_ITEM_UNAVAILABLE);
                }
            }
        }
        isItemCategoryFreeOldState = false;
    }
#endif
}

void OpenDMainUI::CollectAllModules()
{
    allModules.clear();
    
    // 全カテゴリから全モジュールを収集
    for (auto &category : categories)
    {
        for (auto &module : category->GetModules())
        {
            allModules.push_back(module);
        }
    }
}

void OpenDMainUI::ExecuteModulesWithPriority()
{
    // 全モジュールを優先度順にソート
    std::vector<OpenDModule *> sortedModules = allModules;
    std::sort(sortedModules.begin(), sortedModules.end(), [](OpenDModule* a, OpenDModule* b)
    {
        return a->GetPriority() < b->GetPriority();
    });

    // 優先度順にモジュールのModuleBackground()を実行
    for (auto &module : sortedModules)
    {
        module->SafeModuleBackground();
    }
}

void OpenDMainUI::IUIScene_StartGame_StartGame_Hook_GetArg(mc::IUI_StartGame *this__, int arg1)
{
    // Update isHostingPublicMinigame based on ispublic flag
    isHostingPublicMinigame = this__->ispublic;
}

void OpenDMainUI::UIScene_MainMenu__ct_Hook_EndCall()
{
    // Reset isHostingPublicMinigame when returning to main menu
    isHostingPublicMinigame = false;
}
