#include "MCModuleList.h"

#include <opend/ui/OpenD.h>
#include <algorithm>
#include <cmath>

MCModuleList::MCModuleList(OpenD *opend)
    : OpenDToggleModule(opend, ("ModuleList"), OPEN_D_MESSAGE_MISC_MODULE_LIST, OPEN_D_TEXTURE_NULL, true),
      cachedTextSizes(),
      cachedFilteredModules(),
      textSizeCacheDirty(true),
      filteredModulesCacheDirty(true),
      lastFrameDisplaySize({0.0f, 0.0f})
{
}

void MCModuleList::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);
    
    auto ibackgroundColor = GetConfig(("background_color"), (int) uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
    GHVec4 v4backgroundColor = GHColor(ibackgroundColor);
    backgroundColor[0] = v4backgroundColor.x; backgroundColor[1] = v4backgroundColor.y;
    backgroundColor[2] = v4backgroundColor.z; backgroundColor[3] = v4backgroundColor.w;

    auto itextColor = GetConfig(("text_color"), (int) uint(GHColor(textColor[0], textColor[1], textColor[2], textColor[3])));
    GHVec4 v4textColor = GHColor(itextColor);
    textColor[0] = v4textColor.x; textColor[1] = v4textColor.y;
    textColor[2] = v4textColor.z; textColor[3] = v4textColor.w;

    scale = GetConfig(("scale"), 1.0f);
    rounding = GetConfig(("rounding"), 5.0f);

    for (auto &category : opend->getCategories())
    {
        for (auto &module : category->GetModules())
        {
            if (!module->IsToggleModule())
                continue;

            auto *toggleModule = static_cast<OpenDToggleModule*>(module);
            std::string configId = std::string(("filter_")) + toggleModule->GetConfigName();

            bool enabled = GetConfig(configId.c_str(), true);
            moduleFilters[toggleModule] = enabled;
        }
    }
    
    filteredModulesCacheDirty = true;
    textSizeCacheDirty = true;
}

void MCModuleList::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();

    GHUI::ColorEdit4(("BackgroundColor"), backgroundColor, GHUIColorEditFlags_NoInputs);
    GHUI::ColorEdit4(("TextColor"), textColor, GHUIColorEditFlags_NoInputs);
    GHUI::SliderFloat(("Scale"), &scale, 0.0f, 10.0f);
    GHUI::SliderFloat(("Rounding"), &rounding, 0.0f, 10.0f);

    InsertConfig(("background_color"), (int)uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
    InsertConfig(("text_color"), (int)uint(GHColor(textColor[0], textColor[1], textColor[2], textColor[3])));
    InsertConfig(("scale"), 1.0f);
    InsertConfig(("rounding"), 5.0f);

    GHUI::Separator();

    if (GHUI::TreeNode(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_MODULE_LIST_FILTER]))
    {
        bool filterChanged = false;
        
        for (auto &category : opend->getCategories())
        {
            auto modules = category->GetModules();
            if (modules.empty())
                continue;
            
            if (GHUI::TreeNode(opend->getOpenDMsgTable()[category->GetNameMsgId()]))
            {
                for (auto &module : modules)
                {
                    if (!module->IsToggleModule())
                        continue;

                    auto *toggleModule = static_cast<OpenDToggleModule*>(module);
                    std::string configId = std::string(("filter_")) + toggleModule->GetConfigName();

                    bool currentValue = std::string(module->GetConfigName()) != GetConfigName();
                    auto it = moduleFilters.find(toggleModule);
                    if (it != moduleFilters.end())
                        currentValue = it->second;

                    bool uiValue = currentValue;
                    GHUI::Checkbox(toggleModule->GetNameMsg(), &uiValue);

                    if (uiValue != currentValue)
                        filterChanged = true;

                    moduleFilters[toggleModule] = uiValue;
                    InsertConfig(configId.c_str(), uiValue);
                }

                GHUI::TreePop();
            }
        }
        
        if (filterChanged)
        {
            filteredModulesCacheDirty = true;
            textSizeCacheDirty = true;
        }
        
        GHUI::TreePop();
    }
}

