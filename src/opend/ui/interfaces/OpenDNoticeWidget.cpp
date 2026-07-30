#include "OpenDNoticeWidget.h"

#include <algorithm>
#include <vector>

#include <utils/DeltaTime.h>
#include <utils/strUtils.h>

#include "../OpenD.h"

OpenDNoticeWidget::OpenDNoticeWidget(OpenD *opend, std::string title, std::string text, float displayTime)
    : opend(opend), title(title), text(text), displayTime(displayTime), size(420.0f, 64.0f), iconSize(24.0f), displayPadding(20.0f), linePadding(10.0f), m_isShow(true)
{
    detailOpen = !text.empty() && text.size() <= 64 && text.find('\n') == std::string::npos;
    size = calcSize();
    pos = GHVec2(displayPadding.x, GHUI::GetIO().DisplaySize.y - displayPadding.y - size.y);
    displayPos = GHVec2(-size.x - displayPadding.x, pos.y);
    if (isShow())
        show();
}

OpenDNoticeWidget::~OpenDNoticeWidget()
{
}

const GHVec2 &OpenDNoticeWidget::updateDisplayPos()
{
    return displayPos += ((pos - displayPos) / GHVec2(10.0f)) * GHVec2(1_DeltaTime);
}

static std::vector<std::string> SplitNoticeLines(const std::string &text)
{
    std::vector<std::string> lines;
    std::string line;
    for (char c : text)
    {
        if (c == '\n')
        {
            lines.emplace_back(line);
            line.clear();
        }
        else
            line.push_back(c);
    }
    lines.emplace_back(line);
    return lines;
}

static std::string WrapNoticeText(const std::string &text, float maxLineWidth)
{
    std::u32string source = UTF8ToUTF32(text);
    std::u32string wrapped;
    std::u32string line;

    for (char32_t c : source)
    {
        if (c == U'\n')
        {
            wrapped += line;
            wrapped += U'\n';
            line.clear();
            continue;
        }

        std::u32string nextLine = line + c;
        if (!line.empty() && GHUI::CalcTextSize(UTF32ToUTF8(nextLine).c_str()).x > maxLineWidth)
        {
            wrapped += line;
            wrapped += U'\n';
            line.clear();
        }
        line += c;
    }
    wrapped += line;
    return UTF32ToUTF8(wrapped);
}

GHVec2 OpenDNoticeWidget::calcSize()
{
    const GHVec2 padding = GHUI::GetStyle().FormPadding;
    const float minWidth = 420.0f;
    const float maxWidth = std::max(320.0f, GHUI::GetIO().DisplaySize.x * 0.55f);
    const float headerHeight = 58.0f;
    const float detailFontScale = 0.8f;
    float width = std::max(minWidth, GHUI::CalcTextSize(title.c_str()).x + iconSize.x + padding.x * 3.0f + GHUI::GetStyle().ItemInnerSpacing.x);
    float height = headerHeight;

    if (detailOpen && !text.empty())
    {
        float originSize = GHUI::GetCurrentContext()->FontSize;
        GHUI::GetCurrentContext()->FontSize = originSize * detailFontScale;
        const float maxDetailWidth = maxWidth - padding.x * 2.0f;
        std::string displayText = WrapNoticeText(text, maxDetailWidth);
        float detailWidth = 0.0f;
        int lineCount = 0;
        for (const auto &line : SplitNoticeLines(displayText))
        {
            detailWidth = std::max(detailWidth, GHUI::CalcTextSize(line.c_str()).x);
            lineCount++;
        }
        GHUI::GetCurrentContext()->FontSize = originSize;

        width = std::max(width, detailWidth + padding.x * 2.0f);
        height += padding.y + (originSize * detailFontScale + GHUI::GetStyle().ItemSpacing.y) * std::max(1, lineCount);
    }

    width = std::min(width, maxWidth);
    return GHVec2(width, height);
}

bool OpenDNoticeWidget::canDelete()
{
    return !isShow() && displayPos.x <= -size.x - displayPadding.x + 1.0f;
}

void OpenDNoticeWidget::hidden()
{
    m_isShow = false;
}

void OpenDNoticeWidget::show(float displayTime)
{
    if (displayTime)
        this->displayTime = displayTime;
    beginDisplayTime = OSTicksToMilliseconds(OSGetSystemTime());
    m_isShow = true;
}

bool OpenDNoticeWidget::isShow()
{
    return m_isShow;
}

void OpenDNoticeWidget::setLine(int line)
{
    this->line = line;
}

void OpenDNoticeWidget::setStackOffset(float stackOffset)
{
    this->stackOffset = stackOffset;
}

float OpenDNoticeWidget::getStackHeight() const
{
    return size.y + linePadding;
}

void OpenDNoticeWidget::update()
{
    size = calcSize();
    if (isShow())
        pos.x = displayPadding.x;
    else
        pos.x = -size.x - displayPadding.x;
    pos.y = GHUI::GetIO().DisplaySize.y - displayPadding.y - size.y - stackOffset;

    GHDrawList *drawList = GHUI::GetForegroundDrawList();
    float timeStep = float(OSTicksToMilliseconds(OSGetSystemTime()) - beginDisplayTime) / (this->displayTime * 1000.0f);

    if (timeStep >= 1.0f)
    {
        hidden();
        timeStep = 1.0f;
    }

    GHVec2 p = updateDisplayPos();
    if (GHUI::IsMouseHoveringRect(p, p + size, false) && GHUI::IsMouseClicked(GHUIMouseButton_Left))
    {
        detailOpen = !detailOpen;
        size = calcSize();
        beginDisplayTime = OSTicksToMilliseconds(OSGetSystemTime());
    }

    drawList->AddRectFilled(p, p + size, GHColor(opend->getOpenDStyleColors()[GHUICol_FormBg]), 10.0f);
    GHVec4 progressBarColor = opend->getOpenDStyleColors()[GHUICol_ButtonHovered];
    progressBarColor.w = 0.2f; // 半透明にする
    drawList->AddRectFilled(p, p + GHVec2(size.x * timeStep, size.y), GHColor(progressBarColor), 10.0f);
    drawList->AddImage(opend->getTextureList()[OPEN_D_TEXTURE_NOTICE], p + GHUI::GetStyle().FormPadding, p + GHUI::GetStyle().FormPadding + iconSize, GHVec2(0, 0), GHVec2(1, 1), GHColor(opend->getOpenDStyleColors()[GHUICol_Text]));

    float originSize = drawList->_Data->FontSize;

    GHVec2 titlePos = p + GHUI::GetStyle().FormPadding + GHVec2(iconSize.x + GHUI::GetStyle().ItemInnerSpacing.x, (iconSize.y - originSize) * 0.5f);
    drawList->AddText(titlePos, GHColor(opend->getOpenDStyleColors()[GHUICol_Text]), title.c_str());
    if (detailOpen && !text.empty())
    {
        drawList->_Data->FontSize *= 0.8f;
        GHUI::GetCurrentContext()->FontSize = drawList->_Data->FontSize;
        std::string displayText = WrapNoticeText(text, size.x - GHUI::GetStyle().FormPadding.x * 2.0f);
        GHUI::GetCurrentContext()->FontSize = originSize;
        drawList->AddText(p + GHUI::GetStyle().FormPadding + GHVec2(0.0f, iconSize.y + GHUI::GetStyle().ItemSpacing.y), GHColor(opend->getOpenDStyleColors()[GHUICol_Text]), displayText.c_str());
    }
    drawList->_Data->FontSize = originSize;
}
