#pragma once

#include "../ghui/ghui.h"
#include "EOpenDColors.h"

/**
 * @brief Open Diamond UI用のテーマシステム
 * 
 * このクラスは、ユーザーがOpen Diamondインターフェース全体の
 * アクセントカラーをカスタマイズできる統合テーマシステムを提供します。
 * システムの機能:
 * - 8つの定義済みアクセントカラースキーム (グレー、青、緑、紫、オレンジ、赤、黄、シアン)
 * - RGBピッカーによるカスタムアクセントカラー
 * - UI要素への自動アクセントカラー適用
 * - 設定の永続化
 * 
 * テーマシステムは、プライマリアクセントカラーから自動的に
 * セカンダリ・ターシャリカラーを生成し、インターフェース全体の
 * 視覚的一貫性を保証します。
 */
class OpenDTheme
{
public:
    enum AccentColor
    {
        ACCENT_GRAY = 0,    // グレー（OpenDiamondの既定色）
        ACCENT_BLUE,        // 青
        ACCENT_GREEN,       // 緑
        ACCENT_PURPLE,      // 紫
        ACCENT_ORANGE,      // オレンジ
        ACCENT_RED,         // 赤
        ACCENT_YELLOW,      // 黄
        ACCENT_CYAN,        // シアン
        ACCENT_RAINBOW,     // レインボー
        ACCENT_CUSTOM,      // カスタム
        ACCENT_COUNT
    };

    struct AccentColorData
    {
        GHVec4 primary;     ///< ボタンやハイライトなどに使用されるメインアクセントカラー
        GHVec4 secondary;   ///< ホバー状態用のやや暗めのバリエーション
        GHVec4 tertiary;    ///< アクティブ状態用の最も暗いバリエーション
        const char* name;   ///< カラースキームの表示名
    };

private:
    static AccentColor currentAccent;
    static GHVec4 customAccentColor;
    static AccentColorData accentColors[ACCENT_COUNT];
    static float rainbowSpeed;  ///< レインボーアニメーション速度（1.0=標準、2.0=2倍速、0.5=半分の速度）
    
public:
    /**
     * @brief デフォルト設定でテーマシステムを初期化
     */
    static void Initialize();
    
    /**
     * @brief 現在アクティブなアクセントカラースキームを取得
     */
    static AccentColor GetCurrentAccent() { return currentAccent; }
    
    /**
     * @brief アクティブなアクセントカラースキームを設定
     * @param accent アクティブにするアクセントカラースキーム
     */
    static void SetAccent(AccentColor accent);
    
    /**
     * @brief カスタムアクセントカラーを取得（ACCENT_CUSTOM選択時に使用）
     */
    static GHVec4 GetCustomAccentColor() { return customAccentColor; }
    
    /**
     * @brief カスタムアクセントカラーを設定
     * @param color カスタムアクセントとして使用するRGBカラー
     */
    static void SetCustomAccentColor(const GHVec4& color) { customAccentColor = color; }
    
    /**
     * @brief レインボーアニメーション速度を取得
     */
    static float GetRainbowSpeed() { return rainbowSpeed; }
    
    /**
     * @brief レインボーアニメーション速度を設定
     * @param speed アニメーション速度（1.0=標準、2.0=2倍速、0.5=半分の速度）
     */
    static void SetRainbowSpeed(float speed) { rainbowSpeed = speed; }
    
    /**
     * @brief 現在のアクセントスキームのプライマリカラーを取得
     */
    static GHVec4 GetAccentPrimary();
    
    /**
     * @brief 現在のアクセントスキームのセカンダリカラーを取得
     */
    static GHVec4 GetAccentSecondary(); 
    
    /**
     * @brief 現在のアクセントスキームのターシャリカラーを取得
     */
    static GHVec4 GetAccentTertiary();
    
private:
    /**
     * @brief レインボーカラーを時間ベースで生成
     * @param brightness 明度（0.0-1.0）
     */
    static GHVec4 GetRainbowColor(float brightness = 1.0f);
    
public:
    /**
     * @brief アクセントカラースキームの表示名を取得
     */
    static const char* GetAccentName(AccentColor accent);
    
    /**
     * @brief アクセントスキームの完全なカラーデータを取得
     */
    static const AccentColorData& GetAccentData(AccentColor accent);
    
    /**
     * @brief 特定のUI要素のテーマカラーを取得
     * @param colorType 取得するUI要素カラーのタイプ
     */
    static GHVec4 GetThemedColor(EOpenDColors colorType);
    
    /**
     * @brief 現在のアクセントカラーをStyleColorsインスタンスに適用
     * 
     * このメソッドは、提供されたStyleColors内のすべてのアクセントベースカラーを
     * 現在のテーマ設定に合わせて更新します。
     * 
     * @param styleColors 更新するStyleColorsインスタンス
     */
    static void ApplyAccentToStyleColors(class StyleColors& styleColors);
};
