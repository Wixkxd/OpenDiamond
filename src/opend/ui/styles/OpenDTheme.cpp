#include "OpenDTheme.h"
#include "StyleColors.h"

#include <utils/DeltaTime.h>

#if OPEND_EDITION == OPEND_EDITION_FREE
#include "../../../OpenDiamondConfig.h"
#include <functional>
#include <coreinit/debug.h>  // OSReport用
#endif

// 静的メンバーの初期化
OpenDTheme::AccentColor OpenDTheme::currentAccent = ACCENT_GRAY;
GHVec4 OpenDTheme::customAccentColor = GHVec4(0.62f, 0.62f, 0.62f, 1.00f);
float OpenDTheme::rainbowSpeed = 1.0f;

OpenDTheme::AccentColorData OpenDTheme::accentColors[ACCENT_COUNT] = {
    // ACCENT_GRAY
    {
        GHVec4(0.62f, 0.62f, 0.62f, 1.00f), // primary
        GHVec4(0.48f, 0.48f, 0.48f, 1.00f), // secondary
        GHVec4(0.34f, 0.34f, 0.34f, 1.00f), // tertiary
        "Gray"
    },
    // ACCENT_BLUE
    {
        GHVec4(0.261f, 0.684f, 0.98f, 1.00f),  // primary (明るい青)
        GHVec4(0.241f, 0.616f, 0.878f, 1.00f), // secondary (暗めの青)
        GHVec4(0.10f, 0.482f, 0.749f, 1.00f),  // tertiary (最も暗い青)
        "Blue"
    },
    // ACCENT_GREEN
    {
        GHVec4(0.261f, 0.98f, 0.684f, 1.00f),  // primary (明るい緑)
        GHVec4(0.241f, 0.878f, 0.616f, 1.00f), // secondary (暗めの緑)
        GHVec4(0.10f, 0.749f, 0.482f, 1.00f),  // tertiary (最も暗い緑)
        "Green"
    },
    // ACCENT_PURPLE
    {
        GHVec4(0.684f, 0.261f, 0.98f, 1.00f),  // primary (明るい紫)
        GHVec4(0.616f, 0.241f, 0.878f, 1.00f), // secondary (暗めの紫)
        GHVec4(0.482f, 0.10f, 0.749f, 1.00f),  // tertiary (最も暗い紫)
        "Purple"
    },
    // ACCENT_ORANGE
    {
        GHVec4(0.98f, 0.684f, 0.261f, 1.00f),  // primary (明るいオレンジ)
        GHVec4(0.878f, 0.616f, 0.241f, 1.00f), // secondary (暗めのオレンジ)
        GHVec4(0.749f, 0.482f, 0.10f, 1.00f),  // tertiary (最も暗いオレンジ)
        "Orange"
    },
    // ACCENT_RED
    {
        GHVec4(0.98f, 0.261f, 0.261f, 1.00f),  // primary (明るい赤)
        GHVec4(0.878f, 0.241f, 0.241f, 1.00f), // secondary (暗めの赤)
        GHVec4(0.749f, 0.10f, 0.10f, 1.00f),   // tertiary (最も暗い赤)
        "Red"
    },
    // ACCENT_YELLOW
    {
        GHVec4(0.98f, 0.98f, 0.261f, 1.00f),   // primary (明るい黄)
        GHVec4(0.878f, 0.878f, 0.241f, 1.00f), // secondary (暗めの黄)
        GHVec4(0.749f, 0.749f, 0.10f, 1.00f),  // tertiary (最も暗い黄)
        "Yellow"
    },
    // ACCENT_CYAN
    {
        GHVec4(0.261f, 0.98f, 0.98f, 1.00f),   // primary (明るいシアン)
        GHVec4(0.241f, 0.878f, 0.878f, 1.00f), // secondary (暗めのシアン)
        GHVec4(0.10f, 0.749f, 0.749f, 1.00f),  // tertiary (最も暗いシアン)
        "Cyan"
    },
    // ACCENT_RAINBOW
    {
        GHVec4(0.98f, 0.261f, 0.684f, 1.00f),  // primary (動的に更新されるレインボー)
        GHVec4(0.878f, 0.241f, 0.616f, 1.00f), // secondary (動的に更新されるレインボー)
        GHVec4(0.749f, 0.10f, 0.482f, 1.00f),  // tertiary (動的に更新されるレインボー)
        "Rainbow"
    },
    // ACCENT_CUSTOM
    {
        GHVec4(0.62f, 0.62f, 0.62f, 1.00f), // customAccentColorによって上書きされる
        GHVec4(0.48f, 0.48f, 0.48f, 1.00f), // customAccentColorから計算される
        GHVec4(0.34f, 0.34f, 0.34f, 1.00f), // customAccentColorから計算される
        "Custom"
    }
};

void OpenDTheme::Initialize()
{
    // テーマシステムをOpenDiamondの既定グレーテーマで初期化
    currentAccent = ACCENT_GRAY;
}

