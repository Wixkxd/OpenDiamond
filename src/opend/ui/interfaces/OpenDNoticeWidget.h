#pragma once

#include <cstdint>
#include <string>

#include "../ghui/ghui.h"
#include "../ghui/ghui_internal.h"

class OpenD;

class OpenDNoticeWidget
{
    OpenD *opend;

    std::string title;
    std::string text;
    float displayTime;

    GHVec2 pos;
    GHVec2 size;
    GHVec2 iconSize;
    GHVec2 displayPadding;
    float linePadding;

    bool m_isShow;
    GHVec2 displayPos;
    uint64_t beginDisplayTime = 0;

    int line = 0;
    float stackOffset = 0.0f;
    bool detailOpen = false;

    const GHVec2 &updateDisplayPos();
    GHVec2 calcSize();

public:
    OpenDNoticeWidget(OpenD *opend, std::string title, std::string text, float displayTime);
    OpenDNoticeWidget() = default;
    ~OpenDNoticeWidget();

    bool canDelete();
    void hidden();
    void show(float displayTime = 0.0f);
    bool isShow();
    void setLine(int line);
    void setStackOffset(float stackOffset);
    float getStackHeight() const;
    void update();
};
