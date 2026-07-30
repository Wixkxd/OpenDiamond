#pragma once

#include <filesystem>
#include <unordered_map>
#include <mutex>
#include <thread>

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <libs/ogt_vox.h>
#include <utils/ColorMatcher.h>
#include <utils/kernel.hpp>

#include <opend/infrastructure/input/ControllerInputDefined.h>

#include "../../../interfaces/module/OpenDModule.h"
#include "../../../texture/OpenDTextureList.h"
#include "../../MCBlockPacketAPI.h"
#include "../../MCHookEvent.h"

class OpenD;

class MC3DArt : public OpenDModule, public MCHookEvent
{
    enum IMC3DArtDirection
    {
        MC_3D_ART_NORTH,
        MC_3D_ART_EAST,
        MC_3D_ART_SOUTH,
        MC_3D_ART_WEST
    };

    struct TupleHash
    {
        template <typename T1, typename T2, typename T3>
        std::size_t operator()(const std::tuple<T1, T2, T3>& t) const
        {
            auto [x, y, z] = t;
            return std::hash<T1>{}(x) ^ (std::hash<T2>{}(y) << 1) ^ (std::hash<T3>{}(z) << 2);
        }
    };

    MCBlockPacketAPI &blockPacketAPI;

    std::vector<std::string> fileNames;
    uint64_t art3dHandle{0};

    int interval = 0;
    int count = 0;
    int selectedTmp = 0;
    std::unordered_map<std::tuple<int, int, int>, uint32_t, TupleHash, std::equal_to<std::tuple<int, int, int>>, MCAllocator<std::pair<const std::tuple<int, int, int>, uint32_t>>> voxs;
    int artSizeX = 0;
    int artSizeY = 0;
    int artSizeZ = 0;
    int direction = 0;
    bool isWall = false;

    ColorMatcher matcher;

    mc::BlockPos startpos;

    bool stopLocalPlayer_sendPosition = false;

    void LoadSelectedVoxModel() {
        if (fileNames.empty() || selectedTmp >= int(fileNames.size())) {
            return;
        }
    
        std::string filePath = "OpenDiamond/3d_art/" + fileNames[selectedTmp];
    
        // ファイルを開く
        std::ifstream file(filePath, std::ios::binary | std::ios::ate);
        if (!file) {
            DEBUG_FUNCTION_LINE("Failed to open file: %s", filePath.c_str());
            return;
        }
    
        // ファイルサイズを取得してバッファに読み込む
        std::streamsize size = file.tellg();
        file.seekg(0, std::ios::beg);
        std::vector<uint8_t> buffer(size);
        if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
            DEBUG_FUNCTION_LINE("Failed to open file: %s", filePath.c_str());
            return;
        }
    
        // .voxファイルを読み込む
        const ogt_vox_scene* scene = ogt_vox_read_scene_with_flags(buffer.data(), buffer.size(), k_read_scene_flags_groups);
        if (!scene) {
            DEBUG_FUNCTION_LINE("Failed to parse .vox file: %s", filePath.c_str());
            return;
        }
    
        voxs.clear(); // 既存のボクセルデータをクリア
        artSizeX = 0.0f;
        artSizeY = 0.0f;
        artSizeZ = 0.0f;
        int artMinSizeX = 0.0f;
        int artMinSizeY = 0.0f;
        int artMinSizeZ = 0.0f;
        DEBUG_FUNCTION_LINE("");

        for (uint32_t i = 0; i < scene->num_instances; i++) {
            const ogt_vox_instance& instance = scene->instances[i];
            const ogt_vox_transform& transform = instance.transform;
    
            int baseX = static_cast<int>(transform.m30);
            int baseZ = static_cast<int>(transform.m31);
            int baseY = static_cast<int>(transform.m32);

            artMinSizeX = std::min(artMinSizeX, baseX);
            artMinSizeZ = std::min(artMinSizeY, baseY);
            artMinSizeY = std::min(artMinSizeZ, baseZ);
        }
    
        // 各モデルのボクセル情報を取得
        for (uint32_t i = 0; i < scene->num_instances; i++) {
            const ogt_vox_instance& instance = scene->instances[i];
            const ogt_vox_model* model = scene->models[instance.model_index];
            const ogt_vox_transform& transform = instance.transform;
    
            int baseX = static_cast<int>(transform.m30);
            int baseY = static_cast<int>(transform.m31);
            int baseZ = static_cast<int>(transform.m32);
    
            for (int z = 0; z < int(model->size_z); z++) {
                for (int y = 0; y < int(model->size_y); y++) {
                    for (int x = 0; x < int(model->size_x); x++) {
                        int voxel_index = x + (y * model->size_x) + (z * model->size_x * model->size_y);
                        uint8_t color_index = model->voxel_data[voxel_index];
    
                        if (color_index != 0) {
                            voxs[{baseX + x + std::abs(artMinSizeX), baseZ + z + std::abs(artMinSizeZ), baseY + y + std::abs(artMinSizeY)}] = *(uint32_t*)&(scene->palette.color[color_index]);
                            artSizeX = std::max(artSizeX, baseX + x + std::abs(artMinSizeX));
                            artSizeZ = std::max(artSizeY, baseY + y + std::abs(artMinSizeY));
                            artSizeY = std::max(artSizeZ, baseZ + z + std::abs(artMinSizeZ));
                        }
                    }
                }
            }
        }