void OpenDTheme::SetAccent(AccentColor accent)
{
    currentAccent = accent;
}

GHVec4 OpenDTheme::GetAccentPrimary()
{
    if (currentAccent == ACCENT_CUSTOM)
    {
        return customAccentColor;
    }
    if (currentAccent == ACCENT_RAINBOW)
    {
        return GetRainbowColor(1.0f);
    }
    return accentColors[currentAccent].primary;
}

GHVec4 OpenDTheme::GetAccentSecondary()
{
    if (currentAccent == ACCENT_CUSTOM)
    {
        // カスタムカラーからセカンダリカラーを生成（少し暗め）
        GHVec4 secondary = customAccentColor;
        secondary.x *= 0.9f;
        secondary.y *= 0.9f;
        secondary.z *= 0.9f;
        return secondary;
    }
    if (currentAccent == ACCENT_RAINBOW)
    {
        return GetRainbowColor(0.9f);
    }
    return accentColors[currentAccent].secondary;
}

GHVec4 OpenDTheme::GetAccentTertiary()
{
    if (currentAccent == ACCENT_CUSTOM)
    {
        // カスタムカラーからターシャリカラーを生成（かなり暗め）
        GHVec4 tertiary = customAccentColor;
        tertiary.x *= 0.7f;
        tertiary.y *= 0.7f;
        tertiary.z *= 0.7f;
        return tertiary;
    }
    if (currentAccent == ACCENT_RAINBOW)
    {
        return GetRainbowColor(0.7f);
    }
    return accentColors[currentAccent].tertiary;
}

GHVec4 OpenDTheme::GetRainbowColor(float brightness)
{
    // 時間ベースのレインボーカラー生成
    // OsFunctions::getSystemTime() が使えない場合はstatic変数でフレーム数をカウント
    static int frameCounter = 0;
    frameCounter++;
    
    // 速度調整可能なレインボーサイクル（基本300フレーム = 5秒）
    int cycleFrames = (int)(300.0f / rainbowSpeed);
    if (cycleFrames <= 0) cycleFrames = 1; // 0除算防止
    
    float hue = (frameCounter % cycleFrames) / (float)cycleFrames * 360.0f;
    
    // HSVからRGBに変換
    float h = hue / 60.0f;
    float s = 1.0f; // 彩度100%
    float v = brightness; // 明度は引数で調整
    
    int i = (int)h;
    float f = h - i;
    float p = v * (1.0f - s);
    float q = v * (1.0f - s * f);
    float t = v * (1.0f - s * (1.0f - f));
    
    GHVec4 color;
    
    switch(i % 6) {
        case 0: color = GHVec4(v, t, p, 1.0f); break; // 赤→黄
        case 1: color = GHVec4(q, v, p, 1.0f); break; // 黄→緑
        case 2: color = GHVec4(p, v, t, 1.0f); break; // 緑→シアン
        case 3: color = GHVec4(p, q, v, 1.0f); break; // シアン→青
        case 4: color = GHVec4(t, p, v, 1.0f); break; // 青→紫
        case 5: color = GHVec4(v, p, q, 1.0f); break; // 紫→赤
        default: color = GHVec4(v, p, p, 1.0f); break;
    }
    
    return color;
}

const char* OpenDTheme::GetAccentName(AccentColor accent)
{
    if (accent >= 0 && accent < ACCENT_COUNT)
    {
        return accentColors[accent].name;
    }
    return "Unknown";
}

const OpenDTheme::AccentColorData& OpenDTheme::GetAccentData(AccentColor accent)
{
    if (accent >= 0 && accent < ACCENT_COUNT)
    {
        return accentColors[accent];
    }
    return accentColors[ACCENT_GRAY];
}

GHVec4 OpenDTheme::GetThemedColor(EOpenDColors colorType)
{
    switch (colorType)
    {
        case OPEN_D_COLORS_ENABLE_MODULE_BACKGROUND:
        case OPEN_D_COLORS_ENABLE_MODULE_ACTIVE_BACKGROUND:
        case OPEN_D_COLORS_ENABLE_MODULE_HOVER_BACKGROUND:
            return GetAccentPrimary();
        
        default:
            // テーマを適用しないカラーの場合、デフォルトカラーを返す
            return GHVec4(0.0f, 0.0f, 0.0f, 0.0f);
    }
}

