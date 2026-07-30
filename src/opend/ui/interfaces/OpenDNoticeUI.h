#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "OpenDNoticeWidget.h"

class OpenD;

class OpenDNoticeUI
{
    std::vector<std::pair<int, OpenDNoticeWidget>> notifications;

    OpenD *opend;

public:
    OpenDNoticeUI(OpenD *opend);
    ~OpenDNoticeUI();

    void notify(std::string title, std::string text, float displayTime, int notifyId = -1);
    void update();
};