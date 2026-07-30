#include "OpenDModule.h"

#include <exception>
#include <string>

#include <libs/mc/mc.h>
#include <libs/toml.hpp>
#include <opend/infrastructure/input/ControllerInputDefined.h>

#include <utils/InstanceAddress.h>

#include "../../OpenD.h"
#include "../../OpenDMainUI.h"
#include "../category/OpenDCategory.h"

OpenDModule::OpenDModule(OpenD *opend, const char *configName, EOpenDMessageTable moduleMsgId, EOpenDTextureId moduleIconTexId)
    : configName(configName)
    , category(nullptr)
    , moduleMsgId(moduleMsgId)
    , moduleMsgStr(nullptr)
    , moduleIconTexId(moduleIconTexId)
    , isAction(false), isConfig(false)
    , colButton(OPEN_D_COLORS_MODULE_BACKGROUND)
    , colButtonActive(OPEN_D_COLORS_MODULE_ACTIVE_BACKGROUND)
    , colButtonHovered(OPEN_D_COLORS_MODULE_HOVER_BACKGROUND)
    , opend(opend)
    , activeControlsUI(opend, configName, 0)
    , activeControlsUIHoldFlag(false)
    , openConfigControlsUI(opend, (configName + std::string("OpenConfig")).c_str(), 0)
    , openConfigControlsUIHoldFlag(false)
    , old_category(nullptr)
{
    opend->registerModule(configName, this);
}

OpenDModule::~OpenDModule()
{
}

const char *OpenDModule::GetNameMsg() const
{
    return (moduleMsgStr ? moduleMsgStr : opend->getOpenDMsgTable()[moduleMsgId]);
}

void OpenDModule::PushDisableModuleFlag(EOpenDMessageTable title, EOpenDMessageTable reason, EOpenDTextureId texture)
{
    disableFlags.emplace_back(title, reason, texture);
}

void OpenDModule::PopDisableModuleFlag(EOpenDMessageTable title, EOpenDMessageTable reason, EOpenDTextureId texture)
{
    for (auto itr = disableFlags.begin(); itr != disableFlags.end(); itr++)
    {
        if (itr->title == title && itr->reason == reason && itr->texture == texture)
        {
            disableFlags.erase(itr);
            break;
        }
    }
}

void OpenDModule::SyncConfig(toml::table &config)
{
    activeControlsUI.SetButtonCode(GetConfig("active_button_code", (int)activeControlsUI.GetButtonCode()));
    openConfigControlsUI.SetButtonCode(GetConfig("open_config_button_code", (int)openConfigControlsUI.GetButtonCode()));
}

void OpenDModule::ModuleBackground()
{
    if(disableFlags.empty())
    {
        if(!activeControlsUIHoldFlag && activeControlsUI.Hold())
        {
            OpenDModule::EnableActive();
        }
        if(!openConfigControlsUIHoldFlag && openConfigControlsUI.Hold())
        {
            OpenDModule::OpenConfig();
        }
    }

    activeControlsUIHoldFlag = activeControlsUI.Hold();
    openConfigControlsUIHoldFlag = openConfigControlsUI.Hold();

    GHVec4 popupBg = opend->getOpenDStyleColors()[GHUICol_PopupBg];
    GHUI::PushStyleColor(GHUICol_PopupBg, popupBg);
    GHUI::PushStyleVar(GHUIStyleVar_PopupBorderSize, 0.0f);
    
    if (IsConfig())
    {
        GHUI::OpenPopup((std::string(configName) + std::string("_popup")).c_str());
        OpenDModule::DisableConfig();
    }

    GHVec2 displaySize = GHUI::GetIO().DisplaySize;
    GHUI::SetNextFormPos({displaySize.x * 0.5f, displaySize.y * 0.5f}, GHUICond_Always, {0.5f, 0.5f});
    GHUI::SetNextFormSizeConstraints({0.0f, 0.0f}, displaySize);
    GHUIContext *g = GHUI::GetCurrentContext();
    const GHUIID id = g->CurrentForm->GetID((std::string(configName) + std::string("_popup")).c_str());
    GHUIFormFlags flags = GHUIFormFlags_DragScrollEnabled | GHUIFormFlags_AlwaysAutoResize | 
                            GHUIFormFlags_NoTitleBar | GHUIFormFlags_NoSavedSettings | 
                            GHUIFormFlags_NoNav;
    if (GHUI::BeginPopupEx(id, flags)) // BeginPopupでフラグを渡すとなぜか描画がバグるので仕方なくExを使用
    {
        if (!opend->getMainUI()->IsShowMainMenu())
            GHUI::CloseCurrentPopup();
        opend->getMainUI()->NotifyConfigMenuOpen();
        ModuleConfigMenu();
        GHUI::EndPopup();
    }

    GHUI::PopStyleColor();
    GHUI::PopStyleVar();
    
    if (old_category != category)
    {
        auto &config = GetCategory()->GetConfig();
        if (config[configName].is_table())
            SyncConfig(*config[configName].as_table());
        old_category = category;
    }
    Main();
}

