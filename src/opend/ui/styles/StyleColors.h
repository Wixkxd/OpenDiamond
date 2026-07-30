#pragma once

#include "../ghui/ghui.h"

#include "EOpenDColors.h"

class StyleColors
{
public:
    enum BaseTheme
    {
        THEME_DARK = 0,
        THEME_WHITE,
        THEME_COUNT
    };

private:
    GHVec4 colors[OPEN_D_COLORS_COUNT];
    GHVec4 colorsTmp[OPEN_D_COLORS_COUNT];
    static BaseTheme currentBaseTheme;
    static StyleColors* instance; // グローバルインスタンス参照

public:
    GHVec4 lerp(const GHVec4 &a, const GHVec4 &b, float t);
    template<typename T>
    static inline T lerp(T a, T b, float t)
    {
        return (T)(a + (b - a) * t);
    }
    void apply();
    void update();
    GHVec4 &operator[](int eColor);
    void SetTargetColor(int eColor, const GHVec4& color); // 目標色を設定

    void DarkGray();
    void LightGray();
    void White();
    void ApplyTheme(); // 現在のテーマアクセントカラーを適用
    
    // ベーステーマ管理
    static BaseTheme GetCurrentBaseTheme() { return currentBaseTheme; }
    static void SetBaseTheme(BaseTheme theme);
    static const char* GetBaseThemeName(BaseTheme theme);
    void ApplyBaseTheme(); // 現在のベーステーマを適用
    
    // 静的アクセス用メソッド
    static void SetInstance(StyleColors* inst) { instance = inst; }
    static void ApplyThemeStatic() { if (instance) instance->ApplyTheme(); }
    static void ApplyBaseThemeStatic() { if (instance) instance->ApplyBaseTheme(); }
};