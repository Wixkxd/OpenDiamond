#include "OpenDNoticeUI.h"

#include "../OpenD.h"

OpenDNoticeUI::OpenDNoticeUI(OpenD *opend)
    : opend(opend)
{
}

OpenDNoticeUI::~OpenDNoticeUI()
{
}

void OpenDNoticeUI::notify(std::string title, std::string text, float displayTime, int notifyId)
{
    notifications.emplace_back(notifyId, OpenDNoticeWidget(opend, title, text, displayTime));
}

void OpenDNoticeUI::update()
{
    int hideNoticeCount = 0;
    float stackOffset = 0.0f;
    for (unsigned int i = 0; i < notifications.size(); i++)
    {
        auto &notice = notifications[i].second;

        notice.setLine(i - hideNoticeCount);
        notice.setStackOffset(stackOffset);
        notice.update();
        if (notice.isShow())
            stackOffset += notice.getStackHeight();
        if (!notice.isShow())
            hideNoticeCount++;
    }
    for (auto itr = notifications.begin(); itr != notifications.end();)
    {
        if (itr->second.canDelete())
            itr = notifications.erase(itr);
        else
            itr++;
    }
}
