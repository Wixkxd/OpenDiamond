#pragma once

#include <filesystem>

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/ColorMatcher.h>
#include <utils/kernel.hpp>

#include <opend/infrastructure/input/ControllerInputDefined.h>

#include "../../../interfaces/module/OpenDModule.h"
#include "../../../texture/OpenDTextureList.h"
#include "../../MCBlockPacketAPI.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCPixelArt : public OpenDModule, public MCHookEvent
{
    enum IMCPixelArtDirection
    {
        MC_PIXEL_ART_NORTH,
        MC_PIXEL_ART_EAST,
        MC_PIXEL_ART_SOUTH,
        MC_PIXEL_ART_WEST
    };

    OpenDTextureList textureList;
    std::vector<std::string> fileNames;
    MCBlockPacketAPI &blockPacketAPI;
    uint64_t pixelArtTaskId = 0;

    int count = 0;
    int selectedTmp = 0;
    int imgX = 0;
    int imgY = 0;
    int imgPitch = 0;
    unsigned int *img = nullptr;
    GHTextureID imgId = nullptr;
    int direction = 0;
    bool isWall = false;

    ColorMatcher matcher;

    mc::BlockPos startpos;

public:
    inline MCPixelArt(OpenD *opend)
        : OpenDModule(opend, ("PixelArt"), OPEN_D_MESSAGE_WORLD_PIXEL_ART, OPEN_D_TEXTURE_NULL), textureList(opend)
        , blockPacketAPI(opend->getBlockPacketAPI())
    {
        matcher.addColor(1, 0x7C7C7CFF);
        matcher.addColor(1 + (1 << 0x10), 0x977061FF);
        matcher.addColor(1 + (2 << 0x10), 0xA87A6AFF);
        matcher.addColor(1 + (3 << 0x10), 0xB9B9BBFF);
        matcher.addColor(1 + (4 << 0x10), 0xC2C2C5FF);
        matcher.addColor(1 + (5 << 0x10), 0x858585FF);
        matcher.addColor(1 + (6 << 0x10), 0x8B8B8DFF);
        matcher.addColor(3, 0x8A6345FF);
        matcher.addColor(3 + (1 << 0x10), 0x7D5A3FFF);
        matcher.addColor(4, 0x808080FF);
        matcher.addColor(5, 0xA48552FF);
        matcher.addColor(5 + (1 << 0x10), 0x6D5130FF);
        matcher.addColor(5 + (2 << 0x10), 0xC8B87EFF);
        matcher.addColor(5 + (3 << 0x10), 0xA17452FF);
        matcher.addColor(5 + (4 << 0x10), 0xAD5E34FF);
        matcher.addColor(5 + (5 << 0x10), 0x402913FF);
        matcher.addColor(7, 0x616161FF);
        matcher.addColor(14, 0x9D9683FF);
        matcher.addColor(15, 0x8E8580FF);
        matcher.addColor(16, 0x767676FF);
        matcher.addColor(19, 0xC4C556FF);
        matcher.addColor(19 + (1 << 0x10), 0xA19F3FFF);
        matcher.addColor(21, 0x6E738BFF);
        matcher.addColor(22, 0x29468BFF);
        matcher.addColor(24 + (2 << 0x10), 0xDAD29FFF);
        matcher.addColor(15, 0x734B36FF);
        matcher.addColor(35, 0xEAEDEDFF);
        matcher.addColor(35 + (1 << 0x10), 0xF17716FF);
        matcher.addColor(35 + (2 << 0x10), 0xBE46B5FF);
        matcher.addColor(35 + (3 << 0x10), 0x3CB0DAFF);
        matcher.addColor(35 + (4 << 0x10), 0xF9C72AFF);
        matcher.addColor(35 + (5 << 0x10), 0x71BA1AFF);
        matcher.addColor(35 + (6 << 0x10), 0xEE90AEFF);
        matcher.addColor(35 + (7 << 0x10), 0x3F4548FF);
        matcher.addColor(35 + (8 << 0x10), 0x8F8F87FF);
        matcher.addColor(35 + (9 << 0x10), 0x158A92FF);
        matcher.addColor(35 + (10 << 0x10), 0x7B2BADFF);
        matcher.addColor(35 + (11 << 0x10), 0x353A9EFF);
        matcher.addColor(35 + (12 << 0x10), 0x734829FF);
        matcher.addColor(35 + (13 << 0x10), 0x556E1CFF);
        matcher.addColor(35 + (14 << 0x10), 0xA22823FF);
        matcher.addColor(35 + (15 << 0x10), 0x1F1B1BFF);
        matcher.addColor(41, 0xFBF254FF);
        matcher.addColor(42, 0xE1E1E1FF);
        matcher.addColor(45, 0x93665CFF);
        matcher.addColor(48, 0x748074FF);
        matcher.addColor(49, 0x191525FF);
        matcher.addColor(56, 0x86969CFF);
        matcher.addColor(57, 0x7DE0DBFF);
        matcher.addColor(73, 0x8A7474FF);
        matcher.addColor(80, 0xF1FCFCFF);
        matcher.addColor(82, 0x9FA5B1FF);
        matcher.addColor(87, 0x7D4441FF);
        matcher.addColor(88, 0x584438FF);
        matcher.addColor(89, 0xA48861FF);
        matcher.addColor(98, 0x7E7E7EFF);
        matcher.addColor(98 + (1 << 0x10), 0x767B70FF);
        matcher.addColor(98 + (2 << 0x10), 0x7B7B7BFF);
        matcher.addColor(98 + (3 << 0x10), 0x7D7D7DFF);
        matcher.addColor(99, 0xCBAB79FF);
        matcher.addColor(99 + (11 << 0x10), 0x8E6B54FF);
        matcher.addColor(100, 0xB73E3DFF);
        matcher.addColor(121, 0xDEE1A7FF);
        matcher.addColor(129, 0x758A7AFF);
        matcher.addColor(133, 0x5ADE7DFF);
        matcher.addColor(137, 0xA98A81FF);
        matcher.addColor(152, 0xA91C09FF);
        matcher.addColor(153, 0x93756EFF);
        matcher.addColor(155, 0xEDEBE4FF);
        matcher.addColor(155 + (1 << 0x10), 0xE9E5DDFF);
        matcher.addColor(159, 0xD2B2A1FF);
        matcher.addColor(159 + (1 << 0x10), 0xA25426FF);
        matcher.addColor(159 + (2 << 0x10), 0x96586DFF);
        matcher.addColor(159 + (3 << 0x10), 0x716D8AFF);
        matcher.addColor(159 + (4 << 0x10), 0xBA8523FF);
        matcher.addColor(159 + (5 << 0x10), 0x687635FF);
        matcher.addColor(159 + (6 << 0x10), 0xA24E4FFF);
        matcher.addColor(159 + (7 << 0x10), 0x3A2A24FF);
        matcher.addColor(159 + (8 << 0x10), 0x876B61FF);
        matcher.addColor(159 + (9 << 0x10), 0x575B5BFF);
        matcher.addColor(159 + (10 << 0x10), 0x764656FF);
        matcher.addColor(159 + (11 << 0x10), 0x4A3C5BFF);
        matcher.addColor(159 + (12 << 0x10), 0x4D3324FF);
        matcher.addColor(159 + (13 << 0x10), 0x4C532AFF);
        matcher.addColor(159 + (14 << 0x10), 0x8F3D2FFF);
        matcher.addColor(159 + (15 << 0x10), 0x251710FF);
        matcher.addColor(165, 0x79C866FF);
        matcher.addColor(168, 0x71AD9BFF);
        matcher.addColor(168 + (1 << 0x10), 0x6CA796FF);
        matcher.addColor(168 + (2 << 0x10), 0x405D50FF);
        matcher.addColor(169, 0xC2D5CDFF);
        matcher.addColor(172, 0x975D43FF);
        matcher.addColor(173, 0x141414FF);
        matcher.addColor(174, 0xA5C2F5FF);
        matcher.addColor(179 + (2 << 0x10), 0xA7551EFF);
        matcher.addColor(201, 0xAA7EAAFF);
        matcher.addColor(206, 0xE5EBAEFF);
        matcher.addColor(210, 0x887CA9FF);
        matcher.addColor(211, 0x8C9D97FF);
        matcher.addColor(213, 0x9E4E1DFF);
        matcher.addColor(214, 0x770809FF);
        matcher.addColor(215, 0x480507FF);
        matcher.addColor(235, 0xD8DCD7FF);
        matcher.addColor(237, 0xD170BFFF);
        matcher.addColor(238, 0x81B4D4FF);
        matcher.addColor(239, 0xF0CB76FF);
        matcher.addColor(240, 0xAFC84EFF);
        matcher.addColor(241, 0xED9FB8FF);
        matcher.addColor(242, 0x5C6265FF);
        matcher.addColor(243, 0xA1ADAFFF);
        matcher.addColor(244, 0x4A8086FF);
        matcher.addColor(245, 0x7634A4FF);
        matcher.addColor(246, 0x324E9BFF);
        matcher.addColor(247, 0x8F6F5DFF);
        matcher.addColor(248, 0x7B925FFF);
        matcher.addColor(249, 0xB73F38FF);
        matcher.addColor(250, 0x5D2123FF);
        matcher.addColor(251, 0xCFD5D6FF);
        matcher.addColor(251 + (1 << 0x10), 0xE06101FF);
        matcher.addColor(251 + (2 << 0x10), 0xA9309FFF);
        matcher.addColor(251 + (3 << 0x10), 0x2489C7FF);
        matcher.addColor(251 + (4 << 0x10), 0xF1AF15FF);
        matcher.addColor(251 + (5 << 0x10), 0x5EA919FF);
        matcher.addColor(251 + (6 << 0x10), 0xD6658FFF);
        matcher.addColor(251 + (7 << 0x10), 0x373A3EFF);
        matcher.addColor(251 + (8 << 0x10), 0x7D7D73FF);
        matcher.addColor(251 + (9 << 0x10), 0x157788FF);
        matcher.addColor(251 + (10 << 0x10), 0x64209CFF);
        matcher.addColor(251 + (11 << 0x10), 0x2D2F8FFF);
        matcher.addColor(251 + (12 << 0x10), 0x603C20FF);
        matcher.addColor(251 + (13 << 0x10), 0x495B24FF);
        matcher.addColor(251 + (14 << 0x10), 0x8E2121FF);
        matcher.addColor(251 + (15 << 0x10), 0x090A0FFF);
        matcher.addColor(1027 + (8 << 0x10), 0x867E7BFF);
        matcher.addColor(1027 + (9 << 0x10), 0x7F7875FF);
        matcher.addColor(1027 + (10 << 0x10), 0x867E7AFF);
        matcher.addColor(1027 + (11 << 0x10), 0x857D79FF);
        matcher.addColor(1027 + (12 << 0x10), 0x89827EFF);
        matcher.addColor(1037, 0x414634FF);
        matcher.addColor(1041, 0x78A9FDFF);
        matcher.addColor(1081, 0x32200EFF);
        matcher.addColor(1082, 0xD9D9D4FF);
        matcher.addColor(1083, 0x5A471CFF);
        matcher.addColor(1084, 0x6C655BFF);
        matcher.addColor(1085, 0x362A18FF);
        matcher.addColor(1086, 0x6B5534FF);
    }

    inline ~MCPixelArt() override
    {
        if (pixelArtTaskId)
            blockPacketAPI.Stop(pixelArtTaskId);
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_PIXEL_ART_DESCRIPTION]);

        const bool isProcessing = pixelArtTaskId && blockPacketAPI.Exist(pixelArtTaskId);

        if (isProcessing){ GHUI::PushItemFlag(GHUIItemFlags_Disabled, true); GHUI::PushStyleVar(GHUIStyleVar_Alpha, GHUI::GetStyle().Alpha * 0.5f); };

        if (GHUI::Button("Update"))
        {
            textureList.clear();
            fileNames.clear();
            int i = 0;
            try
            {
                for (const auto &entry : std::filesystem::directory_iterator("OpenDiamond/pixel_art"))
                {
                    DEBUG_FUNCTION_LINE("MCPixelArt %s", entry.path().c_str());
                    textureList += {entry.path().c_str(), i};
                    fileNames.emplace_back(entry.path().filename().string());
                    i++;
                }
            }
            catch(const std::filesystem::filesystem_error &e)
            {
                
            }
            count = i;
        }

        if (fileNames.empty())
        {
            if (isProcessing) {GHUI::PopItemFlag(); GHUI::PopStyleVar();};
            return;
        };

        auto &name = fileNames[selectedTmp];

        GHUI::SameLine();
        if (GHUI::BeginCombo("select image", name.c_str()))
        {
            for (int i = 0; i < count; i++)
            {
                bool isSelected = (selectedTmp == i);

                if (GHUI::Selectable(fileNames[i].c_str(), isSelected))
                {
                    auto tex = textureList.getData(i);

                    imgX = tex->getWidth();
                    imgY = tex->getHeight();
                    imgPitch = tex->getPitch();
                    img = (unsigned int *) tex->getImage();
                    imgId = textureList.get(i);
                    selectedTmp = i;
                }
                if (isSelected)
                    GHUI::SetItemDefaultFocus();
            }
            GHUI::EndCombo();
        }

        if (imgId)
        {
            float scaleFactor = std::min(1.0f, static_cast<float>(400.0f) / std::max(imgX, imgY));

            GHUI::Image(imgId, GHVec2{float(imgX), float(imgY)} * scaleFactor);
        }

        if (isProcessing)
        {
            GHUI::PopItemFlag(); GHUI::PopStyleVar();
            if (GHUI::Button("Stop"))
            {
                blockPacketAPI.Stop(pixelArtTaskId);
            }
            GHUI::SameLine();
            GHUI::PushItemFlag(GHUIItemFlags_Disabled, true); GHUI::PushStyleVar(GHUIStyleVar_Alpha, GHUI::GetStyle().Alpha * 0.5f);
        }

        if (GHUI::Button(isWall ? "wall" : "flat"))
        {
            isWall = !isWall;
        }

        const char *directionNames[]{
                "North",
                "East",
                "South",
                "West"};

        GHUI::SameLine();
        if (GHUI::BeginCombo("direction", directionNames[direction]))
        {
            for (int i = 0; i < (int) std::size(directionNames); i++)
            {
                bool isSelected = (selectedTmp == i);

                if (GHUI::Selectable(directionNames[i], isSelected))
                {
                    direction = i;
                }
            }
            GHUI::EndCombo();
        }

        if (isProcessing){ GHUI::PopItemFlag(); GHUI::PopStyleVar(); };
    }

    inline void Main() override
    {
        if (pixelArtTaskId && !blockPacketAPI.Exist(pixelArtTaskId))
            pixelArtTaskId = 0;

        auto minecraft = mc::Minecraft::GetInstance();
        if (!minecraft || !minecraft->thePlayer)
        {
            if (pixelArtTaskId)
                blockPacketAPI.Stop(pixelArtTaskId);
            DisableActive();
            return;
        }

        if (IsActive() && !pixelArtTaskId && img)
        {
            auto me = minecraft->thePlayer;
            startpos = me->getBlockPos();
            if (isWall)
            {
                if (direction == MC_PIXEL_ART_NORTH || direction == MC_PIXEL_ART_SOUTH)
                {
                    startpos.x -= imgX / 2;
                    startpos.y -= 1;
                }
                if (direction == MC_PIXEL_ART_EAST || direction == MC_PIXEL_ART_WEST)
                {
                    startpos.z -= imgX / 2;
                    startpos.y -= 1;
                }
            }
            else
            {
                startpos.x -= imgX / 2;
                startpos.y -= 1;
                startpos.z -= imgY / 2;
            }

            const mc::BlockPos taskStartPos = startpos;
            const int taskImgX = imgX;
            const int taskImgY = imgY;
            const int taskImgPitch = imgPitch;
            const unsigned int *taskImg = img;
            const bool taskIsWall = isWall;
            const int taskDirection = direction;

            auto imageIndex = [taskImgX, taskImgY, taskImgPitch, taskIsWall, taskDirection](int x, int y) -> int {
                if (!taskIsWall)
                    return y * taskImgPitch + x;

                if (taskDirection == MC_PIXEL_ART_NORTH || taskDirection == MC_PIXEL_ART_EAST)
                    return (taskImgY - 1 - y) * taskImgPitch + x;

                return (taskImgY - 1 - y) * taskImgPitch + (taskImgX - 1 - x);
            };

            auto pixelFromPos = [taskStartPos, taskIsWall, taskDirection](const mc::BlockPos &pos, int &x, int &y) -> bool {
                if (taskIsWall)
                {
                    x = (taskDirection == MC_PIXEL_ART_NORTH || taskDirection == MC_PIXEL_ART_SOUTH)
                        ? pos.x - taskStartPos.x
                        : pos.z - taskStartPos.z;
                    y = pos.y - taskStartPos.y;
                    return true;
                }

                x = pos.x - taskStartPos.x;
                y = pos.z - taskStartPos.z;
                return true;
            };

            auto ifFunc = [this, taskImg, imageIndex, pixelFromPos](const mc::BlockPos &pos, std::mutex &) -> bool {
                int x = 0;
                int y = 0;
                pixelFromPos(pos, x, y);
                return matcher.findClosestColor(taskImg[imageIndex(x, y)]) != 0;
            };

            auto sendFunc = [this, taskImg, taskStartPos, taskIsWall, taskDirection, imageIndex, pixelFromPos](const mc::BlockPos &pos, std::mutex &) -> std::vector<mc::Packet*> {
                int x = 0;
                int y = 0;
                pixelFromPos(pos, x, y);
                int id = matcher.findClosestColor(taskImg[imageIndex(x, y)]);
                if (!id)
                    return {};

                mc_boost::shared_ptr<mc::ItemInstance> item(mc::ItemInstance::__ct(nullptr, mc::Item::byId((id << 0x10) >> 0x10), 1));
                item->setAuxValue(id >> 0x10);

                mc::BlockPos placePos(pos.x, pos.y, pos.z);
                mc::Packet *slotPacket = mc::ServerboundSetCreativeModeSlotPacket::__ct(nullptr, 45, item);
                mc::Packet *movePacket = taskIsWall
                    ? ((taskDirection == MC_PIXEL_ART_NORTH || taskDirection == MC_PIXEL_ART_SOUTH)
                        ? mc::ServerboundMovePlayerPosPacket::__ct(nullptr, taskStartPos.x + x, taskStartPos.y + y + 1.0, 0.0f, taskStartPos.z, true, true)
                        : mc::ServerboundMovePlayerPosPacket::__ct(nullptr, taskStartPos.x, taskStartPos.y + y + 1.0, 0.0f, taskStartPos.z + x, true, true))
                    : mc::ServerboundMovePlayerPosPacket::__ct(nullptr, taskStartPos.x + x, taskStartPos.y + 1.0, 0.0f, taskStartPos.z + y, true, true);
                mc::Packet *usePacket = mc::ServerboundUseItemOnPacket::__ct(nullptr, placePos, mc::Direction::DOWN, 1, 0, 0, 0);

                return {slotPacket, movePacket, usePacket};
            };

            mc::BlockPos minPos = taskIsWall
                ? ((taskDirection == MC_PIXEL_ART_NORTH || taskDirection == MC_PIXEL_ART_SOUTH)
                    ? mc::BlockPos(taskStartPos.x, taskStartPos.y, taskStartPos.z)
                    : mc::BlockPos(taskStartPos.x, taskStartPos.y, taskStartPos.z))
                : mc::BlockPos(taskStartPos.x, taskStartPos.y, taskStartPos.z);
            mc::BlockPos maxPos = taskIsWall
                ? ((taskDirection == MC_PIXEL_ART_NORTH || taskDirection == MC_PIXEL_ART_SOUTH)
                    ? mc::BlockPos(taskStartPos.x + taskImgX - 1, taskStartPos.y + taskImgY - 1, taskStartPos.z)
                    : mc::BlockPos(taskStartPos.x, taskStartPos.y + taskImgY - 1, taskStartPos.z + taskImgX - 1))
                : mc::BlockPos(taskStartPos.x + taskImgX - 1, taskStartPos.y, taskStartPos.z + taskImgY - 1);

            pixelArtTaskId = blockPacketAPI.Put(minPos, maxPos, ifFunc, sendFunc);
            blockPacketAPI.SetFastAlgorithm(pixelArtTaskId, false);
        }
        DisableActive();
    }
};
