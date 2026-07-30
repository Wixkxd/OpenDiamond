#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WETallGrassTool.h"

#include "../WorldEdit.h"
#include "../WEState.h"
#include "../utils/color.h"
#include "../utils/packet.h"
#include "../utils/building_data/BuildingData.h"
#include "../utils/rendering.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/container/Inventory.hpp>
#include <libs/mc/block/Block.hpp>
#include <libs/mc/item/Item.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundMovePlayerPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundPlayerActionPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundSetCreativeModeSlotPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundUseItemOnPacket.hpp>

#include <cmath>
#include <climits>


namespace we
{

WETallGrassTool::WETallGrassTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "TallGrass", 31)
{
    uniqueBlocks = {
        {31, -1}, {144, -1}, {6, -1}, {18, -1}, {161, -1}, {106, -1},
        {111}, {50}, {32}, {37, -1}, {38, -1}, {175, -1}, {390}, {39}, {40}, {78}, {102}, {20},
        {63}, {68}, {198, -1}, {139, -1}, {176, -1}, {171, -1}, {95, -1}, {160, -1},
        {271, -1}, {258}, {26, -1}, {145}, {120}, {132, -1}, {256}, {118}, {85}, {188},
        {189}, {190}, {192}, {192}, {113}, {101}, {165}, {52}, {54}, {130}, {146}, {66},
        {27}, {28}, {157, -1}, {65, -1}, {50, -1}, {251, -1}, {70}, {72}, {305}, {302},
        {304}, {301}, {303}, {69, -1}, {77, -1}, {143, -1}, {310, -1}, {307, -1},
        {309, -1}, {306, -1}, {308, -1}, {55}, {75, -1}, {76, -1}, {93, -1}, {131, -1},
        {151, 10}, {178, 0}, {154, -1}, {149, -1}, {148, -1}, {147, -1}, {279, -1},
        {116}, {117}, {46}, {79}, {174}, {273}, {80}, {169}, {96, -1}, {274, -1},
        {275, -1}, {276, -1}, {277, -1}, {278, -1}, {167, -1}, {107, -1}, {183, -1},
        {184, -1}, {185, -1}, {187, -1}, {186, -1}, {64, -1}, {71, -1}, {193, -1},
        {194, -1}, {195, -1}, {196, -1}, {197, -1}, {44, -1}, {182, -1}, {126, -1},
        {205, -1}, {312, -1}, {53, -1}, {134, -1}, {135, -1}, {136, -1}, {163, -1},
        {164, -1}, {67, -1}, {108, -1}, {109, -1}, {114, -1}, {128, -1}, {180, -1},
        {156, -1}, {203, -1}, {291, -1}, {292, -1}, {293, -1}, {138}, {89}, {8}, {9},
        {33, -1}, {29, -1}, {119}, {30}, {10}, {11}
    };
}

