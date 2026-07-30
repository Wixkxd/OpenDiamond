#include "OpenDTaskBarUI.h"

#include <opend/infrastructure/resource/TextureData.h>
#include <utils/DeltaTime.h>

#include "../OpenD.h"

OpenDTaskBarUI::OpenDTaskBarUI(OpenD *opend, std::vector<OpenDCategory *> *categories)
    : opend(opend), categories(categories), currentCategoryMsgId(OPEN_D_MESSAGE_SETTINGS), isLogoButtonActive(false)
{
}

OpenDTaskBarUI::~OpenDTaskBarUI()
{
}

void OpenDTaskBarUI::Update()
{
    GHVec2 taskBarPos = GHUI::GetIO().DisplaySize - GHUI::GetStyle().OpenDTaskBarSize - 20.0f;

    GHUI::SetCursorPos(taskBarPos + 10.0f);
    GHUI::BeginGroup();
    GHUI::PushStyleColor(GHUICol_FormBg, opend->getOpenDStyleColors()[OPEN_D_COLORS_TASK_BAR_BACKGROUND]);
    GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[GHUICol_Button]);
    GHVec4 accentColor = opend->getOpenDStyleColors()[GHUICol_ButtonHovered];
    accentColor.w = 0.3f; // アルファ値を低くしてテキストの可読性を向上
    GHUI::PushStyleColor(GHUICol_ButtonActive, accentColor);
    GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[GHUICol_ButtonHovered]);
    GHUI::PushStyleVar(GHUIStyleVar_FormPadding, {10.0f, 10.0f});
    GHUI::PushStyleVar(GHUIStyleVar_FramePadding, {3.0f, 3.0f});
    GHUI::PushStyleVar(GHUIStyleVar_FormRounding, 10.0f);
    GHUI::PushStyleVar(GHUIStyleVar_FrameRounding, 5.0f);
    GHUI::PushStyleVar(GHUIStyleVar_SelectableTextAlign, {0.5f, 1.0f});

    GHDrawList *drawList = GHUI::GetFormDrawList();

    drawList->AddRectFilled(taskBarPos, taskBarPos + GHUI::GetStyle().OpenDTaskBarSize, GHColor(opend->getOpenDStyleColors()[OPEN_D_COLORS_TASK_BAR_BACKGROUND]), 10.0f);

    isLogoButtonActive = false;
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_OPEN_D_LOGO], {74.0f, 74.0f}, {0, 0}, {1, 1}, -1, {0, 0, 0, 0}, {1, 1, 1, 1}))
    {
        isLogoButtonActive = true;
    }

    drawList->AddLine(GHUI::GetCursorPos(), GHUI::GetCursorPos() + GHVec2{80.0f, 0.0f}, GHColor(opend->getOpenDStyleColors()[GHUICol_Text]));
    GHUI::Dummy({0.0f, 5.0f});

    GHUI::SetFormFontScale(0.75f);

    const float categoryHeight = 70.0f;
    const float visibleCategoryCount = 8.0f;
    const float clipHeight = categoryHeight * visibleCategoryCount;

    GHVec2 scrollAreaSize = GHVec2{GHUI::GetStyle().OpenDTaskBarSize.x, clipHeight};

    // カテゴリの表示領域を計算
    GHVec2 scrollAreaStart = GHVec2{taskBarPos.x, GHUI::GetCursorPosY()};
    GHVec2 scrollAreaEnd = scrollAreaStart + scrollAreaSize;
    GHRect scrollAreaRect = {scrollAreaStart, scrollAreaEnd};

    GHUI::PushClipRect(scrollAreaStart, scrollAreaEnd, true);

    // スワイプ操作の検出とモメンタムスクロール
    static GHVec2 dragStartPos = {0.0f, 0.0f};
    static GHVec2 mouseDownPos = {0.0f, 0.0f};
    static bool isDragging = false;
    static float momentumVelocity = 0.0f;

    const float dragThreshold = 7.5f;
    const float friction = 0.93f;
    const float sensitivity = 1.0f;

    // マウスがカテゴリの表示領域内にあるかどうかを判定
    GHVec2 mousePos = GHUI::GetMousePos();
    bool isMouseInScrollArea = scrollAreaRect.Contains(mousePos);
    bool isFormFocused = GHUI::IsFormFocused();

    if (isMouseInScrollArea && isFormFocused && GHUI::IsMouseClicked(0))
        mouseDownPos = mousePos;

    if (isMouseInScrollArea && isFormFocused && GHUI::IsMouseDragging(0)) // カテゴリ領域内でのみドラッグを有効にする
    {
        GHVec2 dragDelta = mousePos - mouseDownPos;

        if (!isDragging)
        {
            float distSq = dragDelta.x * dragDelta.x + dragDelta.y * dragDelta.y;
            if (distSq > dragThreshold * dragThreshold)
            {
                isDragging = true;
                dragStartPos = mousePos;
            }
        }

        if (isDragging)
        {
            float deltaTime = 1_DeltaTime;
            GHVec2 moveDelta = mousePos - dragStartPos;

            float velocityY = moveDelta.y / deltaTime;
            momentumVelocity = velocityY * sensitivity;

            scrollOffsetY -= moveDelta.y;
            dragStartPos = mousePos;
        }
    }
    else
    {
        if (isDragging)
        {
            isDragging = false;
        }
    }

    // モメンタムスクロール適用
    if (!isDragging && std::abs(momentumVelocity) > 0.0f)
    {
        float deltaTime = 1_DeltaTime;
        scrollOffsetY -= momentumVelocity * deltaTime;
        momentumVelocity *= friction;

        // 速度が小さくなったら停止
        if (std::abs(momentumVelocity) < 0.5f)
        {
            momentumVelocity = 0.0f;
        }
    }

    // スクロール範囲制限
    float maxScrollOffset = categoryHeight * (categories->size() + 2 - visibleCategoryCount) + 
                          (categories->size() % 2 == 1 ? categoryHeight / 2.0f : 0.0f);
    scrollOffsetY = std::max(0.0f, std::min(scrollOffsetY, maxScrollOffset));

    float followSpeed = isDragging ? 0.25f : 0.1f;
    scrollAnimPos += ((scrollOffsetY - scrollAnimPos) * followSpeed) * 1_DeltaTime;
    GHUI::SetCursorPosY(GHUI::GetCursorPosY() - scrollAnimPos + 2.5f);

    int tmpIndex = 1;
    for (auto &category : *categories)
    {
        bool isChangeColor = currentCategoryIndex != tmpIndex;
        if (isChangeColor)
            GHUI::PushStyleColor(GHUICol_HeaderHovered, GHVec4(0.0f, 0.0f, 0.0f, 0.0f));
        if (GHUI::Selectable(opend->getOpenDMsgTable()[category->GetNameMsgId()], currentCategoryIndex == tmpIndex, 0, {80.0f, 70.0f}))
        {
            GHVec2 mouseDelta = GHUI::GetMousePos() - mouseDownPos;
            if ((mouseDelta.x * mouseDelta.x + mouseDelta.y * mouseDelta.y) < 100.0f)
            {
                currentCategoryMsgId = category->GetNameMsgId();
                currentCategoryIndex = tmpIndex;
            }
        }
        if (isChangeColor)
            GHUI::PopStyleColor();

        GHVec2 tmpPos = GHUI::GetCursorPos();

        GHUI::SetCursorPos(tmpPos - GHVec2{-15.0f, 75.0f});
        GHUI::PushStyleColor(GHUICol_Text, opend->getOpenDStyleColors()[GHUICol_Text]);
        GHUI::Image(opend->getTextureList()[category->GetIconTexId()], {48.0f, 48.0f}, {0, 0}, {1, 1}, opend->getOpenDStyleColors()[GHUICol_Text]);
        GHUI::PopStyleColor();
        GHUI::SetCursorPos(tmpPos);
        tmpIndex++;
    }

    GHUI::PopClipRect();

    GHUI::SetFormFontScale(1.0f);

    GHUI::EndGroup();
    GHUI::PopStyleColor(4);
    GHUI::PopStyleVar(5);
}
