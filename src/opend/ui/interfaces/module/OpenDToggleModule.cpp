#include "OpenDToggleModule.h"

#include <libs/toml.hpp>

#include "../../OpenD.h"
#include "../category/OpenDCategory.h"

OpenDToggleModule::OpenDToggleModule(OpenD *opend, const char *configName, EOpenDMessageTable moduleMsgId, EOpenDTextureId moduleIconTexId, bool value)
    : OpenDModule(opend, configName, moduleMsgId, moduleIconTexId), isToggleAction(false), value(value), valueSave(true), disableModuleOriginValue(false)
    , enableControlsUI(opend, (configName + std::string("Enable")).c_str(), 0)
    , enableControlsUIHoldFlag(false)
    , disableControlsUI(opend, (configName + std::string("Disable")).c_str(), 0)
    , disableControlsUIHoldFlag(false)
{
    opend->registerToggleModule(configName, this);
}

OpenDToggleModule::~OpenDToggleModule()
{
}

void OpenDToggleModule::PushDisableModuleFlag(EOpenDMessageTable title, EOpenDMessageTable reason, EOpenDTextureId texture)
{
    if(disableFlags.empty() && IsEnable())
    {
        OpenDModule::EnableActive();
        disableModuleOriginValue = true;
    }
    OpenDModule::PushDisableModuleFlag(title, reason, texture);
}

void OpenDToggleModule::PopDisableModuleFlag(EOpenDMessageTable title, EOpenDMessageTable reason, EOpenDTextureId texture)
{
    OpenDModule::PopDisableModuleFlag(title, reason, texture);
    if(disableFlags.empty() && disableModuleOriginValue)
    {
        OpenDModule::EnableActive();
        disableModuleOriginValue = false;
    }
}

void OpenDToggleModule::SyncConfig(toml::table &config)
{
    OpenDModule::SyncConfig(config);
    if (config["enable"].is_boolean() && value != bool(config["enable"].value_or(value)))
    {
        DEBUG_FUNCTION_LINE("%d, %d", value, config["enable"].value_or(value));
        OpenDModule::EnableActive();
    }
    enableControlsUI.SetButtonCode(GetConfig("enable_button_code", (int)enableControlsUI.GetButtonCode()));
    disableControlsUI.SetButtonCode(GetConfig("disable_button_code", (int)disableControlsUI.GetButtonCode()));
}

void OpenDToggleModule::ModuleBackground()
{
    if(disableFlags.empty())
    {
        if(!enableControlsUIHoldFlag && enableControlsUI.Hold() && !IsEnable())
        {
            OpenDModule::EnableActive();
        }
        if(!disableControlsUIHoldFlag && disableControlsUI.Hold() && IsEnable())
        {
            OpenDModule::EnableActive();
        }
    }

    enableControlsUIHoldFlag = enableControlsUI.Hold();
    disableControlsUIHoldFlag = disableControlsUI.Hold();

    if (OpenDModule::IsActive())
    {
        value = !value;
        if(valueSave)
        {
            auto &config = GetCategory()->GetConfig();
            if (!config[GetConfigName()].is_table())
                config.as_table()->insert_or_assign(GetConfigName(), toml::table());
            config[GetConfigName()].as_table()->insert_or_assign("enable", toml::value<bool>(value));
            GetCategory()->SaveConfig();
        }
        OpenDToggleModule::EnableActive();
        OpenDModule::DisableActive();
    }

    OpenDModule::ModuleBackground();
}

void OpenDToggleModule::ModuleForeground()
{
    //GHDrawList *drawList = GHUI::GetFormDrawList();
    //GHVec2 originPos = GHUI::GetCursorPos();

    if (value || disableModuleOriginValue)
        SetModuleButtonColor(OPEN_D_COLORS_ENABLE_MODULE_BACKGROUND, OPEN_D_COLORS_ENABLE_MODULE_ACTIVE_BACKGROUND, OPEN_D_COLORS_ENABLE_MODULE_HOVER_BACKGROUND);
    else
        SetModuleButtonColor(OPEN_D_COLORS_MODULE_BACKGROUND, OPEN_D_COLORS_MODULE_ACTIVE_BACKGROUND, OPEN_D_COLORS_MODULE_HOVER_BACKGROUND);

    OpenDModule::ModuleForeground();
}

void OpenDToggleModule::ModuleConfigMenuControlsUI()
{
    GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MODULE_CONTROLS_UI_ENABLE]);
    enableControlsUI.Update();
    InsertConfig("enable_button_code", (int)enableControlsUI.GetButtonCode());
    GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MODULE_CONTROLS_UI_DISABLE]);
    disableControlsUI.Update();
    InsertConfig("disable_button_code", (int)disableControlsUI.GetButtonCode());
}