float MCModuleList::EaseInOut(float t)
{
    return -(std::cos(M_PI * t) - 1.0f) / 2.0f;
}

void MCModuleList::UpdateFilteredModulesCache()
{
    if (!filteredModulesCacheDirty)
        return;
        
    cachedFilteredModules.clear();
    cachedFilteredModules.reserve(64);
    
    for (auto &category : opend->getCategories())
    {
        for (auto &module : category->GetModules())
        {
            if (!module->IsToggleModule())
                continue;

            auto *toggleModule = static_cast<OpenDToggleModule*>(module);

            auto filterIt = moduleFilters.find(toggleModule);
            bool filterEnabled = (filterIt != moduleFilters.end()) ? filterIt->second : std::string(module->GetConfigName()) != GetConfigName();
            if (!filterEnabled)
                continue;

            cachedFilteredModules.push_back(toggleModule);
        }
    }
    
    filteredModulesCacheDirty = false;
}

void MCModuleList::UpdateTextSizeCache()
{
    if (!textSizeCacheDirty)
        return;
        
    cachedTextSizes.clear();
    cachedTextSizes.reserve(cachedFilteredModules.size());
    
    for (auto *toggleModule : cachedFilteredModules)
    {
        const char *moduleNameMsg = toggleModule->GetNameMsg();
        GHVec2 textSize = GHUI::CalcTextSize(moduleNameMsg);
        cachedTextSizes[toggleModule] = textSize;
    }
    
    textSizeCacheDirty = false;
}

