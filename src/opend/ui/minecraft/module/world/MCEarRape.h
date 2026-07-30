#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../../widget/MCModuleWidget.h"

class MCEarRape : public MCModuleWidget
{
    int interval = 0;
    int button = 0;
    bool start;
    mc_boost::shared_ptr<mc::Entity> target = nullptr;

    enum class Mode
    {
        MultiMode,
        SingleMode,
        Disabled
    };

    Mode mode;

public:
    OpenDBaseForm *baseForm;
    MCEarRape(OpenDBaseForm *parent)
        : MCModuleWidget(parent, "OPEND_CHEAT_EAR_RAPE"), OPEN_D_MESSAGE_NULL), OPEN_D_MESSAGE_NULL, false)
    {
        baseForm = parent;
    }

    std::string insertPlayerNameInMsg(std::string &name, EOpenDMessageTable msg)
    {
        return std::regex_replace(opendMsg()[msg], std::regex("\\{mode\\}"), name);
    }

    inline void moduleBackground() override
    {
        if (isEnable())
        {
            OpenDNoticeUI *noticeUi = opendNotice();
            std::string modeMsg;
            mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
            if (!minecraft)
                return;
            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
            if (!me)
                return;
            mc::Level *level = me->level;
            if (!level)
                return;

            if (BUTTON_DPAD_DOWN && BUTTON_ZL)
                button++;
            else
                button = 0;

            if (button == 1)
            {
                if (minecraft->targetEntity)
                {
                    modeMsg = "Single";
                    if (mode != MCEarRape::Mode::SingleMode || target.get() != minecraft->targetEntity.get())
                    {
                        mc::ConsoleUIController().PlayUISFX(*(mc::SoundEvent **) 0x109C6260);
                    }
                    target = minecraft->targetEntity.get();
                    mode = MCEarRape::Mode::SingleMode;
                }
                else
                {
                    target = nullptr;
                    modeMsg = "Multi";
                    if (mode != MCEarRape::Mode::MultiMode)
                    {
                        mc::ConsoleUIController().PlayUISFX(*(mc::SoundEvent **) 0x109C6260);
                    }
                    mode = MCEarRape::Mode::MultiMode;
                }
                start = true;
                noticeUi->notify(opendMsg()[OPEN_D_MESSAGE_NULL], insertPlayerNameInMsg(modeMsg), OPEN_D_MESSAGE_NULL), 6.0f, -1, baseForm);
            }

            if (!start)
                return;

            interval++;
            if (interval % 150 != 0)
                return;

            mc::ClientPacketListener *listener = me->packetListener;

            int vol = -100;
            int count = 10;

            if (target)
            {
                for (int i = 0; i < count; i++)
                {
                    mc_boost::shared_ptr<mc::Packet> sound1(mc::ClientboundSoundPacket::__ct(
                            target->position.x, target->position.y, target->position.z, vol, vol, 0, *(mc::SoundEvent **) 0x109C6928, 1));
                    listener->send(sound1);
                    sound1->deletePacket();
                }
            }
            else
            {
                for (mc_boost::shared_ptr<mc::Player> player : level->players)
                {
                    for (int i = 0; i < count; i++)
                    {
                        mc_boost::shared_ptr<mc::Packet> sound1(mc::ClientboundSoundPacket::__ct(
                                player.get()->position.x, player.get()->position.y, player.get()->position.z, vol, vol, 0, *(mc::SoundEvent **) 0x109C6928, 7));
                        listener->send(sound1);
                        sound1->deletePacket();
                    }
                }
            }
        }
    }
};