void OpenDModule::HandleException(const char *stage, const char *reason)
{
    exceptionBlocked = true;
    auto msg = [this](EOpenDMessageTable id, const char *fallback) -> const char *
    {
        if (!opend)
            return fallback;
        const char *text = opend->getOpenDMsgTable()[id];
        return text ? text : fallback;
    };

    exceptionReason = reason ? reason : msg(OPEN_D_MESSAGE_EXCEPTION_UNKNOWN, "Unknown exception");
    DisableActive();
    DisableConfig();

    const char *categoryName = GetCategory() ? opend->getOpenDMsgTable()[GetCategory()->GetNameMsgId()] : "Unknown Category";
    std::string moduleName = GetNameMsg() ? GetNameMsg() : GetConfigName();
    std::string title = msg(OPEN_D_MESSAGE_EXCEPTION_MODULE_TITLE, "OpenDiamond Module Exception");
    std::string text = std::string(msg(OPEN_D_MESSAGE_EXCEPTION_CATEGORY_LABEL, "Category")) + ": " + categoryName + "\n"
        + msg(OPEN_D_MESSAGE_EXCEPTION_MODULE_LABEL, "Module") + ": " + moduleName + "\n"
        + msg(OPEN_D_MESSAGE_EXCEPTION_STAGE_LABEL, "Stage") + ": " + (stage ? stage : "unknown") + "\n"
        + msg(OPEN_D_MESSAGE_EXCEPTION_REASON_LABEL, "Reason") + ": " + exceptionReason;

    DEBUG_FUNCTION_LINE("%s", text.c_str());
    if (opend && opend->getNoticeUI())
        opend->getNoticeUI()->notify(title, text, 8.0f);
}

void OpenDModule::ClearExceptionBlock()
{
    if (!exceptionBlocked)
        return;

    exceptionBlocked = false;
    exceptionReason.clear();
}

void OpenDModule::DrawExceptionRecoveryButton()
{
    GHUI::PushStyleColor(GHUICol_Button, {0.45f, 0.12f, 0.12f, 0.85f});
    GHUI::PushStyleColor(GHUICol_ButtonActive, {0.60f, 0.18f, 0.18f, 1.0f});
    GHUI::PushStyleColor(GHUICol_ButtonHovered, {0.70f, 0.22f, 0.22f, 1.0f});

    std::string label = std::string(GetNameMsg() ? GetNameMsg() : GetConfigName()) + " !";
    bool leftPressed = false;
    bool rightPressed = false;

    if (opend->getUiMode() == OpenD::UiMode::GamePad)
    {
        GHUIButtonFlags buttonFlags = GHUI::LongPressButton(label.c_str(), GHUI::GetStyle().OpenDModuleSize);
        leftPressed = buttonFlags & GHUIButtonFlags_MouseButtonLeft;
        rightPressed = buttonFlags & GHUIButtonFlags_MouseButtonRight;
    }
    else if (opend->getUiMode() == OpenD::UiMode::Controller)
    {
        leftPressed = GHUI::Selectable(label.c_str(), false);
        rightPressed = GHUI::IsItemFocused() && _BUTTON_L;
    }

    const char *tooltip = opend ? opend->getOpenDMsgTable()[OPEN_D_MESSAGE_EXCEPTION_MODULE_TOOLTIP] : nullptr;
    GHUI::SetItemTooltip(tooltip ? tooltip : "An exception occurred, so this module has been stopped.\n%s\nTouch to enable and retry. Long press/open-config action opens settings.",
                         exceptionReason.empty() ? (opend ? opend->getOpenDMsgTable()[OPEN_D_MESSAGE_EXCEPTION_UNKNOWN] : "Unknown exception") : exceptionReason.c_str());

    if (leftPressed)
    {
        ClearExceptionBlock();
        EnableActive();
    }
    if (rightPressed)
    {
        ClearExceptionBlock();
        OpenConfig();
    }

    GHUI::PopStyleColor(3);
}

void OpenDModule::SafeModuleBackground()
{
    if (exceptionBlocked)
        return;

    try
    {
        ModuleBackground();
    }
    catch (const std::exception &e)
    {
        HandleException("ModuleBackground", e.what());
    }
    catch (...)
    {
        HandleException("ModuleBackground", opend ? opend->getOpenDMsgTable()[OPEN_D_MESSAGE_EXCEPTION_UNKNOWN] : "Unknown exception");
    }
}

