#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WEDiamondAxeTool.h"

#include "../WorldEdit.h"
#include "../WEState.h"
#include "../utils/building_data/BuildingData.h"
#include "../utils/packet.h"
#include "../utils/rendering.h"
#include "../utils/constants.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/container/Inventory.hpp>
#include <libs/mc/block/Block.hpp>
#include <libs/mc/item/Item.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundMovePlayerPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundPlayerActionPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundSetCreativeModeSlotPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundUseItemOnPacket.hpp>

#include <opend/ui/ghui/ghui.h>
#include <opend/ui/OpenDMainUI.h>

#include <math.h>
#include <locale>
#include <climits>

namespace we
{

WEDiamondAxeTool::WEDiamondAxeTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "DiamondAxe", 279)
    , clipboard(std::make_unique<bd::BuildingData>())
{
}

void WEDiamondAxeTool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me)
{
}

void WEDiamondAxeTool::onUpdate()
{
    if (!clipboard)
        return;

    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return;
    
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;
    
    mc::Level *level = me->level;
    if (!level)
        return;
    
    if (opend->getMainUI()->IsShowMainMenu() || operation_prohibited)
        return;
    
    GHVec2 formPadding = GHUI::GetStyle().FormPadding;
    GHVec2 framePadding = GHUI::GetStyle().FramePadding;

    float frameHeight = GHUI::GetFrameHeight();
    int buttonCount = 3;

    float formWidth = 200.0f;
    float formHeight = formPadding.y * 2 + frameHeight * buttonCount + framePadding.y * buttonCount;

    GHUI::SetNextFormSize({formWidth, formHeight}, GHUICond_Always);
    GHUI::SetNextFormPos(
        {formPadding.x, GHUI::GetIO().DisplaySize.y - formHeight - formPadding.y},
        GHUICond_Always
    );

    GHUI::PushStyleColor(GHUICol_FormBg, {0.0f, 0.0f, 0.0f, 0.8f});
    GHUI::PushStyleColor(GHUICol_Button, {0.0f, 0.0f, 0.0f, 0.0f});
    GHUI::Begin("COPY_AND_PASTE_FORM", nullptr, 
        GHUIFormFlags_NoTitleBar | 
        GHUIFormFlags_NoNav | 
        GHUIFormFlags_NoNavFocus | 
        GHUIFormFlags_NoNavInputs
    );

    if (GHUI::Button("Copy", {-FLT_MIN, 0.0f}))
    {
        clipboard->clear();

        WERange *range = getState()->getRange();
        if (!range || !range->isRangeSet())
            return;

        Vec3i minPos = range->getMinPos();
        mc::BlockPos playerPos = me->getBlockPos();
        Vec3i basePos(playerPos.x, playerPos.y, playerPos.z);

        Vec3i maxPos = range->getMaxPos();

        for (int x = minPos.x; x <= maxPos.x; x++)
        for (int y = minPos.y; y <= maxPos.y; y++)
        for (int z = minPos.z; z <= maxPos.z; z++)
        {
            Vec3i worldPos(x, y, z);

            Vec3i relativePos = worldPos - basePos;

            int blockId = level->getBlockId(x, y, z);
            if (blockId == 0)
                continue;

            int blockData = level->getBlockData(x, y, z);
            mc_boost::shared_ptr<mc::BlockEntity> blockEntity = level->getBlockEntity({x, y, z});

            clipboard->push(new bd::Block(relativePos, blockId, blockData, blockEntity.get()));
        }

        GHUI::SetHoveredID(0);
    }

    if (GHUI::Button("Paste", {-FLT_MIN, 0.0f}))
    {
        struct PasteEntry
        {
            Vec3i pos;
            Vec3i standingPos;
            bd::Direction direction;
            int blockId;
            int blockData;
            int clickCount;
        };

        mc::ClientPacketListener *listener = me->packetListener;
        if (!listener)
            return;

        mc::BlockPos bpos = me->getBlockPos();
        Vec3i pasteOrigin(bpos.x, bpos.y, bpos.z);

        mc::ItemInstance* originItem = me->inventory->offHand()->copy_not_shared();
        std::vector<PasteEntry> pasteEntries;
        Vec3i minPos(INT_MAX, INT_MAX, INT_MAX);
        Vec3i maxPos(INT_MIN, INT_MIN, INT_MIN);

        for (bd::Block* block : *clipboard)
        {
            Vec3i pos = block->getPos() + pasteOrigin;

            int blockId = block->fixBlockId();
            mc::Block* mc_block = mc::Block::byId(blockId);

            mc::Item* item;
            if (!mc_block)
                item = mc::Item::byId(blockId);
            else
                item = mc::Item::byBlock(mc_block);

            if (!item)
                continue;

            pasteEntries.push_back({
                pos,
                block->getStandingPos() + pasteOrigin,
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

        if (!pasteEntries.empty())
        {
            auto ifFunc = [pasteEntries](const mc::BlockPos &blockPos, std::mutex &) -> bool {
                Vec3i pos(blockPos.x, blockPos.y, blockPos.z);
                for (const PasteEntry &entry : pasteEntries)
                    if (entry.pos == pos)
                        return true;
                return false;
            };

            auto sendFunc = [pasteEntries, level](const mc::BlockPos &blockPos, std::mutex &mtx) -> std::vector<mc::Packet*> {
                std::vector<mc::Packet*> packets;
                Vec3i pos(blockPos.x, blockPos.y, blockPos.z);
                mc::BlockPos p(blockPos.x, blockPos.y, blockPos.z);

                for (const PasteEntry &entry : pasteEntries)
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
        
        packet::setCreativeModeSlot(listener, originItem, 45);
        delete originItem;
    }
    
    if (GHUI::Button("Rotate 90°", {-FLT_MIN, 0.0f}))
    {
        mc::BlockPos playerPos = me->getBlockPos();
        Vec3i center(playerPos.x, playerPos.y, playerPos.z);

        if (!clipboard->empty())
            clipboard->rotate(90.0f);
    }

    GHUI::End();
    GHUI::PopStyleColor(2);
}


void WEDiamondAxeTool::onRender(mc::Entity *entity, float partialTicks)
{
    if (!clipboard || clipboard->empty())
        return;

    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return;
    
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;
    
    mc::BlockPos bpos = me->getBlockPos();
    Vec3i pasteOrigin(bpos.x, bpos.y, bpos.z);

    Vec3i minPos = clipboard->getMinPos() + pasteOrigin;
    Vec3i maxPos = clipboard->getMaxPos() + pasteOrigin + Vec3i(1,1,1);

    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

    mc::GlStateManager::pushMatrix();
    rendering::SetupStates();
    mc::GlStateManager::disableDepthTest();

    rendering::AdjustPositionWithEntity(entity, partialTicks);

    mc::GlStateManager::translatef(minPos.x, minPos.y, minPos.z);
    mc::GlStateManager::scalef(maxPos.x - minPos.x, maxPos.y - minPos.y, maxPos.z - minPos.z);

    builder->begin(mc::BufferBuilder::DrawMode::LINES);

    mc::GlStateManager::color4f(0.0f, 1.0f, 0.0f, 1.0f);

    rendering::vertex::cubeForLines(builder);
    builder->end();

    mc::GlStateManager::enableDepthTest();
    rendering::FinalizeStates();
    mc::GlStateManager::popMatrix();
}

} // namespace we

#endif // MICRO_DIAMOND_ENABLED
