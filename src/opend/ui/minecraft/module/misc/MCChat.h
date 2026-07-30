#pragma once

#include <deque>
#include <string>
#include <utils/DeltaTime.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDOverlayModule.h"

class OpenD;

class MCChat : public OpenDOverlayModule
{
    bool autoScroll{true};
    bool scrollToBottom{false};
    bool isStandardPhraseInputFormOpen{false};
    bool isReplyMode{false};
    bool isDMMode{false};

    char InputBuf[256] = {};
    std::string replyPlayerName;

    float backgroundColor[4] = {0.0f, 0.0f, 0.0f, 0.4f};
    float rounding{10.0f};
    GHVec2 formSize{400.0f, 200.0f};
    float fontSize{1.0f};

    void PushPlayerColor(int smallId);
    void PopPlayerColor();

public:
    inline MCChat(OpenD *opend)
        : OpenDOverlayModule(opend, ("Chat"), OPEN_D_MESSAGE_MESSAGE, OPEN_D_TEXTURE_CATEGORY_MESSAGE, true)
    {
    }

    void Main() override;
    void SyncConfig(toml::table &config) override;
    void ModuleConfigMenu() override;
};
