#include "OpenDSettingsCategory.h"

#include <utils/VPadInput.h>

#include "../../OpenD.h"
#include "../../styles/OpenDTheme.h"

// Global variables (consider moving to a configuration class)
bool OpenDScreenButtonDisabled{false};
unsigned int OpenDMainMenuToggleButton{0};
bool OpenDMainMenuToggleButtonIsInputting{false};
bool DemoUIEnable{false};
bool OpenDDebugUtilsEnable{false};

namespace {
    // UI Constants
    struct UIConstants {
        static constexpr GHVec2 BACKGROUND_POS1 = {20.0f, 20.0f};
        static constexpr GHVec2 BACKGROUND_POS2 = {1140.0f, 700.0f};
        static constexpr GHU32 BACKGROUND_COLOR = 0xA0000000;
        static constexpr float BACKGROUND_ROUNDING = 10.0f;
        
        static constexpr float START_CURSOR_POS_X = 50.0f;
        static constexpr float START_CURSOR_Y1 = 40.0f;
        static constexpr float START_CURSOR_Y2 = 80.0f;
        static constexpr float FONT_SCALE_LARGE = 1.25f;
        static constexpr float FONT_SCALE_SMALL = 0.75f;
        static constexpr float FONT_SCALE_MEDIUM = 0.8f;
        static constexpr float FONT_SCALE_DEFAULT = 1.0f;
        
        static constexpr GHVec2 LINE_POS1 = {50.0f, 115.0f};
        static constexpr GHVec2 LINE_POS2 = {1110.0f, 115.0f};
        
        static constexpr GHVec2 RECT_POS1 = {50.0f, 140.0f};
        static constexpr GHVec2 RECT_POS2 = {1110.0f, 190.0f};
        static constexpr float RECT_ROUNDING = 10.0f;
        
        static constexpr GHVec2 TAB_CURSOR_POS = {70.0f, 145.0f};
        static constexpr GHVec2 CONTENT_CURSOR_POS = {50.0f, 200.0f};
        
        static constexpr GHVec4 HEADER_COLOR = {0.145f, 0.145f, 0.145f, 1.0f};
        static constexpr GHVec2 TEXT_ALIGN = {0.5f, 0.5f};
        static constexpr GHVec2 SELECTABLE_SIZE = {150.0f, 40.0f};
        static constexpr GHVec2 CHILD_SIZE = {1060.0f, 480.0f};
    };
}

OpenDSettingsCategory::OpenDSettingsCategory(OpenD *opend)
    : OpenDCategory(opend, ("Settings"), OPEN_D_MESSAGE_SETTINGS, OPEN_D_TEXTURE_CATEGORY_SETTINGS, {})
    , mainUIControls(opend, ("MainUIControls"), BUTTON_L | BUTTON_R | BUTTON_UP)
{
    InitializeSettings();
}

OpenDSettingsCategory::~OpenDSettingsCategory()
{
}

void OpenDSettingsCategory::InitializeSettings()
{
    // Initialize language settings
    auto languageStr = GetConfig(("language"), std::string());
    if (languageStr.empty()) {
        opend->getOpenDMsgTable().setLanguage(
            opend->getOpenDMsgTable().getLanguageInfos()[1].languageName
        );
    } else {
        opend->getOpenDMsgTable().setLanguage(languageStr);
    }
    
    // その他の設定を初期化
    OpenDScreenButtonDisabled = GetConfig(("screen_button_disabled"), false);
    OpenDMainMenuToggleButton = GetConfig(("main_menu_toggle_button"), 
                                          static_cast<int>(mainUIControls.GetButtonCode()));
    
    // テーマ設定を初期化
    int baseTheme = GetConfig(("theme_base_theme"), static_cast<int>(StyleColors::THEME_DARK));
    if (baseTheme >= 0 && baseTheme < StyleColors::THEME_COUNT) {
        StyleColors::SetBaseTheme(static_cast<StyleColors::BaseTheme>(baseTheme));
    }
    
    int accentColor = GetConfig(("theme_accent_color"), static_cast<int>(OpenDTheme::ACCENT_GRAY));
    if (accentColor >= 0 && accentColor < OpenDTheme::ACCENT_COUNT) {
        OpenDTheme::SetAccent(static_cast<OpenDTheme::AccentColor>(accentColor));
    }
    
    // カスタムアクセント使用時はカスタムカラーをロード
    if (accentColor == OpenDTheme::ACCENT_CUSTOM) {
        float r = GetConfig(("theme_custom_color_r"), 0.98f);
        float g = GetConfig(("theme_custom_color_g"), 0.261f);
        float b = GetConfig(("theme_custom_color_b"), 0.684f);
        OpenDTheme::SetCustomAccentColor(GHVec4(r, g, b, 1.0f));
    }
    
    // レインボー速度設定をロード
    float rainbowSpeed = GetConfig(("theme_rainbow_speed"), 1.0f);
    OpenDTheme::SetRainbowSpeed(rainbowSpeed);
    
    // ベーステーマとアクセントカラーを適用
    opend->getOpenDStyleColors().ApplyBaseTheme();
    
    mainUIControls.SetButtonCode(OpenDMainMenuToggleButton);
}

