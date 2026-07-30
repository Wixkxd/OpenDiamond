#include "OpenDShutdownUI.h"

#include <coreinit/launch.h>

#include "../ghui/ghui.h"
#include "../OpenD.h"

OpenDShutdownUI::OpenDShutdownUI(OpenD *opend)
    : opend(opend)
{
}

OpenDShutdownUI::~OpenDShutdownUI()
{
}

void OpenDShutdownUI::Update()
{
    if (GHUI::BeginPopupModal("##Shutdown", nullptr, GHUIFormFlags_NoNav | GHUIFormFlags_NoMove | GHUIFormFlags_NoTitleBar))
    {
        GHUI::GetFormDrawList()->PushClipRectFullScreen();
        GHUI::GetFormDrawList()->AddRectFilled({0.0f, 0.0f}, GHUI::GetIO().DisplaySize, 0x80000000);
        GHUI::GetFormDrawList()->PopClipRect();
        GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SHUTDOWN_DO_YOU_WANT_TO_SHUT_DOWN]);
        GHUI::Spacing();
        if(GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SHUTDOWN])) OSShutdown();
        GHUI::SameLine();
        if(GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SHUTDOWN_RE_BOOT])) OSLaunchTitlel(OS_TITLE_ID_REBOOT, 0);
        GHUI::SameLine();
        if(GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SHUTDOWN_RE_START])) OSRestartGame(0, nullptr);
        GHUI::SameLine();
        if(GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SHUTDOWN_CANCEL])) GHUI::CloseCurrentPopup();
        GHUI::EndPopup();
    }

    if (isShowUI)
    {
        GHUI::OpenPopup("##Shutdown");
        isShowUI = false;
    }
}