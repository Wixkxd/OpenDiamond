#pragma once

#include <deque>
#include <string>

#include "../../ghui/ghui.h"
#include "../../string/EOpenDMessageTable.h"
#include "../../texture/EOpenDTextureId.h"

#include "OpenDCategory.h"

class OpenD;

class OpenDMessageCategory : public OpenDCategory
{
    std::deque<std::string> Items;

    bool autoScroll{true};
    bool scrollToBottom{false};
    bool isStandardPhraseInputFormOpen{false};
    bool isReplyMode{false};
    bool isDMMode{false};

    char InputBuf[256] = {};
    std::string replyPlayerName;

    void PushPlayerColor(int smallId);
    void PopPlayerColor();
public:
    OpenDMessageCategory(OpenD *opend);
    ~OpenDMessageCategory();

    virtual void CategoryBackground();
    virtual void CategoryForeground();
};