void OpenDSettingsCategory::CategoryBackground()
{
    OpenDCategory::CategoryBackground();
}

void OpenDSettingsCategory::CategoryForeground()
{
    if (opend->getUiMode() == OpenD::UiMode::GamePad)
    {
        GHUI::PushID(("settings"));
        
        DrawBackgroundAndHeader();
        DrawTabSelector();
        DrawSettingsContent();
        
        GHUI::PopID();
    }
    else if (opend->getUiMode() == OpenD::UiMode::Controller)
    {
        if (GHUI::TreeNode(opend->getOpenDMsgTable()[GetNameMsgId()]))
        {
            GHUI::SeparatorText(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_LANGUAGE]);
            DrawLanguageSettings();

            GHUI::SeparatorText(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT]);
            DrawInputSettings();

            GHUI::SeparatorText(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_THEME]);
            DrawThemeSettings();

            GHUI::SeparatorText(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_MISC]);
            DrawMiscSettings();

            GHUI::SeparatorText(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_ABOUT]);
            DrawAboutSettings();
            
            GHUI::TreePop();
        }
    }
}

void OpenDSettingsCategory::DrawBackgroundAndHeader()
{
    GHDrawList *drawList = GHUI::GetFormDrawList();
    
    // Draw background
    GHVec4 bgColor = opend->getOpenDStyleColors()[GHUICol_FormBg];
    bgColor.w = 0.6f; // 半透明にする
    drawList->AddRectFilled(UIConstants::BACKGROUND_POS1, UIConstants::BACKGROUND_POS2, 
                           GHColor(bgColor), UIConstants::BACKGROUND_ROUNDING);
    
    // Draw header
    GHUI::SetCursorPos({UIConstants::START_CURSOR_POS_X, UIConstants::START_CURSOR_Y1});
    GHUI::BeginGroup();
    
    GHUI::SetFormFontScale(UIConstants::FONT_SCALE_LARGE);
    GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS]);
    
    GHUI::SetFormFontScale(UIConstants::FONT_SCALE_SMALL);
    GHUI::SetCursorPos({UIConstants::START_CURSOR_POS_X, UIConstants::START_CURSOR_Y2});
    GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_EXPLAIN]);
    
    GHUI::SetFormFontScale(UIConstants::FONT_SCALE_DEFAULT);
    
    // Draw separator line
    drawList->AddLine(UIConstants::LINE_POS1, UIConstants::LINE_POS2, 
                     GHColor(opend->getOpenDStyleColors()[GHUICol_Text]));
}

void OpenDSettingsCategory::DrawTabSelector()
{
    GHDrawList *drawList = GHUI::GetFormDrawList();
    
    // Draw tab background
    drawList->AddRectFilled(UIConstants::RECT_POS1, UIConstants::RECT_POS2, 
                           GHUI::GetColorU32(GHUICol_FrameBg), UIConstants::RECT_ROUNDING);
    
    GHUI::SetCursorPos(UIConstants::TAB_CURSOR_POS);
    GHUI::PushStyleColor(GHUICol_Header, UIConstants::HEADER_COLOR);
    GHUI::PushStyleVar(GHUIStyleVar_SelectableTextAlign, UIConstants::TEXT_ALIGN);
    GHUI::SetFormFontScale(UIConstants::FONT_SCALE_MEDIUM);
    
    DrawTabButton(OPEN_D_MESSAGE_SETTINGS_LANGUAGE, 0);
    GHUI::SameLine();
    DrawTabButton(OPEN_D_MESSAGE_SETTINGS_INPUT, 1);
    GHUI::SameLine();
    DrawTabButton(OPEN_D_MESSAGE_SETTINGS_THEME, 2);
    GHUI::SameLine();
    DrawTabButton(OPEN_D_MESSAGE_SETTINGS_MISC, 3);
    GHUI::SameLine();
    GHUI::SameLine();
    DrawTabButton(OPEN_D_MESSAGE_SETTINGS_ABOUT, 5);
    
    GHUI::SetFormFontScale(UIConstants::FONT_SCALE_DEFAULT);
    GHUI::PopStyleVar();
    GHUI::PopStyleColor();
    
    GHUI::SetCursorPos(UIConstants::CONTENT_CURSOR_POS);
}