void OpenDTheme::ApplyAccentToStyleColors(StyleColors& styleColors)
{
    GHVec4 primary = GetAccentPrimary();
    GHVec4 secondary = GetAccentSecondary();
    GHVec4 tertiary = GetAccentTertiary();
    
    // フレーム背景色（スライダー背景など）をベーステーマに応じて設定
    if(StyleColors::GetCurrentBaseTheme() == StyleColors::BaseTheme::THEME_WHITE) {
        // ホワイトテーマでは明るいホバー色を使用
        styleColors.SetTargetColor(GHUICol_FrameBgHovered, GHVec4(primary.x, primary.y, primary.z, 0.15f));
        styleColors.SetTargetColor(GHUICol_FrameBgActive, GHVec4(primary.x, primary.y, primary.z, 0.25f));
    } else {
        // ダークテーマでは暗いホバー色を使用
        styleColors.SetTargetColor(GHUICol_FrameBgHovered, GHVec4(primary.x * 0.15f, primary.y * 0.15f, primary.z * 0.15f, 0.75f));
        styleColors.SetTargetColor(GHUICol_FrameBgActive, GHVec4(primary.x * 0.20f, primary.y * 0.20f, primary.z * 0.20f, 0.85f));
    }
    
    // スタイル内のすべてのアクセントベースカラーを更新
    styleColors.SetTargetColor(GHUICol_CheckMark, primary);
    styleColors.SetTargetColor(GHUICol_SliderGrab, secondary);
    styleColors.SetTargetColor(GHUICol_SliderGrabActive, primary);
    styleColors.SetTargetColor(GHUICol_Button, GHVec4(primary.x, primary.y, primary.z, 0.40f));
    styleColors.SetTargetColor(GHUICol_ButtonHovered, primary);
    styleColors.SetTargetColor(GHUICol_ButtonActive, GHVec4(primary.x * 0.8f, primary.y * 0.8f, primary.z * 0.8f, 1.00f));
    styleColors.SetTargetColor(GHUICol_Header, GHVec4(primary.x, primary.y, primary.z, 0.31f));
    styleColors.SetTargetColor(GHUICol_HeaderHovered, GHVec4(primary.x, primary.y, primary.z, 0.80f));
    styleColors.SetTargetColor(GHUICol_HeaderActive, primary);
    styleColors.SetTargetColor(GHUICol_SeparatorHovered, GHVec4(tertiary.x, tertiary.y, tertiary.z, 0.78f));
    styleColors.SetTargetColor(GHUICol_SeparatorActive, tertiary);
    styleColors.SetTargetColor(GHUICol_ResizeGrip, GHVec4(primary.x, primary.y, primary.z, 0.20f));
    styleColors.SetTargetColor(GHUICol_ResizeGripHovered, GHVec4(primary.x, primary.y, primary.z, 0.67f));
    styleColors.SetTargetColor(GHUICol_ResizeGripActive, GHVec4(primary.x, primary.y, primary.z, 0.95f));
    
    // Open Diamond固有のカラーを更新 - ベーステーマに応じたアルファ値を使用
    float enabledBgAlpha, enabledActiveAlpha, enabledHoverAlpha;
    GHVec4 moduleBg, moduleActive, moduleHover;
    
    switch(StyleColors::GetCurrentBaseTheme()) {
        case StyleColors::BaseTheme::THEME_WHITE:
            enabledBgAlpha = 0.25f;
            enabledActiveAlpha = 0.35f;
            enabledHoverAlpha = 0.45f;
            // ホワイトテーマ用の通常モジュール色
            moduleBg = GHVec4(0.95f, 0.95f, 0.95f, 0.70f);
            moduleActive = GHVec4(0.92f, 0.92f, 0.92f, 0.80f);
            moduleHover = GHVec4(0.90f, 0.90f, 0.90f, 0.80f);
            break;
        default: // THEME_DARK
            enabledBgAlpha = 0.7f;
            enabledActiveAlpha = 0.8f;
            enabledHoverAlpha = 0.9f;
            // ダークテーマ用の通常モジュール色
            moduleBg = GHVec4(0.0f, 0.0f, 0.0f, 0.3f);
            moduleActive = GHVec4(0.0f, 0.0f, 0.0f, 0.4f);
            moduleHover = GHVec4(0.0f, 0.0f, 0.0f, 0.4f);
            break;
    }
    
    // 通常のモジュール色を設定
    styleColors.SetTargetColor(OPEN_D_COLORS_MODULE_BACKGROUND, moduleBg);
    styleColors.SetTargetColor(OPEN_D_COLORS_MODULE_ACTIVE_BACKGROUND, moduleActive);
    styleColors.SetTargetColor(OPEN_D_COLORS_MODULE_HOVER_BACKGROUND, moduleHover);
    
    // 有効なモジュール色を設定
    styleColors.SetTargetColor(OPEN_D_COLORS_ENABLE_MODULE_BACKGROUND, GHVec4(primary.x, primary.y, primary.z, enabledBgAlpha));
    styleColors.SetTargetColor(OPEN_D_COLORS_ENABLE_MODULE_ACTIVE_BACKGROUND, GHVec4(primary.x, primary.y, primary.z, enabledActiveAlpha));
    styleColors.SetTargetColor(OPEN_D_COLORS_ENABLE_MODULE_HOVER_BACKGROUND, GHVec4(primary.x, primary.y, primary.z, enabledHoverAlpha));
}