void WETallGrassTool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos)
{   
    struct GrassEntry
    {
        Vec3i pos;
        int newBlockId;
    };

    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;
    
    mc::ItemInstance *originalItem = me->inventory->offHand()->copy_not_shared();

    bool blockModified = false;

    const int radius = getState()->getRadius();

    BuildingData *buildingData = new BuildingData();
    std::vector<GrassEntry> grassEntries;
    Vec3i minPos(INT_MAX, INT_MAX, INT_MAX);
    Vec3i maxPos(INT_MIN, INT_MIN, INT_MIN);

    for (int i = -radius; i <= radius; i++)
    for (int j = -radius; j <= radius; j++)
    for (int k = -radius; k <= radius; k++)
    {
        int distance_squared = i * i + j * j + k * k;
        if (distance_squared >= radius * radius)
            continue;

        int x = pos.x + i;
        int y = pos.y + j;
        int z = pos.z + k;

        int blockId = level->getBlockId(x, y, z);
        int blockData = level->getBlockData(x, y, z);
        mc_boost::shared_ptr<mc::BlockEntity> blockEntity = level->getBlockEntity({x, y, z});
        int upperBlockId = level->getBlockId(x, y + 1, z);
        int upperBlockData = level->getBlockData(x, y + 1, z);

        if (std::find(uniqueBlocks.begin(), uniqueBlocks.end(), Block(upperBlockId, upperBlockData)) != uniqueBlocks.end())
            continue;

        if (blockId == 2 && upperBlockId != 0)
        {
            buildingData->push(new bd::Block({x, y, z}, blockId, blockData, blockEntity));
            grassEntries.push_back({{x, y, z}, 3});
        }
        else if (blockId == 3 && upperBlockId == 0)
        {
            buildingData->push(new bd::Block({x, y, z}, blockId, blockData, blockEntity));
            grassEntries.push_back({{x, y, z}, 2});
        }
        else continue;

        minPos.x = std::min(minPos.x, x);
        minPos.y = std::min(minPos.y, y);
        minPos.z = std::min(minPos.z, z);
        maxPos.x = std::max(maxPos.x, x);
        maxPos.y = std::max(maxPos.y, y);
        maxPos.z = std::max(maxPos.z, z);

        blockModified = true;
    }

    if (blockModified)
    {
        auto ifFunc = [grassEntries](const mc::BlockPos &blockPos, std::mutex &) -> bool {
            Vec3i pos(blockPos.x, blockPos.y, blockPos.z);
            for (const GrassEntry &entry : grassEntries)
                if (entry.pos == pos)
                    return true;
            return false;
        };

        auto sendFunc = [grassEntries](const mc::BlockPos &blockPos, std::mutex &) -> std::vector<mc::Packet*> {
            std::vector<mc::Packet*> packets;
            Vec3i pos(blockPos.x, blockPos.y, blockPos.z);
            mc::BlockPos p(blockPos.x, blockPos.y, blockPos.z);

            for (const GrassEntry &entry : grassEntries)
            {
                if (!(entry.pos == pos))
                    continue;

                mc_boost::shared_ptr<mc::ItemInstance> itemInstance(mc::ItemInstance::__ct(nullptr, mc::Item::byId(entry.newBlockId), 1));
                itemInstance->setAuxValue(0);

                packets.push_back(mc::ServerboundSetCreativeModeSlotPacket::__ct(nullptr, 45, itemInstance));
                packets.push_back(mc::ServerboundMovePlayerPosPacket::__ct(nullptr, pos.x, pos.y + 2, 0.0f, pos.z, true, true));
                packets.push_back(mc::ServerboundPlayerActionPacket::__ct(nullptr, mc::ServerboundPlayerActionPacket::Action::startDestroyBlock, blockPos, mc::Direction::UP, 0));
                packets.push_back(mc::ServerboundUseItemOnPacket::__ct(nullptr, p, mc::Direction::DOWN, 1, 0, 0, 0));
                return packets;
            }
            return packets;
        };

        worldEdit->Put({minPos.x, minPos.y, minPos.z}, {maxPos.x, maxPos.y, maxPos.z}, ifFunc, sendFunc);

        packet::movePlayerPos(listener, {me.get()});
        packet::setCreativeModeSlot(listener, originalItem, 45);

        getState()->getHistory()->push_back(buildingData);
    }
    else
        delete buildingData;
    
    delete originalItem;
}

void WETallGrassTool::onRender(mc::Entity *entity, float partialTicks)
{
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &me = mc::Minecraft::GetInstance()->thePlayer;
    if (!me)
        return;
    
    const Vec3i *pos = getLookAt(entity, partialTicks);
    if (!pos)
        return;
    
    const int radius = getState()->getRadius();
    Vec3 center(pos->x + 0.5, pos->y + 0.5, pos->z + 0.5);
    
    rendering::SetupStates();
    mc::GlStateManager::pushMatrix();
    rendering::AdjustPositionWithEntity(entity, partialTicks);

    rendering::Color color = rendering::Color::Green();
    color.a = 0.4f;
    
    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();
    rendering::shapes::drawWireframeSphere(builder, center, radius, 24, 16, color);
    rendering::shapes::drawAxis(builder, center, radius, true);
    rendering::shapes::drawAxisArrows(builder, center, radius, 0.3f);
    
    mc::GlStateManager::popMatrix();
    rendering::FinalizeStates();
    
    delete pos;
}

} // namespace we

#endif // MICRO_DIAMOND_ENABLED