        DEBUG_FUNCTION_LINE("%d %d %d", artSizeX, artSizeY, artSizeZ);
    
        // シーンの破棄
        ogt_vox_destroy_scene(scene);
    }
public:
    inline MC3DArt(OpenD *opend)
        : OpenDModule(opend, ("3DArt"), OPEN_D_MESSAGE_WORLD_3D_ART, OPEN_D_TEXTURE_NULL)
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
        matcher.addColor(1083, 0x5A471CFF);
        matcher.addColor(1084, 0x6C655BFF);
        matcher.addColor(1085, 0x362A18FF);
        matcher.addColor(1086, 0x6B5534FF);
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_3D_ART_DESCRIPTION]);

        if (art3dHandle){ GHUI::PushItemFlag(GHUIItemFlags_Disabled, true); GHUI::PushStyleVar(GHUIStyleVar_Alpha, GHUI::GetStyle().Alpha * 0.5f); };

        if (GHUI::Button("Update"))
        {
            fileNames.clear();
            int i = 0;
            try
            {
                for (const auto &entry : std::filesystem::directory_iterator("OpenDiamond/3d_art"))
                {
                    DEBUG_FUNCTION_LINE("MC3DArt %s", entry.path().c_str());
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
            if (art3dHandle){GHUI::PopItemFlag(); GHUI::PopStyleVar();};
            return;
        };

        auto &name = fileNames[selectedTmp];

        GHUI::SameLine();
        if (GHUI::BeginCombo("select model", name.c_str()))
        {
            for (int i = 0; i < count; i++)
            {
                bool isSelected = (selectedTmp == i);

                if (GHUI::Selectable(fileNames[i].c_str(), isSelected))
                {
                    selectedTmp = i;
                    LoadSelectedVoxModel();
                }
                if (isSelected)
                    GHUI::SetItemDefaultFocus();
            }
            GHUI::EndCombo();
        }
        if (art3dHandle)
        {
            GHUI::PopItemFlag(); GHUI::PopStyleVar();
            if (GHUI::Button("Stop"))
            {
                blockPacketAPI.Stop(art3dHandle);
            }
            GHUI::SameLine();
            GHUI::PushItemFlag(GHUIItemFlags_Disabled, true); GHUI::PushStyleVar(GHUIStyleVar_Alpha, GHUI::GetStyle().Alpha * 0.5f);
        }
        GHUI::SliderInt("Interval", &interval, -100, 100);

        if (art3dHandle){ GHUI::PopItemFlag(); GHUI::PopStyleVar(); };
    }

    inline void Main() override
    {
        if (IsActive() && !art3dHandle && !voxs.empty())
        {
            mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
            if (!minecraft)
                return;
            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
            if (!me)
                return;
            
            startpos = mc::BlockPos(me->position.x - artSizeX / 2, me->position.y, me->position.z - artSizeZ / 2);

            DEBUG_FUNCTION_LINE("%d %d %d", startpos.x, startpos.y, startpos.z);
            DEBUG_FUNCTION_LINE("%d %d %d", startpos.x + artSizeX, startpos.y + artSizeY, startpos.z + artSizeZ);

            art3dHandle = blockPacketAPI.Put(startpos, mc::BlockPos(startpos.x + artSizeX, startpos.y + artSizeY, startpos.z + artSizeZ), 
                [this](const mc::BlockPos &pos, std::mutex &)
                {
                    return voxs.find({pos.x - startpos.x, pos.y - startpos.y, pos.z - startpos.z}) != voxs.end();
                }, 
                [this](const mc::BlockPos &pos_, std::mutex &)
                {
                    std::vector<mc::Packet*> result;

                    mc::BlockPos pos(pos_.x - startpos.x, pos_.y - startpos.y, pos_.z - startpos.z);
                    mc::BlockPos sendPos = pos_;

                    if(!voxs.count({pos.x, pos.y, pos.z})) return result;

                    auto color = voxs[{pos.x, pos.y, pos.z}];

                    int id = matcher.findClosestColor(color);

                    if(!id) return result;

                    mc_boost::shared_ptr<mc::ItemInstance> item(mc::ItemInstance::__ct(nullptr, mc::Item::byId((id << 0x10) >> 0x10), 1));

                    item->setAuxValue(id >> 0x10);

                    result.emplace_back(mc::ServerboundSetCreativeModeSlotPacket::__ct(nullptr, 45, item));
                    result.emplace_back(mc::ServerboundUseItemOnPacket::__ct(nullptr, sendPos, mc::Direction::DOWN, 1, 0, 0, 0));

                    item->__dt();
                    
                    return result;
                }
            );
        }
        if(art3dHandle)
        {
            if(blockPacketAPI.Exist(art3dHandle))
            {
                blockPacketAPI.SetInterval(art3dHandle, interval * 1000);
            }
            else art3dHandle = 0;
        }
        DisableActive();
    }

    inline bool LocalPlayer_sendPosition_Hook_SkipReal() override
    {
        return stopLocalPlayer_sendPosition;
    }
};
