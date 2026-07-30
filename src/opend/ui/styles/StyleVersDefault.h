#include "../ghui/ghui.h"

void StyleVers::StyleVersDefault()
{
    GHUIStyle &style = GHUI::GetStyle();

    style.FormBorderSize = 0.0f;
    style.FormRounding = 10.0f;
    style.FormTitleAlign = {0.5f, 0.5f};
    style.ChildRounding = 10.0f;
    style.PopupRounding = 10.0f;
    style.FrameRounding = 10.0f;
    style.ScrollbarRounding = 20.0f;
    style.GrabRounding = 10.0f;
    style.ScrollbarSize = GHUI::GetFontSize() * 1.25f;
    style.TabRounding = 10.0f;
    style.OpenDModuleSize = {245.0f, 58.0f};
    style.OpenDTaskBarSize = {100.0f, 680.0f};
}