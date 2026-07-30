#include "OpenDDebugUtils.h"

#include <cstdio>

#include "../ghui/ghui.h"

void ShowOpenDDebugUtils()
{
    static bool isTouchPosDisplay{false};
    
    GHUI::Begin("ShowOpenDDebugUtils");

    GHUI::ToggleSwitch("TouchPosDisplay", &isTouchPosDisplay);
    if(isTouchPosDisplay)
    {
        auto drawList = GHUI::GetForegroundDrawList();

        drawList->AddLine({GHUI::GetMousePos().x, 0.0f}, {GHUI::GetMousePos().x, GHUI::GetIO().DisplaySize.y}, 0xFF0000FF);
        drawList->AddLine({0.0f, GHUI::GetMousePos().y}, {GHUI::GetIO().DisplaySize.x, GHUI::GetMousePos().y}, 0xFF00FF00);
        char positionText[64];
        std::snprintf(positionText, sizeof(positionText), "X: %d Y: %d",
                      int(GHUI::GetMousePos().x), int(GHUI::GetMousePos().y));
        drawList->AddText
        (
            GHUI::GetMousePos() + GHVec2(10.0f, 10.0f), 0xFFFFFFFF,
            positionText
        );
    }

    GHUI::End();
}
