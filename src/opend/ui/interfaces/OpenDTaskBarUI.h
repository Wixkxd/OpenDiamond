#pragma once

#include "../ghui/ghui.h"

#include "category/OpenDCategory.h"

class OpenD;

class OpenDTaskBarUI
{
    OpenD *opend;
    std::vector<OpenDCategory *> *categories;
    EOpenDMessageTable currentCategoryMsgId;
    bool isLogoButtonActive;
    int currentCategoryIndex = 0;
    float scrollAnimPos = 0.0f;
    float scrollOffsetY{0.0f};
public:
    OpenDTaskBarUI(OpenD *opend, std::vector<OpenDCategory *> *categories);
    ~OpenDTaskBarUI();

    inline EOpenDMessageTable GetCurrentCategoryMsgId() const { return currentCategoryMsgId; };
    inline bool IsLogoButtonActive() const { return isLogoButtonActive; };
    void Update();
};