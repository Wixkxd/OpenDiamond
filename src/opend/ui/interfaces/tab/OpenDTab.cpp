#include "OpenDTab.h"

#include <algorithm>
#include <string>

#include "../../OpenD.h"

OpenDTab::OpenDTab(OpenD *opend, EOpenDMessageTable tabMsgId, EOpenDTextureId tabIconTexId, std::vector<OpenDModule *> modules)
    : opend(opend), tabMsgId(tabMsgId), tabIconTexId(tabIconTexId), modules(modules)
{
}

OpenDTab::~OpenDTab()
{
}

void OpenDTab::TabBackground()
{
    // ModuleBackground実行はCategoryBackgroundで行うため、ここではMainのみ実行
    Main();
}

void OpenDTab::TabForeground()
{
    int moduleCount = modules.size() + (tabMsgId == OPEN_D_MESSAGE_NULL ? 0 : 1);
    GHVec2 tabSize = (GHUI::GetStyle().OpenDModuleSize * GHVec2{1.0f, float(moduleCount)} + GHVec2{20.0f, 9.0f} + GHVec2{0.0f, 9.0f} * float(moduleCount));
    GHDrawList *drawList = GHUI::GetFormDrawList();

    GHUI::PushClipRect(GHUI::GetCursorScreenPos(), GHUI::GetCursorScreenPos() + tabSize, false);

    GHUI::BeginGroup();

    drawList->AddRectFilled(GHUI::GetCursorScreenPos(), GHUI::GetCursorScreenPos() + tabSize, GHColor(opend->getOpenDStyleColors()[OPEN_D_COLORS_TAB_BACKGROUND]), 10.0f);

    GHUI::SetCursorPos(GHUI::GetCursorPos() + GHVec2{10.0f, 9.0f});

    GHUI::BeginGroup();

    if (tabMsgId != OPEN_D_MESSAGE_NULL)
    {
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[OPEN_D_COLORS_TAB_BACKGROUND]);
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_TAB_BACKGROUND]);
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_TAB_BACKGROUND]);
        GHUI::Button(opend->getOpenDMsgTable()[tabMsgId], GHUI::GetStyle().OpenDModuleSize);
        GHUI::PopStyleColor(3);
    }

    // このタブのモジュールのModuleForeground()を呼ぶ（表示順序は元のまま）
    for (auto &module : modules)
    {
        module->SafeModuleForeground();
    }

    GHUI::EndGroup();

    GHUI::EndGroup();

    GHUI::PopClipRect();
}

void OpenDTab::Main()
{
}
