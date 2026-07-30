#pragma once

#include <string>
#include <vector>

#include <libs/toml.hpp>

#include "../../ghui/ghui.h"
#include "../../ghui/ghui_internal.h"
#include "../../string/EOpenDMessageTable.h"
#include "../../texture/EOpenDTextureId.h"

#include "../OpenDControlsUI.h"
#include "../category/OpenDCategory.h"
#include "../module/OpenDModule.h"

class OpenD;
class OpenDCategory;

class OpenDModule
{
public:
    OpenDModule(OpenD *opend, const char *configName, EOpenDMessageTable moduleMsgId, EOpenDTextureId moduleIconTexId);
    virtual ~OpenDModule();

    inline const char *GetConfigName() const { return configName; }
    inline OpenDCategory *GetCategory() const { return category; }
    virtual const char *GetNameMsg() const;
    virtual EOpenDTextureId GetIconTexId() const { return moduleIconTexId; }
    virtual inline bool IsToggleModule() const { return false; }
    virtual inline bool IsActive() const { return isAction; }
    virtual inline bool IsEnable() const { return false; }
    virtual inline void EnableActive() { isAction = true; }
    virtual inline void DisableActive() { isAction = false; }
    virtual inline void OpenConfig() { isConfig = true; }
    virtual void PushDisableModuleFlag(EOpenDMessageTable title, EOpenDMessageTable reason, EOpenDTextureId texture = OPEN_D_TEXTURE_NULL);
    virtual void PopDisableModuleFlag(EOpenDMessageTable title, EOpenDMessageTable reason, EOpenDTextureId texture = OPEN_D_TEXTURE_NULL);
    virtual inline void SetModuleButtonColor(int colButton, int colButtonActive, int colButtonHovered);
    virtual inline void SetModuleMsgStr(const char *msg){ moduleMsgStr = msg; };
    virtual inline void SetConfigName(const char *configName){ this->configName = configName; };
    inline void SetCategory(OpenDCategory *category) { this->category = category; };
    inline int GetPriority() const { return priority; }
    template<typename T>
    inline T GetConfig(const char *id, T d);
    template<typename T>
    inline void InsertConfig(const char *id, T value);
    virtual void SyncConfig(toml::table &config);
    virtual void ModuleBackground();
    virtual void ModuleForeground();
    virtual void ModuleConfigMenu();
    virtual void ModuleConfigMenuControlsUI(){};
    virtual void Main();
    void SafeModuleBackground();
    void SafeModuleForeground();
    bool IsExceptionBlocked() const { return exceptionBlocked; }
    void ClearExceptionBlock();

private:
    const char *configName;
    OpenDCategory *category;
    EOpenDMessageTable moduleMsgId;
    const char *moduleMsgStr;
    EOpenDTextureId moduleIconTexId;
    bool isAction;
    bool isConfig;
    bool exceptionBlocked{false};
    std::string exceptionReason{};
    int colButton;
    int colButtonActive;
    int colButtonHovered;

    struct DisableFlag
    {
        EOpenDMessageTable title;
        EOpenDMessageTable reason;
        EOpenDTextureId texture;
    };

protected:
    OpenD *opend;
    OpenDControlsUI activeControlsUI;
    bool activeControlsUIHoldFlag;
    OpenDControlsUI openConfigControlsUI;
    bool openConfigControlsUIHoldFlag;

    OpenDCategory *old_category;

    std::vector<DisableFlag> disableFlags;

    // モジュール優先度 (低い値ほど先に実行される)
    int priority = 1000;

    bool IsConfig() const { return isConfig; }
    void DisableConfig() { isConfig = false; }
    void HandleException(const char *stage, const char *reason);
    void DrawExceptionRecoveryButton();

    // 優先度設定関数
    void SetPriority(int priority) { this->priority = priority; }
};

inline void OpenDModule::SetModuleButtonColor(int colButton, int colButtonActive, int colButtonHovered)
{
    this->colButton = colButton;
    this->colButtonActive = colButtonActive;
    this->colButtonHovered = colButtonHovered;
};

template<typename T>
inline T OpenDModule::GetConfig(const char *id, T d)
{
    using CT = typename toml::type_converter<T>::type;
    if (!GetCategory())
        return d;

    auto &config = GetCategory()->GetConfig();
    auto element = config[GetConfigName()][id];

    if (element.is<CT>())
        return (T) CT(*element.as<CT>());
    else
        return d;
}

template<typename T>
inline void OpenDModule::InsertConfig(const char *id, T value)
{
    using CT = typename toml::type_converter<T>::type;
    if (!GetCategory())
        return;

    auto &config = GetCategory()->GetConfig();

    if (!config[GetConfigName()].is_table())
    {
        config.insert_or_assign(GetConfigName(), toml::table{});
    }

    auto table = config[GetConfigName()].as_table();
    auto element = table->get(id);

    if (element && element->template is<CT>())
    {
        if (CT(value) != *element->template as<CT>())
        {
            table->insert_or_assign(id, toml::value<CT>(CT(value)));
            GetCategory()->SaveConfig();
        }
    }
    else
    {
        table->insert_or_assign(id, toml::value<CT>(CT(value)));
        GetCategory()->SaveConfig();
    }
}
