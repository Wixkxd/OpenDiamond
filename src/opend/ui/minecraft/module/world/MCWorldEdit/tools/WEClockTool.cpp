#include "WEClockTool.h"

#include "../WorldEdit.h"
#include "../WEState.h"
#include "../utils/building_data/BuildingData.h"
#include "../utils/packet.h"
#include "../utils/constants.h"

#include <libs/mc/container/Inventory.hpp>
#include <libs/mc/block/Block.hpp>
#include <libs/mc/item/Item.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundMovePlayerPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundPlayerActionPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundSetCreativeModeSlotPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundUseItemOnPacket.hpp>

#include <opend/ui/ghui/ghui.h>

#include <math.h>
#include <locale>
#include <climits>

namespace we
{

WEClockTool::WEClockTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "Clock", 347)
{
}

void WEClockTool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me)
{
    struct RestoreEntry
    {
        Vec3i pos;
        Vec3i standingPos;
        bd::Direction direction;
        int blockId;
        int blockData;
        int clickCount;
    };

    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;

    WEHistory *history = getState()->getHistory();
    if (history->empty())
        return;
    
    BuildingData *buildingData = history->back();

    mc::ItemInstance *originItem = me->inventory->offHand()->copy_not_shared();

    unordered_set<Vec3i> processedPositions; // TODO: なぜか重複するのでこれが必要 いつかなおす
    std::vector<RestoreEntry> restoreEntries;
    Vec3i minPos(INT_MAX, INT_MAX, INT_MAX);
    Vec3i maxPos(INT_MIN, INT_MIN, INT_MIN);

    for (bd::Block *block : *buildingData)
    {
        Vec3i pos = block->getPos();

        if (!block->isPlaceable())
            continue;

        if (processedPositions.find(pos) != processedPositions.end())
            continue;
        
        processedPositions.insert(pos);

        int blockId = block->fixBlockId();

        mc::Block *mc_block = mc::Block::byId(blockId);

        mc::Item *item;
        if (!mc_block)
            item = mc::Item::byId(blockId);
        else
            item = mc::Item::byBlock(mc_block);
        
        if (!item)
            continue;

        restoreEntries.push_back({
            pos,
            block->getStandingPos(),
            block->getDirection(),
            blockId,
            block->getBlockData(),
            block->getClickCount()
        });

        minPos.x = std::min(minPos.x, pos.x);
        minPos.y = std::min(minPos.y, pos.y);
        minPos.z = std::min(minPos.z, pos.z);
        maxPos.x = std::max(maxPos.x, pos.x);
        maxPos.y = std::max(maxPos.y, pos.y);
        maxPos.z = std::max(maxPos.z, pos.z);
    }

    if (!restoreEntries.empty())
    {
        auto ifFunc = [restoreEntries](const mc::BlockPos &blockPos, std::mutex &) -> bool {
            Vec3i pos(blockPos.x, blockPos.y, blockPos.z);
            for (const RestoreEntry &entry : restoreEntries)
                if (entry.pos == pos)
                    return true;
            return false;
        };

        auto sendFunc = [restoreEntries, level](const mc::BlockPos &blockPos, std::mutex &mtx) -> std::vector<mc::Packet*> {
            std::vector<mc::Packet*> packets;
            Vec3i pos(blockPos.x, blockPos.y, blockPos.z);
            mc::BlockPos p(blockPos.x, blockPos.y, blockPos.z);

            for (const RestoreEntry &entry : restoreEntries)
            {
                if (!(entry.pos == pos))
                    continue;

                if (entry.blockId == 0)
                {
                    packets.push_back(mc::ServerboundMovePlayerPosPacket::__ct(nullptr, pos.x, pos.y, 0.0f, pos.z, true, true));
                    packets.push_back(mc::ServerboundPlayerActionPacket::__ct(nullptr, mc::ServerboundPlayerActionPacket::Action::startDestroyBlock, blockPos, mc::Direction::UP, 0));
                    return packets;
                }

                packets.push_back(mc::ServerboundMovePlayerPosPacket::__ct(nullptr, entry.standingPos.x, entry.standingPos.y, 0.0f, entry.standingPos.z, true, true));

                mtx.unlock();
                bool replaceExistingBlock = level->getBlockId(pos.x, pos.y, pos.z) != 0;
                mtx.lock();
                if (replaceExistingBlock)
                    packets.push_back(mc::ServerboundPlayerActionPacket::__ct(nullptr, mc::ServerboundPlayerActionPacket::Action::startDestroyBlock, blockPos, mc::Direction::UP, 0));

                mc::Block *mc_block = mc::Block::byId(entry.blockId);
                mc::Item *item = mc_block ? mc::Item::byBlock(mc_block) : mc::Item::byId(entry.blockId);
                if (!item)
                    return packets;

                mc_boost::shared_ptr<mc::ItemInstance> itemInstance(mc::ItemInstance::__ct(nullptr, item, 1));
                itemInstance->setAuxValue(entry.blockData);
                packets.push_back(mc::ServerboundSetCreativeModeSlotPacket::__ct(nullptr, 45, itemInstance));

                const mc::Direction *mcdir = mc::Direction::DOWN;
                int yaw = 0, pitch = 0;

                if      (entry.direction & bd::Direction::UP)   pitch = -90, mcdir = mc::Direction::DOWN;
                else if (entry.direction & bd::Direction::DOWN) pitch = 90,  mcdir = mc::Direction::UP;

                if      (entry.direction & bd::Direction::EAST)  { yaw = 270; if (entry.direction & bd::Direction::APPLY_FACING) mcdir = mc::Direction::EAST; }
                else if (entry.direction & bd::Direction::WEST)  { yaw = 90;  if (entry.direction & bd::Direction::APPLY_FACING) mcdir = mc::Direction::WEST; }
                else if (entry.direction & bd::Direction::SOUTH) { yaw = 0;   if (entry.direction & bd::Direction::APPLY_FACING) mcdir = mc::Direction::SOUTH; }
                else if (entry.direction & bd::Direction::NORTH) { yaw = 180; if (entry.direction & bd::Direction::APPLY_FACING) mcdir = mc::Direction::NORTH; }

                for (int i = 0; i < entry.clickCount; i++)
                {
                    packets.push_back(mc::ServerboundMovePlayerRotPacket::__ct(nullptr, yaw, pitch, true, 0));
                    packets.push_back(mc::ServerboundUseItemOnPacket::__ct(nullptr, p, mcdir, 1, 0, 0, 0));
                }
                return packets;
            }
            return packets;
        };

        worldEdit->Put({minPos.x, minPos.y, minPos.z}, {maxPos.x, maxPos.y, maxPos.z}, ifFunc, sendFunc);
    }

    buildingData->clear();

    packet::setCreativeModeSlot(listener, originItem, 45);
    delete originItem;

    history->pop_back();
}

