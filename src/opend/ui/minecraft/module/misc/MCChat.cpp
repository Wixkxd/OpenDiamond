#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCChat.h"

#include <regex>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/clientbound/ClientboundSoundPacket.hpp>
#include <libs/mc/client/app/CMinecraftApp.hpp>
#include <libs/mc/client/nn/NQRNetworkPlayer.hpp>
#include <utils/strUtils.h>

#include "../../../OpenD.h"
#include "../../MCPlayerInfo.h"
#include "../../hook/MCChatPacketHandlePatch.h"
#include "../../../interfaces/OpenDPhraseInputForm.h"

void MCChat::PushPlayerColor(int smallId)
{
    if (!opend) return;
    auto& styleColors = opend->getOpenDStyleColors();

    int colId = mc::CMinecraftApp::getInstance()->GetPlayerColour(smallId);

    const GHVec4& defaultColor = styleColors[GHUICol_FormBg];
    const GHVec4& color = colId >= 0 && colId < 8 ? styleColors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_COLOR_WHITE + colId] : defaultColor;
    const GHVec4& activeColor = colId >= 0 && colId < 8 ? styleColors[OPEN_D_COLORS_PLAYER_LIST_SELECTABLE_ACTIVE_COLOR_WHITE + colId] : defaultColor;

    GHUI::PushStyleColor(GHUICol_Button, color);
    GHUI::PushStyleColor(GHUICol_ButtonHovered, activeColor);
    GHUI::PushStyleColor(GHUICol_ButtonActive, activeColor);
}

void MCChat::PopPlayerColor()
{
    GHUI::PopStyleColor(3);
}

