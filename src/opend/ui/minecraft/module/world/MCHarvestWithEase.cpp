#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCHarvestWithEase.h"

#include <libs/mc/block/Blocks.hpp>
#include <libs/mc/block/CropBlock.hpp>
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/container/Inventory.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/ghs/Signature.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/item/Items.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundPlayerActionPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundSetCarriedItemPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundUseItemOnPacket.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/util/Direction.hpp>
#include <libs/mc/util/GameSettings.hpp>
#include <libs/mc/util/HitResult.hpp>
#include <opend/ui/OpenD.h>

MCHarvestWithEase::MCHarvestWithEase(OpenD *opend)
    : OpenDToggleModule(opend, ("HarvestWithEase"), OPEN_D_MESSAGE_WORLD_HARVEST_WITH_EASE, OPEN_D_TEXTURE_NULL),
        crops({
            {mc::Blocks::WHEAT,     mc::Items::WHEAT_SEEDS},
            {mc::Blocks::CARROTS,   mc::Items::CARROT},
            {mc::Blocks::POTATOES,  mc::Items::POTATO},
            {mc::Blocks::BEETROOTS, mc::Items::BEETROOT_SEEDS}
        })
{
}

void MCHarvestWithEase::Update()
{
    if (!IsEnable())
        return;
    
    if (!mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_USE))
        return;

    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return;

    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;
    
    mc::HitResult *hitResult = minecraft->hitResult;
    if (!hitResult || hitResult->typeOfHit != mc::HitResult::Type::BLOCK)
        return;
    
    mc::Level *level = me->level;
    if (!level)
        return;

    const mc::BlockPos &pos = hitResult->blockPos;
    mc::Block *block = level->getBlock(pos);
    int blockData = level->getBlockData(pos);
    mc::BlockState *blockState = block->invoke_getBlockState(blockData);

    if (block->getVTable()->type_signature->IsDerivedFrom("CropBlock"))
    {
        if (!reinterpret_cast<mc::CropBlock*>(block)->isMaxAge(blockState))
            return;
    }

    mc::Item *targetSeed = nullptr;
    for (const auto &crop : crops)
    {
        if (crop.crop == block)
        {
            targetSeed = crop.seed;
            break;
        }
    }
    if (!targetSeed)
        return;

    int seedsSlot = -1;
    if (me->inventory->offHand()->getItem() == targetSeed)
    {
        seedsSlot = 9;
    }
    else
    {
        for (int slot = 0; slot <= 8; slot++)
        {
            mc_boost::shared_ptr<mc::ItemInstance> item = me->inventory->getItem(slot);
            
            if (item->getItem() == targetSeed)
            {
                seedsSlot = slot;
                break;
            }
        }
    }
    if (seedsSlot == -1)
        return;
    
    level->destroyBlock(pos, false);
        
    mc::BlockPos belowPos(pos.x, pos.y - 1, pos.z);

    std::vector<mc_boost::shared_ptr<mc::Packet>> packets = {
        mc_boost::shared_ptr<mc::Packet>(mc::ServerboundPlayerActionPacket::__ct(nullptr, mc::ServerboundPlayerActionPacket::Action::startDestroyBlock, pos, mc::Direction::DOWN, 0)),
        mc_boost::shared_ptr<mc::Packet>(mc::ServerboundPlayerActionPacket::__ct(nullptr, mc::ServerboundPlayerActionPacket::Action::continueDestroyBlock, pos, mc::Direction::DOWN, 0)),
    };
    if (seedsSlot < 9) packets.push_back(mc::ServerboundSetCarriedItemPacket::__ct(nullptr, seedsSlot));
    packets.push_back(mc::ServerboundUseItemOnPacket::__ct(nullptr, belowPos, mc::Direction::UP, seedsSlot == 9, 0, 0, 0));
    if (seedsSlot < 9) packets.push_back(mc::ServerboundSetCarriedItemPacket::__ct(nullptr, me->inventory->currentItem));

    for (mc_boost::shared_ptr<mc::Packet> packet : packets)
    {
        listener->send(packet);
        packet->deletePacket();
    }
}

bool MCHarvestWithEase::IsFastUseModuleEnabled() const
{
    const char *moduleName = ("FastUse");
    
    return opend->getToggleModule().count(moduleName) &&
           opend->getToggleModule().at(moduleName)->IsEnable();
}

void MCHarvestWithEase::Main()
{
    if (IsFastUseModuleEnabled())
        Update();
}

void MCHarvestWithEase::LocalPlayer_handleMouseClick_Hook_BeginCall()
{
    if (!IsFastUseModuleEnabled())
        Update();
}

#endif // MICRO_DIAMOND_ENABLED