void OpenDSettingsCategory::DrawTabButton(EOpenDMessageTable messageId, int tabIndex)
{
    if (GHUI::Selectable(opend->getOpenDMsgTable()[messageId], 
                        selectedCategory == tabIndex, 0, UIConstants::SELECTABLE_SIZE)) {
        selectedCategory = tabIndex;
    }
}

void OpenDSettingsCategory::DrawSettingsContent()
{
    GHUI::BeginChild(("OpenDSettingsCategory"), UIConstants::CHILD_SIZE, 
                    GHUIChildFlags_None, GHUIFormFlags_NoNav);
    
    switch (selectedCategory) {
        case 0:
            DrawLanguageSettings();
            break;
        case 1:
            DrawInputSettings();
            break;
        case 2:
            DrawThemeSettings();
            break;
        case 3:
            DrawMiscSettings();
            break;
        case 5:
            DrawAboutSettings();
            break;
    }
    
    GHUI::EndChild();
    GHUI::EndGroup();
}

void OpenDSettingsCategory::DrawLanguageSettings()
{
    static int selectedTmp = -1;
    
    static std::vector<OpenDMessageTable::LanguageInfo> languageInfos = opend->getOpenDMsgTable().getLanguageInfos();
    
    // Initialize selected language if not set
    if (selectedTmp == -1) {
        const std::string currentLanguage = opend->getOpenDMsgTable().getCurrentlngName();
        for (int i = 0; i < static_cast<int>(languageInfos.size()); i++) {
            if (languageInfos[i].languageName == currentLanguage) {
                selectedTmp = i;
                break;
            }
        }
    }
    
    // Draw language radio buttons
    for (int n = 0; n < static_cast<int>(languageInfos.size()); n++) {
        if (GHUI::RadioButton(languageInfos[n].languageName.c_str(), &selectedTmp, n)) {
            ChangeLanguage(languageInfos[n].languageName);
            selectedTmp = n;
        }
        
        // Add tooltip with translator info
        GHUI::SetItemTooltip(
            "%s%s\n%s%s",
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_LANGUAGE_TRANSLATOR], 
            languageInfos[n].translatorName.c_str(),
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_LANGUAGE_TRANSLATION_VERSION], 
            languageInfos[n].translationVer.c_str()
        );
    }
}

void OpenDSettingsCategory::DrawInputSettings()
{
    GHUI::SeparatorText(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_MAIN_MENU]);
    
    // Update main UI controls
    mainUIControls.Update();
    OpenDMainMenuToggleButton = mainUIControls.GetButtonCode();
    InsertConfig(("main_menu_toggle_button"), static_cast<int>(OpenDMainMenuToggleButton));
    OpenDMainMenuToggleButtonIsInputting = mainUIControls.IsInputting();
    
    // Screen button disabled toggle
    GHUI::BeginDisabled(!mainUIControls.GetButtonCode());
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_SCREEN_BUTTON_DISABLED], 
                      &OpenDScreenButtonDisabled);
    GHUI::EndDisabled();
    
    InsertConfig(("screen_button_disabled"), OpenDScreenButtonDisabled);
    
    // Show tooltip if button is not set
    if (!mainUIControls.GetButtonCode()) {
        GHUI::SetItemTooltip("%s", 
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_MAIN_MENU_BUTTON_NOT_SET]);
        OpenDScreenButtonDisabled = false;
    }
}

