#include "MCXRay.h"

#include <libs/barista/instruction.h>
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/rendering/BlockRenderer.hpp>
#include <libs/mc/rendering/LevelRenderer.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <utils/kernel.hpp>

MCXRay::MCXRay(OpenD *opend)
    : OpenDToggleModule(opend, ("XRay"), OPEN_D_MESSAGE_RENDER_XRAY, OPEN_D_TEXTURE_NULL),
      mBlocks{
          {14, 0},  // Gold Ore
          {15, 0},  // Iron Ore
          {16, 0},  // Coal Ore
          {21, 0},  // Lapis Lazuli Ore
          {56, 0},  // Diamond Ore
          {73, 0},  // Redstone Ore
          {74, 0},  // Glowing Redstone Ore
          {129, 0}, // Emerald Ore
          {153, 0}, // Nether Quartz Ore
      }
{
}

void MCXRay::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();
}

void MCXRay::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);
}

void MCXRay::Main()
{
    using namespace barista;

    if (IsActive())
    {
        if (IsEnable())
        {
            kernel_write_value(0x031038A8, BLR().encode());      // GameRenderer::turnOnLightLayer(double)
            kernel_write_value(0x02FEC8AC, BLR().encode());      // BlockRenderer::getShadeBrightness(LevelSource *, BlockPos const &)
            kernel_write_value(0x020E79D0, BLR().encode());      // Block::shouldRenderFace(BlockState const *, LevelSource *, BlockPos const &, Direction const *)
            kernel_write_value(0x020E831C, LI(r3, 0).encode());  // Block::isSolidRender(BlockState const *)
        }
        else
        {
            kernel_write_value(0x031038A8, STWU(r1, {-32, r1}).encode());
            kernel_write_value(0x02FEC8AC, MFLR(r0).encode());
            kernel_write_value(0x020E79D0, MFLR(r0).encode());
            kernel_write_value(0x020E831C, LI(r3, 1).encode());
        }

        refreshLevelRenderer();
    }

    DisableActive();
}

void MCXRay::refreshLevelRenderer()
{
    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft || !minecraft->thePlayer || !minecraft->levelRenderer)
        return;

    minecraft->levelRenderer->allChanged();
}

//void MCXRay::BlockRenderer_tesselateInWorld_Hook_BeginCall()
//{
//    if (!IsEnable() || !mBlockRenderer || mSkipReal)
//        return;
//
//    mBlockRenderer->noCullling = true;
//}
//
//void MCXRay::BlockRenderer_tesselateInWorld_Hook_EndCall()
//{
//    if (!mBlockRenderer)
//        return;
//
//    mBlockRenderer->noCullling = false;
//}
//
//void MCXRay::BlockRenderer_tesselateInWorld_Hook_GetArg(
//    mc::BlockRenderer *this__,
//    const mc::BlockState *blockState,
//    const mc::BlockPos &blockPos,
//    const mc::BlockState *blockState2,
//    mc_boost::shared_ptr<mc::BlockEntity> blockEntity)
//{
//    mBlockRenderer = this__;
//    mSkipReal = false;
//
//    if (!IsEnable())
//        return;
//
//    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
//    if (!minecraft || !minecraft->thePlayer)
//        return;
//
//    mc::Level *level = minecraft->thePlayer->level;
//    if (!level)
//        return;
//
//    BlockInfo info{
//        level->getBlockId(blockPos.x, blockPos.y, blockPos.z),
//        level->getBlockData(blockPos.x, blockPos.y, blockPos.z),
//    };
//    mSkipReal = mBlocks.find(info) == mBlocks.end();
//}
//
//bool MCXRay::BlockRenderer_tesselateInWorld_Hook_SkipReal()
//{
//    return IsEnable() && mSkipReal;
//}