void MCChat::Main()
{
    if (!IsEnable() || !opend)
    {
        return;
    }

    GHUI::SetNextFormSize(formSize);
    Overlay(("Chat"),
        [this]()
        {
            if (!opend) return;
            auto& msgTable = opend->getOpenDMsgTable();
            auto& textureList = opend->getTextureList();
            auto& styleColors = opend->getOpenDStyleColors();

            const float footer_height_to_reserve = GHUI::GetStyle().ItemSpacing.y + GHUI::GetFrameHeightWithSpacing();
            auto &msgs = MCChatPacketHandlePatchGetMsgs();

            if (GHUI::BeginChild("ScrollingRegion", GHVec2(0, -footer_height_to_reserve), GHUIChildFlags_None, GHUIFormFlags_HorizontalScrollbar | GHUIFormFlags_NoNavFocus | GHUIFormFlags_NoNav))
            {
                GHUI::SetFormFontScale(fontSize);
                GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, GHVec2(4, 1));
                GHUI::PushTextWrapPos(GHUI::GetCursorScreenPos().x - GHUI::GetFormPos().x + GHUI::GetFormSize().x - GHUI::GetStyle().ScrollbarSize);

                for (auto &msg : msgs)
                {
                    std::string msgStr = msg;
//                    std::regex playerRegex("<(.*?)>");
//                    std::smatch match;
//                    auto it = msgStr.cbegin();
//
//                    try
//                    {
//                        while (std::regex_search(it, msgStr.cend(), match, playerRegex))
//                        {
//                            GHUI::TextUnformatted(match.prefix().str().c_str());
//                            GHUI::SameLine(0, 0);
//
//                            std::string playerNameWithBrackets = match[0].str();
//                            std::string playerName = match[1].str();
//                            std::wstring widePlayerName = UCS1ToUCS2(playerName);
//                            MCPlayerInfo playerInfo(widePlayerName.c_str());
//
//                            if (auto networkPlayer = playerInfo.getNetworkPlayer())
//                            {
//                                int smallId = networkPlayer->GetSmallId();
//                                PushPlayerColor(smallId);
//                                GHUI::PushID(idCount);
//                                if (GHUI::BeginPopupContextItem(playerName.c_str()))
//                                {
//                                    if (isReplyMode || isDMMode)
//                                    {
//                                        if (strcmp(msgTable.getMessage(OPEN_D_MESSAGE_SETTINGS_CANCEL), "null") != 0 && GHUI::Selectable(msgTable.getMessage(OPEN_D_MESSAGE_SETTINGS_CANCEL)))
//                                        {
//                                            isReplyMode = false;
//                                            replyPlayerName.clear();
//                                            isDMMode = false;
//                                        }
//                                    }
//                                    if (strcmp(msgTable.getMessage(OPEN_D_MESSAGE_MESSAGE_REPLY), "null") != 0 && GHUI::Selectable(msgTable.getMessage(OPEN_D_MESSAGE_MESSAGE_REPLY)))
//                                    {
//                                        isReplyMode = true;
//                                        replyPlayerName = playerName;
//                                        isDMMode = false;
//                                    }
//                                    if (strcmp(msgTable.getMessage(OPEN_D_MESSAGE_MESSAGE_SEND_DM), "null") != 0 && GHUI::Selectable(msgTable.getMessage(OPEN_D_MESSAGE_MESSAGE_SEND_DM)))
//                                    {
//                                        isReplyMode = false;
//                                        replyPlayerName = playerName;
//                                        isDMMode = true;
//                                    }
//                                    GHUI::EndPopup();
//                                }
//                                if (GHUI::SmallButton(playerName.c_str()))
//                                {
//                                    GHUI::OpenPopup(playerName.c_str());
//                                }
//                                idCount++;
//                                GHUI::PopID();
//                                PopPlayerColor();
//                                GHUI::SameLine(0, 0);
//                            }
//                            else
//                            {
//                                GHUI::TextUnformatted(playerNameWithBrackets.c_str());
//                                GHUI::SameLine(0, 0);
//                            }
//
//                            it = match.suffix().first;
//                        }
//                    }
//                    catch (const std::regex_error &e)
//                    {
//                        //
//                    }
                    GHUI::TextUnformatted(msgStr.c_str());
                }
                GHUI::PopTextWrapPos();
                if (scrollToBottom || (autoScroll && GHUI::GetScrollY() >= GHUI::GetScrollMaxY()))
                    GHUI::SetScrollHereY(1.0f);
                scrollToBottom = false;

                GHUI::PopStyleVar();
            }

            GHUI::EndChild();

            GHUIInputTextFlags input_text_flags = GHUIInputTextFlags_EnterReturnsTrue | GHUIInputTextFlags_EscapeClearsAll | GHUIInputTextFlags_CallbackCompletion | GHUIInputTextFlags_CallbackHistory | GHUIInputTextFlags_NoLabelText;

            auto sendButtonSize = GHUI::GetFontSize();
            auto searchBoxWidth = GHUI::GetFormSize().x - sendButtonSize * 3.0f - 
                                  GHUI::GetStyle().ItemInnerSpacing.x * 5.0f - 
                                  GHUI::GetStyle().FormPadding.x * 2.0f - 
                                  10.0f;
            const char* hintTextCStr = msgTable.getMessage(OPEN_D_MESSAGE_MESSAGE_SEND);
            std::string hintText = strcmp(hintTextCStr, "null") != 0 ? hintTextCStr : "Send";

            if (isReplyMode || isDMMode)
            {
                const char* modeTextCStr = isReplyMode ? msgTable.getMessage(OPEN_D_MESSAGE_MESSAGE_REPLY_TO) : msgTable.getMessage(OPEN_D_MESSAGE_MESSAGE_SENDING_DM_TO);
                const char* modeText = strcmp(modeTextCStr, "null") != 0 ? modeTextCStr : (isReplyMode ? "Reply to" : "DM to");
                hintText = replyPlayerName + " " + modeText;
            }
            GHUI::SetCursorPosX(GHUI::GetCursorPos().x + 10.0f);
            GHUI::PushStyleColor(GHUICol_FrameBg, GHVec4(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3]));
            GHUI::InputTextEx("Input", hintText.c_str(), InputBuf, GH_ARRAYSIZE(InputBuf), GHVec2(searchBoxWidth, 0.0f), input_text_flags, [](GHUIInputTextCallbackData *data) { return 0; });
            GHUI::PopStyleColor();
            GHUI::SameLine();
            if (GHUI::ImageButton(textureList[OPEN_D_TEXTURE_CATEGORY_MESSAGE], sendButtonSize, 0, 1, -1, GHVec4(0, 0, 0, 0), styleColors[GHUICol_Text]))
            {
                isStandardPhraseInputFormOpen = true;
            }
            if (isStandardPhraseInputFormOpen)
            {
                GHUI::SetNextFormPos({475.0f, 320.0f});
                OpenDPhraseInputForm(opend, isStandardPhraseInputFormOpen, InputBuf, sizeof(InputBuf));
            }
            GHUI::SameLine();
            if (GHUI::ImageButton(textureList[OPEN_D_TEXTURE_CATEGORY_MESSAGE_SEND], sendButtonSize, 0, 1, -1, GHVec4(0, 0, 0, 0), styleColors[GHUICol_Text]))
            {
                if (*InputBuf)
                {
                    std::string message = InputBuf;
                    if (isReplyMode)
                    {
                        const char* prefixCStr = msgTable.getMessage(OPEN_D_MESSAGE_MESSAGE_REPLY_PREFIX);
                        const char* suffixCStr = msgTable.getMessage(OPEN_D_MESSAGE_MESSAGE_REPLY_SUFFIX);
                        const char* prefix = strcmp(prefixCStr, "null") != 0 ? prefixCStr : ">>";
                        const char* suffix = strcmp(suffixCStr, "null") != 0 ? suffixCStr : "";
                        message = std::string(prefix) + " <" + replyPlayerName + "> " + std::string(suffix) + " " + message;
                        isReplyMode = false;
                        replyPlayerName.clear();
                    }
                    if (isDMMode)
                    {
                        mc::Minecraft* mc = mc::Minecraft::GetInstance();
                        if (mc && mc->thePlayer) {
                            auto &msgs = MCChatPacketHandlePatchGetMsgs();
                            std::string myName = UCS2ToUTF8(mc->thePlayer->name);
                            msgs.emplace_back("<" + replyPlayerName + "> にメッセージを送信しました: " + message);
                            const char* dmFromCStr = msgTable.getMessage(OPEN_D_MESSAGE_MESSAGE_DM_FROM);
                            const char* dmFrom = strcmp(dmFromCStr, "null") != 0 ? dmFromCStr : " (DM): ";
                            message = "dm@<" + replyPlayerName + ">" + dmFrom + message;
                        }
                        isDMMode = false;
                        replyPlayerName.clear();
                    }
                    message.erase(std::remove(message.begin(), message.end(), '\n'), message.end());
                    message.erase(std::remove(message.begin(), message.end(), '\r'), message.end());

                    auto buffer = UTF8ToUCS2(message.c_str());
                    mc::Minecraft* mc = mc::Minecraft::GetInstance();
                    if (mc && mc->thePlayer)
                    {
                        mc_boost::shared_ptr<mc::Packet> packet(mc::ClientboundChatPacket::__ct(nullptr, buffer.c_str(), mc::ClientboundChatPacket::EChatPacketMessage::unk_0, 0));
                        mc->thePlayer->packetListener->send(packet);
                        packet->deletePacket();
                    }
                }
                memset((void *)InputBuf, 0, GH_ARRAYSIZE(InputBuf));
            }
            GHUI::SetFormFontScale(1.0f);
        },
        formSize, GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3]), {870.0f, 240.0f}, rounding);
}

