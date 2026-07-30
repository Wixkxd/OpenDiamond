#include "OpenDMessageCategory.h"

#include <regex>

#include <libs/mc/client/nn/NQRNetworkPlayer.hpp>
#include <utils/strUtils.h>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/client/app/CMinecraftApp.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>

#include "../../OpenD.h"
#include "../../minecraft/MCPlayerInfo.h"
#include "../../minecraft/hook/MCChatPacketHandlePatch.h"
#include "../OpenDPhraseInputForm.h"
#include "OpenDPlayerCategory.h"

OpenDMessageCategory::OpenDMessageCategory(OpenD *opend)
    : OpenDCategory(opend, "Message", OPEN_D_MESSAGE_MESSAGE, OPEN_D_TEXTURE_CATEGORY_MESSAGE, {})
{
    MCChatPacketHandlePatchInit();
    MCChatPacketHandlePatch(true);
}

OpenDMessageCategory::~OpenDMessageCategory()
{
    MCChatPacketHandlePatchShutdown();
}

void OpenDMessageCategory::CategoryBackground()
{
    MCChatPacketHandleUpdate();
}

void OpenDMessageCategory::PushPlayerColor(int smallId)
{
    int colId = mc::CMinecraftApp::getInstance()->GetPlayerColour(smallId);

    if (colId == 0)
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_WHITE]);
    else if (colId == 1)
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_GREEN]);
    else if (colId == 2)
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_RED]);
    else if (colId == 3)
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_BLUE]);
    else if (colId == 4)
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_PINK]);
    else if (colId == 5)
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_ORANGE]);
    else if (colId == 6)
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_YELLOW]);
    else if (colId == 7)
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_LIGHT_BLUE]);
    else
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[GHUICol_FormBg]);

    if (colId == 0)
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_WHITE]);
    else if (colId == 1)
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_GREEN]);
    else if (colId == 2)
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_RED]);
    else if (colId == 3)
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_BLUE]);
    else if (colId == 4)
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_PINK]);
    else if (colId == 5)
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_ORANGE]);
    else if (colId == 6)
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_YELLOW]);
    else if (colId == 7)
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_LIGHT_BLUE]);
    else
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[GHUICol_FormBg]);

    if (colId == 0)
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_WHITE]);
    else if (colId == 1)
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_GREEN]);
    else if (colId == 2)
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_RED]);
    else if (colId == 3)
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_BLUE]);
    else if (colId == 4)
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_PINK]);
    else if (colId == 5)
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_ORANGE]);
    else if (colId == 6)
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_YELLOW]);
    else if (colId == 7)
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_LIGHT_BLUE]);
    else
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[GHUICol_FormBg]);
}

void OpenDMessageCategory::PopPlayerColor()
{
    GHUI::PopStyleColor(3);
}

