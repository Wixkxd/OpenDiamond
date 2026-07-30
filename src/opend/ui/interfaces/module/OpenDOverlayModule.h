#pragma once

#include "OpenDToggleModule.h"

#include "../../ghui/ghui.h"
#include "../../ghui/ghui_internal.h"

#include <map>
#include <string>

class OpenD;

class OpenDOverlayModule : public OpenDToggleModule
{
    std::map<std::string, GHVec2> positions;
    int64_t saveTime{0};
    bool isImmobilize{false};
    int overlayPriorityLevel{5};

    void ApplyOverlayPriority();
public:
    OpenDOverlayModule(OpenD *opend, const char *configName, EOpenDMessageTable moduleMsgId, EOpenDTextureId moduleIconTexId, bool value = false);
    virtual ~OpenDOverlayModule();
    virtual void Overlay(const char *id, std::function<void()> draw, GHVec2 formSize, unsigned int col, GHVec2 defaultPos = {0.0f}, float rounding = 0.0f);
    virtual void SyncConfig(toml::table &config) override;
    virtual void ModuleBackground() override;
    virtual void ModuleConfigMenu() override;
};
