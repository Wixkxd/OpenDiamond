#include "EOpenDColors.h"
#include "OpenDTheme.h"

void StyleColors::LightGray()
{
    colors[GHUICol_Text] = GHVec4(0.00f, 0.00f, 0.00f, 1.00f);
    colors[GHUICol_TextDisabled] = GHVec4(0.60f, 0.60f, 0.60f, 1.00f);
    colors[GHUICol_FormBg] = GHVec4(0.94f, 0.94f, 0.94f, 1.00f);
    colors[GHUICol_ChildBg] = GHVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[GHUICol_PopupBg] = GHVec4(1.00f, 1.00f, 1.00f, 0.98f);
    colors[GHUICol_Border] = GHVec4(0.00f, 0.00f, 0.00f, 0.30f);
    colors[GHUICol_BorderShadow] = GHVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[GHUICol_FrameBg] = GHVec4(0.907f, 0.21f, 0.62f, 0.514f);
    colors[GHUICol_FrameBgHovered] = GHVec4(0.62f, 0.62f, 0.62f, 0.4f);
    colors[GHUICol_FrameBgActive] = GHVec4(0.48f, 0.48f, 0.48f, 0.671f);
    colors[GHUICol_TitleBg] = GHVec4(1.00f, 1.00f, 1.00f, 1.00f);
    colors[GHUICol_TitleBgActive] = GHVec4(1.00f, 0.40f, 0.80f, 1.00f);
    colors[GHUICol_TitleBgCollapsed] = GHVec4(1.00f, 1.00f, 1.00f, 0.51f);
    colors[GHUICol_MenuBarBg] = GHVec4(0.86f, 0.86f, 0.86f, 1.00f);
    colors[GHUICol_ScrollbarBg] = GHVec4(0.98f, 0.98f, 0.98f, 0.53f);
    colors[GHUICol_ScrollbarGrab] = GHVec4(0.69f, 0.69f, 0.69f, 0.80f);
    colors[GHUICol_ScrollbarGrabHovered] = GHVec4(0.49f, 0.49f, 0.49f, 0.80f);
    colors[GHUICol_ScrollbarGrabActive] = GHVec4(0.49f, 0.49f, 0.49f, 1.00f);
    
    // テーマベースのカラー（ApplyThemeによって上書きされる）
    GHVec4 primary = OpenDTheme::GetAccentPrimary();
    GHVec4 secondary = OpenDTheme::GetAccentSecondary();
    GHVec4 tertiary = OpenDTheme::GetAccentTertiary();
    
    colors[GHUICol_CheckMark] = primary;
    colors[GHUICol_SliderGrab] = secondary;
    colors[GHUICol_SliderGrabActive] = primary;
    colors[GHUICol_Button] = GHVec4(primary.x, primary.y, primary.z, 0.40f);
    colors[GHUICol_ButtonHovered] = primary;
    colors[GHUICol_ButtonActive] = GHVec4(primary.x * 0.8f, primary.y * 0.8f, primary.z * 0.8f, 1.00f);
    colors[GHUICol_Header] = GHVec4(primary.x, primary.y, primary.z, 0.31f);
    colors[GHUICol_HeaderHovered] = GHVec4(primary.x, primary.y, primary.z, 0.80f);
    colors[GHUICol_HeaderActive] = primary;
    colors[GHUICol_Separator] = colors[GHUICol_Border];
    colors[GHUICol_SeparatorHovered] = GHVec4(tertiary.x, tertiary.y, tertiary.z, 0.78f);
    colors[GHUICol_SeparatorActive] = tertiary;
    colors[GHUICol_ResizeGrip] = GHVec4(primary.x, primary.y, primary.z, 0.20f);
    colors[GHUICol_ResizeGripHovered] = GHVec4(primary.x, primary.y, primary.z, 0.67f);
    colors[GHUICol_ResizeGripActive] = GHVec4(primary.x, primary.y, primary.z, 0.95f);
    colors[GHUICol_Tab] = lerp(colors[GHUICol_Header], colors[GHUICol_TitleBgActive], 0.80f);
    colors[GHUICol_TabHovered] = colors[GHUICol_HeaderHovered];
    colors[GHUICol_TabActive] = lerp(colors[GHUICol_HeaderActive], colors[GHUICol_TitleBgActive], 0.60f);
    colors[GHUICol_TabUnfocused] = lerp(colors[GHUICol_Tab], colors[GHUICol_TitleBg], 0.80f);
    colors[GHUICol_TabUnfocusedActive] = lerp(colors[GHUICol_TabActive], colors[GHUICol_TitleBg], 0.40f);
    colors[GHUICol_PlotLines] = GHVec4(0.39f, 0.39f, 0.39f, 1.00f);
    colors[GHUICol_PlotLinesHovered] = GHVec4(1.00f, 0.43f, 0.35f, 1.00f);
    colors[GHUICol_PlotHistogram] = GHVec4(0.90f, 0.70f, 0.00f, 1.00f);
    colors[GHUICol_PlotHistogramHovered] = GHVec4(1.00f, 0.45f, 0.00f, 1.00f);
    colors[GHUICol_TableHeaderBg] = GHVec4(0.90f, 0.90f, 0.90f, 1.00f);
    colors[GHUICol_TableBorderStrong] = GHVec4(0.57f, 0.57f, 0.64f, 1.00f);
    colors[GHUICol_TableBorderLight] = GHVec4(0.68f, 0.68f, 0.74f, 1.00f);
    colors[GHUICol_TableRowBg] = GHVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[GHUICol_TableRowBgAlt] = GHVec4(0.30f, 0.30f, 0.30f, 0.09f);
    colors[GHUICol_TextSelectedBg] = GHVec4(0.261f, 0.769f, 0.98f, 0.349f);
    colors[GHUICol_DragDropTarget] = GHVec4(0.26f, 0.59f, 0.98f, 0.95f);
    colors[GHUICol_NavHighlight] = GHVec4(0.261f, 0.769f, 0.98f, 1.00f);
    colors[GHUICol_NavFormingHighlight] = GHVec4(0.70f, 0.70f, 0.70f, 0.70f);
    colors[GHUICol_NavFormingDimBg] = GHVec4(0.20f, 0.20f, 0.20f, 0.20f);
    colors[GHUICol_ModalFormDimBg] = GHVec4(0.20f, 0.20f, 0.20f, 0.35f);

    colors[OPEN_D_COLORS_TASK_BAR_BACKGROUND] = GHVec4(1.00f, 1.00f, 1.00f, 0.60f);
}