std::string WEClockTool::formatWithCommas(size_t num)
{
    std::string s = std::to_string(num);
    for (int i = s.length() - 3; i > 0; i -= 3)
        s.insert(i, ",");
    return s;
}

void WEClockTool::onUpdate()
{
#if OPEND_EDITION == OPEND_EDITION_DEV
    GHDrawList *drawList = GHUI::GetBackgroundDrawList();

    float originFontSize = drawList->_Data->FontSize;
    drawList->_Data->FontSize *= 1.2f;
    // drawList->AddText({0.0f, 0.0f}, 0xFFFFFFFF, std::format("Remaining size: {:,}/{:,}", getState()->getHistory()->sum_size(), HISTORY_MAX_SIZE).c_str());
    // drawList->AddText({0.0f, 0.0f}, 0xFFFFFFFF, ("Remaining size: " + formatWithCommas(getState()->getHistory()->sum_size()) + "/" + formatWithCommas(HISTORY_MAX_SIZE)).c_str());
    drawList->AddText({0.0f, 0.0f}, 0xFFFFFFFF, ("History size: " + formatWithCommas(getState()->getHistory()->size()) + "\n" + "Sum size: " + formatWithCommas(getState()->getHistory()->sum_size()) + "/" + formatWithCommas(HISTORY_MAX_SIZE)).c_str());
    drawList->_Data->FontSize = originFontSize;
#endif
}

void WEClockTool::onRender(mc::Entity *entity, float partialTicks)
{
}

} // namespace we
