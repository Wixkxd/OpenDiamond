#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"

#include <unordered_map>
#include <vector>

class OpenD;

class MCModuleList : public OpenDToggleModule
{
private:
    struct ModuleDrawInfo
    {
        OpenDToggleModule *module;
        GHVec2 textSize;
    };

    struct AnimState
    {
        float progress = 0.0f;
        bool target = false;
    };

    std::string lastLangCode;

    std::unordered_map<OpenDToggleModule*, AnimState> animStates;
    std::unordered_map<OpenDToggleModule*, bool> moduleFilters;
    std::unordered_map<OpenDToggleModule*, GHVec2> cachedTextSizes;
    std::vector<OpenDToggleModule*> cachedFilteredModules;
    bool textSizeCacheDirty;
    bool filteredModulesCacheDirty;
    GHVec2 lastFrameDisplaySize;
    
    void UpdateFilteredModulesCache();
    void UpdateTextSizeCache();

    float EaseInOut(float t);

    float backgroundColor[4] = {0.0f, 0.0f, 0.0f, 0.5f};
    float textColor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float scale{1.0f};
    float rounding{5.0f};

public:
    MCModuleList(OpenD *opend);

    void SyncConfig(toml::table &config) override;
    void ModuleConfigMenu() override;

    void Main() override;
};
