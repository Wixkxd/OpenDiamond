#include "EOpenDColors.h"
#include "OpenDTheme.h"

void StyleColors::White()
{
    // ホワイトテーマ - 真っ白な背景とダークテキストの組み合わせ
    colors[GHUICol_Text] = GHVec4(0.15f, 0.15f, 0.15f, 1.00f);                    // ダークグレーテキスト
    colors[GHUICol_TextDisabled] = GHVec4(0.55f, 0.55f, 0.55f, 1.00f);            // グレーテキスト
    colors[GHUICol_FormBg] = GHVec4(1.00f, 1.00f, 1.00f, 1.00f);                  // 純白背景
    colors[GHUICol_ChildBg] = GHVec4(0.00f, 0.00f, 0.00f, 0.00f);                 // 透明
    colors[GHUICol_PopupBg] = GHVec4(1.00f, 1.00f, 1.00f, 0.98f);                 // 白いポップアップ
    colors[GHUICol_Border] = GHVec4(0.75f, 0.75f, 0.75f, 0.60f);                  // ライトグレーボーダー
    colors[GHUICol_BorderShadow] = GHVec4(0.00f, 0.00f, 0.00f, 0.00f);            // 影なし
    
    colors[GHUICol_FrameBg] = GHVec4(0.95f, 0.95f, 0.95f, 1.00f);                 // 非常に薄いグレー
    // FrameBgHovered/Activeはテーマカラーの非常に薄いバージョン（ApplyThemeで上書きされる）
    colors[GHUICol_FrameBgHovered] = GHVec4(0.62f * 0.05f, 0.62f * 0.05f, 0.62f * 0.05f, 0.3f);
    colors[GHUICol_FrameBgActive] = GHVec4(0.48f * 0.08f, 0.48f * 0.08f, 0.48f * 0.08f, 0.4f);
    colors[GHUICol_TitleBg] = GHVec4(1.00f, 1.00f, 1.00f, 1.00f);                 // 白いタイトルバー
    colors[GHUICol_TitleBgActive] = GHVec4(0.98f, 0.98f, 0.98f, 1.00f);           // 薄いグレー
    colors[GHUICol_TitleBgCollapsed] = GHVec4(0.97f, 0.97f, 0.97f, 1.00f);        // 薄いグレー
    colors[GHUICol_MenuBarBg] = GHVec4(0.96f, 0.96f, 0.96f, 1.00f);               // 薄いグレーメニュー
    colors[GHUICol_ScrollbarBg] = GHVec4(0.92f, 0.92f, 0.92f, 0.70f);             // スクロールバー背景
    colors[GHUICol_ScrollbarGrab] = GHVec4(0.78f, 0.78f, 0.78f, 0.80f);           // スクロールバーハンドル
    colors[GHUICol_ScrollbarGrabHovered] = GHVec4(0.68f, 0.68f, 0.68f, 0.80f);    // ホバー時
    colors[GHUICol_ScrollbarGrabActive] = GHVec4(0.58f, 0.58f, 0.58f, 1.00f);     // アクティブ時
    
    // テーマベースのカラー（ApplyThemeによって上書きされる）
    GHVec4 primary = OpenDTheme::GetAccentPrimary();
    GHVec4 secondary = OpenDTheme::GetAccentSecondary();
    GHVec4 tertiary = OpenDTheme::GetAccentTertiary();
    
    colors[GHUICol_CheckMark] = primary;
    colors[GHUICol_SliderGrab] = secondary;
    colors[GHUICol_SliderGrabActive] = primary;
    colors[GHUICol_Button] = GHVec4(primary.x, primary.y, primary.z, 0.15f);       // 非常に薄いアクセント
    colors[GHUICol_ButtonHovered] = GHVec4(primary.x, primary.y, primary.z, 0.25f);
    colors[GHUICol_ButtonActive] = GHVec4(primary.x, primary.y, primary.z, 0.35f);
    colors[GHUICol_Header] = GHVec4(primary.x, primary.y, primary.z, 0.12f);       // 非常に薄いヘッダー
    colors[GHUICol_HeaderHovered] = GHVec4(primary.x, primary.y, primary.z, 0.20f);
    colors[GHUICol_HeaderActive] = GHVec4(primary.x, primary.y, primary.z, 0.28f);
    colors[GHUICol_Separator] = colors[GHUICol_Border];
    colors[GHUICol_SeparatorHovered] = GHVec4(tertiary.x, tertiary.y, tertiary.z, 0.50f);
    colors[GHUICol_SeparatorActive] = GHVec4(tertiary.x, tertiary.y, tertiary.z, 0.70f);
    colors[GHUICol_ResizeGrip] = GHVec4(primary.x, primary.y, primary.z, 0.08f);
    colors[GHUICol_ResizeGripHovered] = GHVec4(primary.x, primary.y, primary.z, 0.15f);
    colors[GHUICol_ResizeGripActive] = GHVec4(primary.x, primary.y, primary.z, 0.25f);
    colors[GHUICol_Tab] = lerp(colors[GHUICol_Header], colors[GHUICol_TitleBgActive], 0.50f);
    colors[GHUICol_TabHovered] = colors[GHUICol_HeaderHovered];
    colors[GHUICol_TabActive] = lerp(colors[GHUICol_HeaderActive], colors[GHUICol_TitleBgActive], 0.40f);
    colors[GHUICol_TabUnfocused] = lerp(colors[GHUICol_Tab], colors[GHUICol_TitleBg], 0.90f);
    colors[GHUICol_TabUnfocusedActive] = lerp(colors[GHUICol_TabActive], colors[GHUICol_TitleBg], 0.70f);
    colors[GHUICol_PlotLines] = GHVec4(0.45f, 0.45f, 0.45f, 1.00f);
    colors[GHUICol_PlotLinesHovered] = GHVec4(1.00f, 0.43f, 0.35f, 1.00f);
    colors[GHUICol_PlotHistogram] = GHVec4(0.90f, 0.70f, 0.00f, 1.00f);
    colors[GHUICol_PlotHistogramHovered] = GHVec4(1.00f, 0.45f, 0.00f, 1.00f);
    colors[GHUICol_TableHeaderBg] = GHVec4(0.93f, 0.93f, 0.93f, 1.00f);           // 薄いグレーテーブルヘッダー
    colors[GHUICol_TableBorderStrong] = GHVec4(0.65f, 0.65f, 0.70f, 1.00f);       // テーブル境界線
    colors[GHUICol_TableBorderLight] = GHVec4(0.78f, 0.78f, 0.82f, 1.00f);        // 薄い境界線
    colors[GHUICol_TableRowBg] = GHVec4(0.00f, 0.00f, 0.00f, 0.00f);              // 透明
    colors[GHUICol_TableRowBgAlt] = GHVec4(0.05f, 0.05f, 0.05f, 0.05f);           // 非常に薄い縞模様
    colors[GHUICol_TextSelectedBg] = GHVec4(0.261f, 0.769f, 0.98f, 0.349f);       // 選択テキスト背景
    colors[GHUICol_DragDropTarget] = GHVec4(0.26f, 0.59f, 0.98f, 0.95f);          // ドラッグドロップ
    colors[GHUICol_NavHighlight] = GHVec4(0.261f, 0.769f, 0.98f, 1.00f);          // ナビゲーションハイライト
    colors[GHUICol_NavFormingHighlight] = GHVec4(0.30f, 0.30f, 0.30f, 0.70f);     // ナビ形成ハイライト
    colors[GHUICol_NavFormingDimBg] = GHVec4(0.60f, 0.60f, 0.60f, 0.20f);         // ナビ形成暗い背景
    colors[GHUICol_ModalFormDimBg] = GHVec4(0.30f, 0.30f, 0.30f, 0.35f);          // モーダル背景

    // OpenD専用カラー - ホワイトテーマ用
    colors[OPEN_D_COLORS_OPEN_D_LOGO_BACKGROUND] = GHVec4{0.97f, 0.97f, 0.97f, 0.8f};       // ロゴ背景
    colors[OPEN_D_COLORS_TASK_BAR_BACKGROUND] = GHVec4(0.98f, 0.98f, 0.98f, 0.85f);          // タスクバー背景
    colors[OPEN_D_COLORS_TAB_BACKGROUND] = GHVec4(0.96f, 0.96f, 0.96f, 0.60f);               // タブ背景
    colors[OPEN_D_COLORS_MODULE_BACKGROUND] = GHVec4(0.95f, 0.95f, 0.95f, 0.70f);            // モジュール背景
    colors[OPEN_D_COLORS_MODULE_ACTIVE_BACKGROUND] = GHVec4(0.92f, 0.92f, 0.92f, 0.80f);     // モジュールアクティブ
    colors[OPEN_D_COLORS_MODULE_HOVER_BACKGROUND] = GHVec4(0.90f, 0.90f, 0.90f, 0.80f);      // モジュールホバー
    colors[OPEN_D_COLORS_ENABLE_MODULE_BACKGROUND] = GHVec4(primary.x, primary.y, primary.z, 0.25f);         // 有効モジュール
    colors[OPEN_D_COLORS_ENABLE_MODULE_ACTIVE_BACKGROUND] = GHVec4(primary.x, primary.y, primary.z, 0.35f);  // アクティブ
    colors[OPEN_D_COLORS_ENABLE_MODULE_HOVER_BACKGROUND] = GHVec4(primary.x, primary.y, primary.z, 0.45f);   // ホバー

    // プレイヤーリスト用カラー - ホワイト背景に対して調整
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_WHITE] = lerp(colors[GHUICol_FormBg], GHVec4(0.8f, 0.8f, 0.8f, 1.0f), 0.15f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_GREEN] = lerp(colors[GHUICol_FormBg], GHVec4(0.2f, 0.8f, 0.2f, 1.0f), 0.15f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_RED] = lerp(colors[GHUICol_FormBg], GHVec4(0.9f, 0.2f, 0.2f, 1.0f), 0.15f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_BLUE] = lerp(colors[GHUICol_FormBg], GHVec4(0.2f, 0.4f, 0.9f, 1.0f), 0.15f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_PINK] = lerp(colors[GHUICol_FormBg], GHVec4(0.9f, 0.4f, 0.8f, 1.0f), 0.15f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_ORANGE] = lerp(colors[GHUICol_FormBg], GHVec4(0.95f, 0.6f, 0.2f, 1.0f), 0.15f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_YELLOW] = lerp(colors[GHUICol_FormBg], GHVec4(0.85f, 0.8f, 0.2f, 1.0f), 0.15f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_LIGHT_BLUE] = lerp(colors[GHUICol_FormBg], GHVec4(0.3f, 0.8f, 0.9f, 1.0f), 0.15f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_WHITE] = lerp(colors[GHUICol_FormBg], GHVec4(0.7f, 0.7f, 0.7f, 1.0f), 0.25f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_GREEN] = lerp(colors[GHUICol_FormBg], GHVec4(0.2f, 0.8f, 0.2f, 1.0f), 0.25f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_RED] = lerp(colors[GHUICol_FormBg], GHVec4(0.9f, 0.2f, 0.2f, 1.0f), 0.25f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_BLUE] = lerp(colors[GHUICol_FormBg], GHVec4(0.2f, 0.4f, 0.9f, 1.0f), 0.25f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_PINK] = lerp(colors[GHUICol_FormBg], GHVec4(0.9f, 0.4f, 0.8f, 1.0f), 0.25f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_ORANGE] = lerp(colors[GHUICol_FormBg], GHVec4(0.95f, 0.6f, 0.2f, 1.0f), 0.25f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_YELLOW] = lerp(colors[GHUICol_FormBg], GHVec4(0.85f, 0.8f, 0.2f, 1.0f), 0.25f);
    colors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_LIGHT_BLUE] = lerp(colors[GHUICol_FormBg], GHVec4(0.3f, 0.8f, 0.9f, 1.0f), 0.25f);
}
