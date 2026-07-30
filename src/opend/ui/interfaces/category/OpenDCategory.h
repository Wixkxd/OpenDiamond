#pragma once

#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

#include <libs/thread_pool.hpp>
#include <libs/toml.hpp>

#include "../../ghui/ghui.h"
#include "../../string/EOpenDMessageTable.h"
#include "../../texture/EOpenDTextureId.h"

class OpenDTab;

class OpenD;
class OpenDModule;
class OpenDCategory
{
private:
    const char *configName;
    toml::table config;
    EOpenDMessageTable categoryMsgId;
    EOpenDTextureId categoryIconTexId;
    std::vector<OpenDModule *> modules;
    std::vector<OpenDTab *> tabs;
    std::string oldLngName;
    stb::thread_pool saveThreads;
    float saveInterval{0.0f};
    bool saveExecute{false};
    bool exceptionBlocked{false};
    std::string exceptionReason{};
protected:
    OpenD *opend;

public:
    OpenDCategory(OpenD *opend, const char *configName, EOpenDMessageTable categoryMsgId, EOpenDTextureId categoryIconTexId, std::vector<OpenDModule *> modules, std::vector<OpenDTab *> tabs = {});
    virtual ~OpenDCategory();

    void AddModule(OpenDModule *module);
    void RemoveModule(OpenDModule *module);
    void AddTab(OpenDTab *tab);
    inline const char *GetConfigName() const { return configName; }
    inline toml::table &GetConfig() { return config; }
    inline EOpenDMessageTable GetNameMsgId() const { return categoryMsgId; }
    inline EOpenDTextureId GetIconTexId() const { return categoryIconTexId; }
    inline std::vector<OpenDModule *> GetModules() { return modules; }
    inline std::vector<OpenDTab *> GetTabs() { return tabs; }
    void SaveConfig(){ saveExecute = true; };
    void ImmediateSaveConfig();
    void SortModule();
    void SafeCategoryBackground();
    void SafeCategoryForeground();
    bool IsExceptionBlocked() const { return exceptionBlocked; }
    void ClearExceptionBlock();
    virtual void CategoryBackground();
    virtual void CategoryForeground();
    virtual void Main();

private:
    void HandleException(const char *stage, const char *reason);
};
