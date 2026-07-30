#include "StyleColors.h"

#include <utils/DeltaTime.h>

#include "StyleColorsDarkGray.h"
#include "StyleColorsLightGray.h"
#include "StyleColorsWhite.h"
#include "OpenDTheme.h"

// ベーステーマのstatic変数
StyleColors::BaseTheme StyleColors::currentBaseTheme = StyleColors::THEME_DARK;
StyleColors* StyleColors::instance = nullptr;

GHVec4 StyleColors::lerp(const GHVec4 &a, const GHVec4 &b, float t)
{
    return GHVec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t);
}

void StyleColors::apply()
{
    GHUIStyle *style = &GHUI::GetStyle();
    GHVec4 *colors = style->Colors;

    // colorsをcolorsTmpにもコピーして初期化
    for (int i = 0; i < OPEN_D_COLORS_COUNT; i++)
    {
        colorsTmp[i] = this->colors[i];
    }

    for (int i = 0; i < GHUICol_COUNT; i++)
    {
        colors[i] = this->colorsTmp[i];
    }
}

void StyleColors::update()
{
    GHUIStyle *style = &GHUI::GetStyle();
    GHVec4 *colors = style->Colors;
    float speed = 0.1f * 1_DeltaTime;

    // レインボーテーマの場合、継続的にテーマを更新
    if (OpenDTheme::GetCurrentAccent() == OpenDTheme::ACCENT_RAINBOW) {
        ApplyTheme();
    }

    // アニメーション更新のみ実行（ApplyBaseThemeは設定変更時のみ実行）
    for (int i = 0; i < OPEN_D_COLORS_COUNT; i++)
    {
        colorsTmp[i] = GHVec4(
                lerp(colorsTmp[i].x, this->colors[i].x, speed),
                lerp(colorsTmp[i].y, this->colors[i].y, speed),
                lerp(colorsTmp[i].z, this->colors[i].z, speed),
                lerp(colorsTmp[i].w, this->colors[i].w, speed));
    }

    for (int i = 0; i < GHUICol_COUNT; i++)
    {
        colors[i] = this->colorsTmp[i];
    }
}

GHVec4 &StyleColors::operator[](int eColor)
{
    return colorsTmp[eColor];
}

void StyleColors::SetTargetColor(int eColor, const GHVec4& color)
{
    colors[eColor] = color;
}

void StyleColors::ApplyTheme()
{
    OpenDTheme::ApplyAccentToStyleColors(*this);
}

void StyleColors::SetBaseTheme(BaseTheme theme)
{
    if (theme >= 0 && theme < THEME_COUNT) {
        currentBaseTheme = theme;
    }
}

const char* StyleColors::GetBaseThemeName(BaseTheme theme)
{
    switch (theme) {
        case THEME_DARK: return "Dark";
        case THEME_WHITE: return "White";
        default: return "Unknown";
    }
}

void StyleColors::ApplyBaseTheme()
{
    switch (currentBaseTheme) {
        case THEME_DARK:
            DarkGray();
            break;
        case THEME_WHITE:
            White();
            break;
        default:
            DarkGray();
            break;
    }
    // ベーステーマ適用後にアクセントカラーも適用
    ApplyTheme();
}