void OpenDSettingsCategory::DrawThemeSettings()
{
    // ベーステーマ選択
    GHUI::Text(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_THEME_BASE_THEME]);
    
    int currentBaseTheme = static_cast<int>(StyleColors::GetCurrentBaseTheme());
    const char* baseThemeNames[] = {
        "Dark", "White"
    };
    
    if (GHUI::Combo(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_THEME_BASE_THEME_SELECT], 
                    &currentBaseTheme, baseThemeNames, StyleColors::THEME_COUNT)) {
        StyleColors::SetBaseTheme(static_cast<StyleColors::BaseTheme>(currentBaseTheme));
        InsertConfig(("theme_base_theme"), currentBaseTheme);
        
        // ベーステーマ変更を即座に適用
        opend->getOpenDStyleColors().ApplyBaseTheme();
    }
    
    GHUI::Spacing();
    
    // アクセントカラー選択
    GHUI::Text(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_THEME_ACCENT_COLOR]);
    
    int currentAccent = static_cast<int>(OpenDTheme::GetCurrentAccent());
    const char* accentNames[] = {
        "Gray", "Blue", "Green", "Purple", "Orange", "Red", "Yellow", "Cyan", "Rainbow", "Custom"
    };
    
    if (GHUI::Combo(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_THEME_ACCENT_COLOR_SELECT], 
                    &currentAccent, accentNames, OpenDTheme::ACCENT_COUNT)) {
        OpenDTheme::SetAccent(static_cast<OpenDTheme::AccentColor>(currentAccent));
        InsertConfig(("theme_accent_color"), currentAccent);
        
        // テーマ変更を即座に適用
        opend->getOpenDStyleColors().ApplyTheme();
    }
    
    // カスタムカラーピッカー（カスタムが選択されている場合のみ表示）
    if (currentAccent == OpenDTheme::ACCENT_CUSTOM) {
        GHUI::Spacing();
        GHUI::Text(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_THEME_CUSTOM_COLOR]);
        
        GHVec4 customColor = OpenDTheme::GetCustomAccentColor();
        float colorArray[3] = {customColor.x, customColor.y, customColor.z};
        
        if (GHUI::ColorEdit3(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_THEME_CUSTOM_COLOR_PICKER], 
                            colorArray, GHUIColorEditFlags_NoAlpha)) {
            OpenDTheme::SetCustomAccentColor(GHVec4(colorArray[0], colorArray[1], colorArray[2], 1.0f));
            InsertConfig(("theme_custom_color_r"), colorArray[0]);
            InsertConfig(("theme_custom_color_g"), colorArray[1]);
            InsertConfig(("theme_custom_color_b"), colorArray[2]);
            
            // テーマ変更を即座に適用
            opend->getOpenDStyleColors().ApplyTheme();
        }
    }
    
    // レインボー速度調整（レインボーが選択されている場合のみ表示）
    if (currentAccent == OpenDTheme::ACCENT_RAINBOW) {
        GHUI::Spacing();
        GHUI::Text("Rainbow Speed");
        
        float rainbowSpeed = OpenDTheme::GetRainbowSpeed();
        
        if (GHUI::SliderFloat("Rainbow Animation Speed", &rainbowSpeed, 0.1f, 3.0f, "%.1fx")) {
            OpenDTheme::SetRainbowSpeed(rainbowSpeed);
            InsertConfig(("theme_rainbow_speed"), rainbowSpeed);
            SaveConfig();
        }
        
        // 速度説明テキスト
        GHUI::TextDisabled("0.5x = Slow, 1.0x = Normal, 2.0x = Fast");
        
    }
    
    // プレビューセクション
    GHUI::Spacing();
    GHUI::SeparatorText(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_THEME_PREVIEW]);
    
    // 現在のテーマでプレビュー要素を表示
    if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_THEME_PREVIEW_BUTTON])) {
        // ボタンプレビュー - 表示のみ
    }
    
    GHUI::SameLine();
    
    static bool previewToggle = true;
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_THEME_PREVIEW_TOGGLE], 
                      &previewToggle);
    
    static float previewSlider = 0.5f;
    GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_THEME_PREVIEW_SLIDER], 
                     &previewSlider, 0.0f, 1.0f);
    
    // デフォルトリセットボタン
    GHUI::Spacing();
    if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_THEME_RESET_DEFAULT])) {
        StyleColors::SetBaseTheme(StyleColors::THEME_DARK);
        OpenDTheme::SetAccent(OpenDTheme::ACCENT_GRAY);
        InsertConfig(("theme_base_theme"), static_cast<int>(StyleColors::THEME_DARK));
        InsertConfig(("theme_accent_color"), static_cast<int>(OpenDTheme::ACCENT_GRAY));
        opend->getOpenDStyleColors().ApplyBaseTheme();
    }
}

void OpenDSettingsCategory::DrawMiscSettings()
{
#if OPEND_EDITION >= OPEND_EDITION_DEV
    DrawDeveloperSettings();
#endif
}

void OpenDSettingsCategory::DrawAboutSettings()
{
    GHUI::Text(("Contributors:"));
    GHUI::Indent();

    auto DrawContributor = [] (const char *name, const char *role) -> void {
        GHUI::BulletText("%s - %s", name, role);
    };

    DrawContributor(
        ("Katope"),
        ("Lead Developer / UI Designer"));

    DrawContributor(
        ("kaoru767"),
        ("Developer"));

    DrawContributor(
        ("BeeSoup / Zora"),
        ("Developer"));

    GHUI::Unindent();
}

#if OPEND_EDITION >= OPEND_EDITION_DEV
void OpenDSettingsCategory::DrawDeveloperSettings()
{
    GHUI::ToggleSwitch("Demo UI", &DemoUIEnable);
    GHUI::ToggleSwitch("DebugUtils", &OpenDDebugUtilsEnable);
}
#endif

void OpenDSettingsCategory::ChangeLanguage(const std::string& languageName)
{
    opend->getOpenDMsgTable().setLanguage(languageName);
    InsertConfig(("language"), languageName);
}
