#pragma once

#include "OpenDModule.h"

class OpenDToggleModule : public OpenDModule
{
    bool isToggleAction;
    bool value;
    bool valueSave;
    bool disableModuleOriginValue;
    OpenDControlsUI enableControlsUI;
    bool enableControlsUIHoldFlag;
    OpenDControlsUI disableControlsUI;
    bool disableControlsUIHoldFlag;
public:
    OpenDToggleModule(OpenD *opend, const char *configName, EOpenDMessageTable moduleMsgId, EOpenDTextureId moduleIconTexId, bool value = false);
    virtual ~OpenDToggleModule();
    virtual inline bool IsToggleModule() const override { return true; }
    virtual inline bool IsActive() const { return isToggleAction; }
    virtual inline void EnableActive() { isToggleAction = true; }
    virtual inline void DisableActive() { isToggleAction = false; }
    virtual void PushDisableModuleFlag(EOpenDMessageTable title, EOpenDMessageTable reason, EOpenDTextureId texture = OPEN_D_TEXTURE_NULL);
    virtual void PopDisableModuleFlag(EOpenDMessageTable title, EOpenDMessageTable reason, EOpenDTextureId texture = OPEN_D_TEXTURE_NULL);
    virtual inline void EnableToggle() { value = true; }
    virtual inline void DisableToggle() { value = false; }
    virtual inline void EnableSaveToggle() { valueSave = true; }
    virtual inline void DisableSaveToggle() { valueSave = false; }
    virtual inline bool IsEnable() const { return value; } 
    virtual void SyncConfig(toml::table &config) override;
    virtual void ModuleBackground() override;
    virtual void ModuleForeground() override;
    virtual void ModuleConfigMenuControlsUI() override;
};