void OpenDMessageCategory::CategoryForeground()
{
    GHDrawList *drawList = GHUI::GetFormDrawList();
    const GHVec2 backgroundPos1 = {20.0f, 20.0f};
    const GHVec2 backgroundPos2 = {1140.0f, 700.0f};
    GHVec4 bgColor = opend->getOpenDStyleColors()[GHUICol_FormBg];
    bgColor.w = 0.6f; // 半透明にする
    const GHU32 backgroundColor = GHColor(bgColor);
    const float backgroundRounding = 10.0f;
    const float startCursorPosX = 40.0f;
    const float startCursorY1 = 40.0f;

    drawList->AddRectFilled(backgroundPos1, backgroundPos2, backgroundColor, backgroundRounding);

    GHUI::SetCursorPos({startCursorPosX, startCursorY1});
    GHUI::BeginGroup();

    //GHUI::Separator();

    const float footer_height_to_reserve = GHUI::GetStyle().ItemSpacing.y + GHUI::GetFrameHeightWithSpacing() + 10.0f;
    //int idCount = 0;
    auto &msgs = MCChatPacketHandlePatchGetMsgs();

    if (GHUI::BeginChild("ScrollingRegion", GHVec2(backgroundPos2.x - backgroundPos1.x - 10.0f - GHUI::GetStyle().ScrollbarSize / 2, -footer_height_to_reserve), GHUIChildFlags_None, GHUIFormFlags_HorizontalScrollbar | GHUIFormFlags_NoNavFocus))
    {
        GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(4, 1));
        GHUI::PushTextWrapPos(GHUI::GetCursorScreenPos().x - GHUI::GetFormPos().x + GHUI::GetFormSize().x - GHUI::GetStyle().ScrollbarSize);

        for (auto &msg : msgs)
        {
            std::string msgStr = msg;
//            std::regex playerRegex("<(.*?)>");
//            std::smatch match;
//            auto it = msgStr.cbegin();
//
//            try
//            {
//                while (std::regex_search(it, msgStr.cend(), match, playerRegex))
//                {
//                    GHUI::TextUnformatted(match.prefix().str().c_str());
//                    GHUI::SameLine(0, 0);
//
//                    std::string playerNameWithBrackets = match[0].str();
//                    std::string playerName = match[1].str();
//                    std::wstring widePlayerName = UCS1ToUCS2(playerName);
//                    MCPlayerInfo playerInfo(widePlayerName.c_str());
//
//                    if (auto networkPlayer = playerInfo.getNetworkPlayer())
//                    {
//                        int smallId = networkPlayer->GetSmallId();
//                        PushPlayerColor(smallId);
//                        GHUI::PushID(idCount);
//                        if (GHUI::BeginPopupContextItem(playerName.c_str()))
//                        {
//                            if (GHUI::Selectable(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MESSAGE_REPLY]))
//                            {
//                                isReplyMode = true;
//                                replyPlayerName = playerName;
//                            }
//                            if (GHUI::Selectable(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MESSAGE_SEND_DM]))
//                            {
//                                isReplyMode = false;
//                                replyPlayerName = playerName;
//                                isDMMode = true;
//                            }
//                            GHUI::EndPopup();
//                        }
//                        if (GHUI::SmallButton(playerName.c_str()))
//                        {
//                            GHUI::OpenPopup(playerName.c_str());
//                        }
//                        idCount++;
//                        GHUI::PopID();
//                        PopPlayerColor();
//                        GHUI::SameLine(0, 0);
//                    }
//                    else
//                    {
//                        GHUI::TextUnformatted(playerNameWithBrackets.c_str());
//                        GHUI::SameLine(0, 0);
//                    }
//
//                    it = match.suffix().first;
//                }
//            }
//            catch(const std::regex_error& e)
//            {
//                //
//            }
            GHUI::TextUnformatted(msgStr.c_str());
        }
        GHUI::PopTextWrapPos();
        if (scrollToBottom || (autoScroll && GHUI::GetScrollY() >= GHUI::GetScrollMaxY()))
            GHUI::SetScrollHereY(1.0f);
        scrollToBottom = false;

        GHUI::PopStyleVar();
    }

    GHUI::EndChild();
    //GHUI::Separator();

    GHUIInputTextFlags input_text_flags = GHUIInputTextFlags_EnterReturnsTrue | GHUIInputTextFlags_EscapeClearsAll | GHUIInputTextFlags_CallbackCompletion | GHUIInputTextFlags_CallbackHistory | GHUIInputTextFlags_NoLabelText;
    GHUI::PushStyleColor(GHUICol_FrameBg, backgroundColor);

    auto sendButtonSize = GHUI::GetFontSize();
    auto searchBoxWidth = (backgroundPos2.x - backgroundPos1.x - GHUI::GetStyle().FormPadding.x * 2.0f) - sendButtonSize * 2.0f - GHUI::GetStyle().ItemInnerSpacing.x * 5.0f - GHUI::GetStyle().FormPadding.x;

    if (isReplyMode || isDMMode)
    {
        GHUI::PushStyleColor(GHUICol_Button, opend->getOpenDStyleColors()[OPEN_D_COLORS_ENABLE_MODULE_BACKGROUND]);
        GHUI::PushStyleColor(GHUICol_ButtonActive, opend->getOpenDStyleColors()[OPEN_D_COLORS_ENABLE_MODULE_ACTIVE_BACKGROUND]);
        GHUI::PushStyleColor(GHUICol_ButtonHovered, opend->getOpenDStyleColors()[OPEN_D_COLORS_ENABLE_MODULE_HOVER_BACKGROUND]);

        std::string replyButtonText = replyPlayerName + " " + (isReplyMode ? opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MESSAGE_REPLY_TO] : opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MESSAGE_SENDING_DM_TO]);
        auto replyButtonSize = GHUI::CalcTextSize(replyButtonText.c_str());
        if (GHUI::Button(replyButtonText.c_str(), GHVec2(replyButtonSize.x + GHUI::GetStyle().FramePadding.x * 2.0f, 0.0f)))
        {
            isReplyMode = false;
            replyPlayerName.clear();
        }
        GHUI::PopStyleColor(3);
        GHUI::SameLine();
        searchBoxWidth -= replyButtonSize.x + GHUI::GetStyle().FramePadding.x * 2.0f + GHUI::GetStyle().ItemSpacing.x;
    }

    GHUI::InputTextEx("Input", opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MESSAGE_SEND], InputBuf, GH_ARRAYSIZE(InputBuf), GHVec2(searchBoxWidth, 0.0f), input_text_flags, [](GHUIInputTextCallbackData* data){return 0;});
    GHUI::SameLine();
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_CATEGORY_MESSAGE], sendButtonSize, 0, 1, -1, GHVec4(0, 0, 0, 0), opend->getOpenDStyleColors()[GHUICol_Text]))
    {
        isStandardPhraseInputFormOpen = true;
    }
    if (isStandardPhraseInputFormOpen)
    {
        GHUI::SetNextFormPos({475.0f, 320.0f});
        OpenDPhraseInputForm(opend, isStandardPhraseInputFormOpen, InputBuf, sizeof(InputBuf));
    }
    GHUI::SameLine();
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_CATEGORY_MESSAGE_SEND], sendButtonSize, 0, 1, -1, GHVec4(0, 0, 0, 0), opend->getOpenDStyleColors()[GHUICol_Text]))
    {
        if (*InputBuf)
        {
            std::string message = InputBuf;
            if (isReplyMode)
            {
                message = std::string(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MESSAGE_REPLY_PREFIX]) + " <" + replyPlayerName + "> " + std::string(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MESSAGE_REPLY_SUFFIX]) + " " + message;
                isReplyMode = false;
                replyPlayerName.clear();
            }
            if (isDMMode)
            {
                std::string myName = UCS2ToUTF8(mc::Minecraft::GetInstance()->thePlayer->name);
                msgs.emplace_back("<" + replyPlayerName + "> にメッセージを送信しました: " + message);
                message = "dm@<" + replyPlayerName + ">" + opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MESSAGE_DM_FROM] + message;
                isDMMode = false;
                replyPlayerName.clear();
            }
            message.erase(std::remove(message.begin(), message.end(), '\n'), message.end());
            message.erase(std::remove(message.begin(), message.end(), '\r'), message.end());

            auto buffer = UTF8ToUCS2(message.c_str());
            auto me = mc::Minecraft::GetInstance()->thePlayer;

            mc_boost::shared_ptr<mc::Packet> packet(mc::ClientboundChatPacket::__ct(nullptr, buffer.c_str(), mc::ClientboundChatPacket::EChatPacketMessage::unk_0, 0));
            if (me)
                me->packetListener->send(packet);
            packet->deletePacket();
        }
        memset((void *) InputBuf, 0, GH_ARRAYSIZE(InputBuf));
    }
    GHUI::PopStyleColor();
    GHUI::EndGroup();
}
