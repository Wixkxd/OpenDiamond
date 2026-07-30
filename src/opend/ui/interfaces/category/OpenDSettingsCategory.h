#pragma once

#include <vector>

#include "../../ghui/ghui.h"
#include "../../string/EOpenDMessageTable.h"
#include "../../texture/EOpenDTextureId.h"
#include "../OpenDControlsUI.h"

#include "OpenDCategory.h"

class OpenD;

class OpenDSettingsCategory : public OpenDCategory
{
private:
    int selectedCategory = 0;
    OpenDControlsUI mainUIControls;

public:
    OpenDSettingsCategory(OpenD *opend);
    ~OpenDSettingsCategory();

    template<typename T>
    inline T GetConfig(const char *id, T d);
    template<typename T>
    inline void InsertConfig(const char *id, T value);

    virtual void CategoryBackground() override;
    virtual void CategoryForeground() override;

private:
    // Initialization
    void InitializeSettings();
    
    // UI Drawing methods
    void DrawBackgroundAndHeader();
    void DrawTabSelector();
    void DrawTabButton(EOpenDMessageTable messageId, int tabIndex);
    void DrawSettingsContent();
    
    // Settings category drawing methods
    void DrawLanguageSettings();
    void DrawInputSettings();
    void DrawThemeSettings();
    void DrawMiscSettings();
    void DrawAboutSettings();
    
#if OPEND_EDITION >= OPEND_EDITION_DEV
    void DrawDeveloperSettings();
#endif
    
    // Helper methods
    void ChangeLanguage(const std::string& languageName);
};

template<typename T>
inline T OpenDSettingsCategory::GetConfig(const char *id, T d)
{
    using CT = typename toml::type_converter<T>::type;

    auto &config = OpenDCategory::GetConfig();
    auto element = config[id];

    if (element.is<CT>())
        return static_cast<T>(CT(*element.as<CT>()));
    else
        return d;
}

template<typename T>
inline void OpenDSettingsCategory::InsertConfig(const char *id, T value)
{
    using CT = typename toml::type_converter<T>::type;

    auto table = &OpenDCategory::GetConfig();
    auto element = table->get(id);

    if (element && element->is<CT>()) {
        if (CT(value) != *element->as<CT>()) {
            table->insert_or_assign(id, toml::value<CT>(CT(value)));
            SaveConfig();
        }
    } else {
        table->insert_or_assign(id, toml::value<CT>(CT(value)));
        SaveConfig();
    }
}