void MCChat::SyncConfig(toml::table &config)
{
    OpenDOverlayModule::SyncConfig(config);
    
    auto ibackgroundColor = GetConfig(("background_color"), (int)uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
    GHVec4 v4backgroundColor = GHColor(ibackgroundColor);
    backgroundColor[0] = v4backgroundColor.x; backgroundColor[1] = v4backgroundColor.y;
    backgroundColor[2] = v4backgroundColor.z; backgroundColor[3] = v4backgroundColor.w;

    rounding = GetConfig(("rounding"), rounding);
    formSize.x = GetConfig(("form_size_x"), formSize.x);
    formSize.y = GetConfig(("form_size_y"), formSize.y);
    fontSize = GetConfig(("font_size"), fontSize);
}

void MCChat::ModuleConfigMenu()
{
    OpenDOverlayModule::ModuleConfigMenu();
    GHUI::ColorEdit4(("BackgroundColor"), backgroundColor);
    GHUI::SliderFloat(("Rounding"), &rounding, 0.0f, 10.0f);
    GHUI::SliderFloat(("FormSizeX"), &formSize.x, 0.0f, 1280.0f);
    GHUI::SliderFloat(("FormSizeY"), &formSize.y, 0.0f, 720.0f);
    GHUI::SliderFloat(("FontSize"), &fontSize, 0.1f, 5.0f);

    InsertConfig(("background_color"), (int)uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
    InsertConfig(("rounding"), rounding);
    InsertConfig(("form_size_x"), formSize.x);
    InsertConfig(("form_size_y"), formSize.y);
    InsertConfig(("font_size"), fontSize);
}

#endif // MICRO_DIAMOND_ENABLED