void OpenDModule::SafeModuleForeground()
{
    if (exceptionBlocked)
    {
        DrawExceptionRecoveryButton();
        return;
    }

    try
    {
        ModuleForeground();
    }
    catch (const std::exception &e)
    {
        HandleException("ModuleForeground", e.what());
    }
    catch (...)
    {
        HandleException("ModuleForeground", opend ? opend->getOpenDMsgTable()[OPEN_D_MESSAGE_EXCEPTION_UNKNOWN] : "Unknown exception");
    }
}

void OpenDModule::ModuleForeground()
{
    if(opend->getUiMode() == OpenD::UiMode::GamePad)
    {
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[colButton]);
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[colButtonActive]);
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[colButtonHovered]);

        if(!disableFlags.empty()) GHUI::PushStyleVar(GHUIStyleVar_Alpha, GHUI::GetStyle().Alpha * 0.5f);
        GHUIButtonFlags buttonFlags = GHUI::LongPressButton(moduleMsgStr ? moduleMsgStr : opend->getOpenDMsgTable()[moduleMsgId], GHUI::GetStyle().OpenDModuleSize);
        if(!disableFlags.empty()) GHUI::PopStyleVar();
        
        for (auto &f : disableFlags)
            GHUI::SetItemTooltip("%s %s", opend->getOpenDMsgTable()[f.title], opend->getOpenDMsgTable()[f.reason]);

        if (buttonFlags & GHUIButtonFlags_MouseButtonLeft)
        {
            mc::ConsoleUIController::GetUIController()->PlayUISFX(*(mc::SoundEvent **) 0x109C6260_IA);
            if (disableFlags.empty())
                OpenDModule::EnableActive();
            else
                for (auto &f : disableFlags)
                {
                    opend->getNoticeUI()->notify(opend->getOpenDMsgTable()[f.title], opend->getOpenDMsgTable()[f.reason], 3.0f);
                }
        }
        if (buttonFlags & GHUIButtonFlags_MouseButtonRight)
        {
            mc::ConsoleUIController::GetUIController()->PlayUISFX(*(mc::SoundEvent **) 0x109C61AC_IA);
            OpenDModule::OpenConfig();
        }
        GHUI::PopStyleColor(3);
    }
    else if(opend->getUiMode() == OpenD::UiMode::Controller)
    {
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[colButton]);
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[colButtonActive]);
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[colButtonHovered]);

        if(!disableFlags.empty()) GHUI::PushStyleVar(GHUIStyleVar_Alpha, GHUI::GetStyle().Alpha * 0.5f);
        if(GHUI::Selectable(moduleMsgStr ? moduleMsgStr : opend->getOpenDMsgTable()[moduleMsgId], colButton == OPEN_D_COLORS_ENABLE_MODULE_BACKGROUND))
        {
            mc::ConsoleUIController::GetUIController()->PlayUISFX(*(mc::SoundEvent **) 0x109C6260_IA);
            if (disableFlags.empty())
                OpenDModule::EnableActive();
            else
                for (auto &f : disableFlags)
                {
                    opend->getNoticeUI()->notify(opend->getOpenDMsgTable()[f.title], opend->getOpenDMsgTable()[f.reason], 3.0f);
                }
        }
        if(!disableFlags.empty()) GHUI::PopStyleVar();
        if(GHUI::IsItemFocused() && _BUTTON_L){
            mc::ConsoleUIController::GetUIController()->PlayUISFX(*(mc::SoundEvent **) 0x109C61AC_IA);
            OpenDModule::OpenConfig();
        }
        
        for (auto &f : disableFlags)
            GHUI::SetItemTooltip("%s %s", opend->getOpenDMsgTable()[f.title], opend->getOpenDMsgTable()[f.reason]);
        GHUI::PopStyleColor(3);
    }
    
}

void OpenDModule::ModuleConfigMenu()
{
    GHUI::SeparatorText(moduleMsgStr ? moduleMsgStr : opend->getOpenDMsgTable()[moduleMsgId]);
    if(GHUI::TreeNode(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MODULE_CONTROLS]))
    {
        GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MODULE_CONTROLS_UI_TRIGGER]);
        activeControlsUI.Update();
        InsertConfig("active_button_code", (int)activeControlsUI.GetButtonCode());
        GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MODULE_CONTROLS_UI_OPEN_CONFIG]);
        openConfigControlsUI.Update();
        InsertConfig("open_config_button_code", (int)openConfigControlsUI.GetButtonCode());
        ModuleConfigMenuControlsUI();
        GHUI::TreePop();
    }
}

void OpenDModule::Main()
{
}