void MCModuleList::Main()
{
    if (!IsEnable())
        return;
    
    if (std::string currentLang = opend->getOpenDMsgTable().getCurrentlngCode();
        currentLang != lastLangCode)
    {
        textSizeCacheDirty = true;
        lastLangCode = currentLang;
    }

    constexpr float animSpeed = 0.08f;
    
    UpdateFilteredModulesCache();
    UpdateTextSizeCache();

    std::vector<ModuleDrawInfo> allModules;
    allModules.reserve(cachedFilteredModules.size());
    
    for (auto *toggleModule : cachedFilteredModules)
    {
        auto textSizeIt = cachedTextSizes.find(toggleModule);
        if (textSizeIt != cachedTextSizes.end())
        {
            allModules.push_back({toggleModule, textSizeIt->second});
            
            auto &state = animStates[toggleModule];
            state.target = toggleModule->IsEnable();
        }
    }

    for (auto &pair : animStates)
    {
        auto &state = pair.second;
        if (state.target)
            state.progress = std::min(state.progress + animSpeed, 1.0f);
        else
            state.progress = std::max(state.progress - animSpeed, 0.0f);
    }

    std::vector<ModuleDrawInfo> drawModules;
    drawModules.reserve(allModules.size());
    for (auto &info : allModules)
    {
        auto it = animStates.find(info.module);
        if (it != animStates.end() && it->second.progress > 0.0f)
            drawModules.push_back(info);
    }

    std::sort(drawModules.begin(), drawModules.end(),
            [](const ModuleDrawInfo &a, const ModuleDrawInfo &b) {
                if (a.textSize.x != b.textSize.x)
                    return a.textSize.x > b.textSize.x;
                return std::strcmp(a.module->GetNameMsg(), b.module->GetNameMsg()) < 0;
            });

    GHDrawList *drawList = GHUI::GetBackgroundDrawList();

    constexpr float paddingX = 2.5f;

    std::vector<float> heightsF;
    std::vector<float> easeds;
    heightsF.reserve(drawModules.size());
    easeds.reserve(drawModules.size());

    float totalHeight = 0.0f;
    for (auto &info : drawModules)
    {
        float p = animStates[info.module].progress;
        float e = EaseInOut(p);
        float h = info.textSize.y * e;
        heightsF.push_back(h);
        easeds.push_back(e);
        totalHeight += h;
    }

    GHVec2 displaySize = GHUI::GetIO().DisplaySize;
    float screenWidth  = displaySize.x;
    float screenHeight = displaySize.y;
    float scale_ = scale;

    if (totalHeight > 0.0f)
    {
        float maxWidth = 0.0f;
        for (auto &info : drawModules)
            maxWidth = std::max(maxWidth, info.textSize.x + paddingX * 2.0f);

        float maxScaleByHeight = screenHeight / totalHeight;
        float maxScaleByWidth  = screenWidth  / maxWidth;
        float maxAllowedScale  = std::min(maxScaleByHeight, maxScaleByWidth);

        if (totalHeight * scale > screenHeight || maxWidth * scale > screenWidth)
            scale_ = std::min(scale, maxAllowedScale);
        else
            scale_ = scale;
    }

    float originFontSize = drawList->_Data->FontSize;
    drawList->_Data->FontSize = originFontSize * scale_;

    std::vector<float> scaledHeightsF(heightsF.size());
    for (size_t i = 0; i < heightsF.size(); ++i)
        scaledHeightsF[i] = heightsF[i] * scale_;

    const size_t n = scaledHeightsF.size();
    std::vector<int> heightsPx(n, 0);
    if (n > 0)
    {
        std::vector<int> floors(n, 0);
        std::vector<std::pair<float, int>> fracs;
        fracs.reserve(n);

        int sumFloors = 0;
        float sumExact = 0.0f;
        for (size_t i = 0; i < n; ++i)
        {
            float v = scaledHeightsF[i];
            int f = (int) std::floor(v);
            floors[i] = f;
            sumFloors += f;
            sumExact += v;
            fracs.emplace_back(v - (float) f, (int) i);
        }

        int target = (int)std::round(sumExact);
        int add = std::max(0, target - sumFloors);
        std::sort(fracs.begin(), fracs.end(),
                [](const auto &a, const auto &b) {
                    return a.first > b.first;
                });

        heightsPx = floors;
        for (int k = 0; k < add && k < (int) n; ++k)
            heightsPx[fracs[k].second] += 1;
    }

    drawList->PushClipRect({0.0f, 0.0f}, {screenWidth, screenHeight});

    int y = 0;
    for (size_t i = 0; i < drawModules.size(); i++)
    {
        int hpx = heightsPx[i];
        if (hpx <= 0)
            continue;

        auto &info = drawModules[i];

        float width = (info.textSize.x + paddingX * 2.0f) * scale_;
        float rounding_ = (i + 1 < drawModules.size()) ? std::min((width - (drawModules[i + 1].textSize.x + paddingX * 2.0f) * scale_) * 0.5f, rounding * scale_) : rounding * scale_;
        float e = easeds[i];

        float rectY0 = (float) y;
        float rectY1 = rectY0 + hpx;
        
        float animatedRectY0 = rectY0 - hpx * (1.0f - e);
        float animatedRectY1 = rectY1;

        drawList->PushClipRect({0.0f, rectY0}, {width, animatedRectY1});
        
        drawList->AddRectFilled(
            {0.0f, animatedRectY0},
            {width, animatedRectY1},
            GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3]),
            rounding_,
            GHDrawFlags_RoundCornersBottomRight);

        if (hpx > 1)
        {
            float textX = paddingX * scale_ - (paddingX * scale_ + info.textSize.x * scale_) * (1.0f - e);
            drawList->AddText(
                {textX, rectY0},
                GHColor(textColor[0], textColor[1], textColor[2], textColor[3]),
                info.module->GetNameMsg());
        }
        
        drawList->PopClipRect();

        y += hpx;
    }

    drawList->PopClipRect();
    
    drawList->_Data->FontSize = originFontSize;
    
    lastFrameDisplaySize = displaySize;
}