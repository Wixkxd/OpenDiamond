#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WEBuildersWandTool.h"

#include "../WorldEdit.h"
#include "../WEState.h"
#include "../utils/allocator.h"
#include "../utils/packet.h"
#include "../utils/rendering.h"

#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/util/GameSettings.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/util/HitResult.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundUseItemOnPacket.hpp>

#include <cmath>
#include <math.h>

namespace we
{

// TODO: リメイク
WEBuildersWandTool::WEBuildersWandTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "BuildersWand", 369)
{
}

void WEBuildersWandTool::searchVein(const Vec3i &centerPos, const Vec3i &pos, mc::Level *level, vector<Vec3i> &vein, const Vec3i &dirVec, unsigned int radius, unsigned int maxVeinSize)
{
    if (std::find(vein.begin(), vein.end(), pos) != vein.end())
        return;
    
    double distance = sqrt(pow(centerPos.x - pos.x, 2) + 
                      pow(centerPos.y - pos.y, 2) + 
                      pow(centerPos.z - pos.z, 2));
    if (distance >= radius)
        return;
    
    if (vein.size() >= maxVeinSize)
        return;

    int centerBlockId = level->getBlockId(centerPos.x, centerPos.y, centerPos.z);
    int centerBlockData = level->getBlockData(centerPos.x, centerPos.y, centerPos.z);
    
    if (level->getBlockId(pos.x, pos.y, pos.z) != centerBlockId || level->getBlockData(pos.x, pos.y, pos.z) != centerBlockData)
        return;

    vein.push_back(pos);

    vector<Vec3i> directions = {
        Vec3i(1, 0, 0), Vec3i(-1, 0, 0),
        Vec3i(0, 1, 0), Vec3i(0, -1, 0),
        Vec3i(0, 0, 1), Vec3i(0, 0, -1)
    };

    for (const Vec3i &dir : directions) {
        Vec3i nextPos = pos + dir;
        
        if (dir == dirVec || dir == -dirVec)
            continue;

        searchVein(centerPos, nextPos, level, vein, dirVec, radius, maxVeinSize);
    }
}

void WEBuildersWandTool::onUse()
{
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &me = mc::Minecraft::GetInstance()->thePlayer;
    if (!me)
        return;
    
    mc::Level *level = me->level;
    if (!level)
        return;

    mc::HitResult *hitResult = mc::Minecraft::GetInstance()->hitResult;
    if (!hitResult || hitResult->typeOfHit != mc::HitResult::Type::BLOCK) 
        return;
    
    mc::Direction *direction = hitResult->direction;
    if (!direction)
        return;
    
    Vec3i dirVec(direction->x, direction->y, direction->z);
    Vec3i pos = hitResult->blockPos;

    vector<Vec3i> vein;
    searchVein(pos, pos, level, vein, dirVec, getState()->getRadius());

    auto ifFunc = [level, vein, dirVec](const mc::BlockPos &blockPos, std::mutex &mtx) -> bool {
        Vec3i pos(blockPos.x - dirVec.x, blockPos.y - dirVec.y, blockPos.z - dirVec.z);

        if (std::find(vein.begin(), vein.end(), pos) == vein.end())
            return false;

        mtx.unlock();
        bool result = level->getBlockId(blockPos.x, blockPos.y, blockPos.z) == 0;
        mtx.lock();
        return result;
    };

    auto sendFunc = [](const mc::BlockPos &blockPos, std::mutex &) -> std::vector<mc::Packet*> {
        mc::BlockPos p(blockPos.x, blockPos.y, blockPos.z);
        return std::vector<mc::Packet*>{
            mc::ServerboundUseItemOnPacket::__ct(nullptr, p, mc::Direction::DOWN, 0, 0, 0, 0)
        };
    };

    worldEdit->Put(
        {pos.x + dirVec.x - getState()->getRadius(), pos.y + dirVec.y - getState()->getRadius(), pos.z + dirVec.z - getState()->getRadius()},
        {pos.x + dirVec.x + getState()->getRadius(), pos.y + dirVec.y + getState()->getRadius(), pos.z + dirVec.z + getState()->getRadius()},
        ifFunc, sendFunc);
}

void WEBuildersWandTool::onRender(mc::Entity *entity, float partialTicks)
{
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &me = mc::Minecraft::GetInstance()->thePlayer;
    if (!me)
        return;
    
    mc::Level *level = me->level;
    if (!level)
        return;

    mc::HitResult *hitResult = mc::Minecraft::GetInstance()->hitResult;
    if (!hitResult || hitResult->typeOfHit != mc::HitResult::Type::BLOCK) 
        return;
    
    mc::Direction *direction = hitResult->direction;
    if (!direction)
        return;
    
    Vec3i dirVec(direction->x, direction->y, direction->z);
    Vec3i pos = hitResult->blockPos;

    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

    mc::GlStateManager::pushMatrix();
    rendering::SetupStates();
    mc::GlStateManager::disableDepthTest();
    rendering::AdjustPositionWithEntity(entity, partialTicks);

    vector<Vec3i> vein;
    searchVein(pos, pos, level, vein, dirVec, getState()->getRadius());

    mc::GlStateManager::color4f(0.0f, 1.0f, 0.0f, 1.0f);

    for (const Vec3i &blockPos : vein)
    {
        Vec3i highlightPos = blockPos + dirVec;
        
        if (level->getBlockId(highlightPos.x, highlightPos.y, highlightPos.z) != 0)
            continue;
        
        mc::GlStateManager::pushMatrix();
        mc::GlStateManager::translatef(highlightPos.x, highlightPos.y, highlightPos.z);
        
        builder->begin(mc::BufferBuilder::DrawMode::LINES);
        rendering::vertex::cubeForLines(builder);
        builder->end();
        
        mc::GlStateManager::popMatrix();
    }

    mc::GlStateManager::enableDepthTest();
    rendering::FinalizeStates();
    mc::GlStateManager::popMatrix();
}

void WEBuildersWandTool::LocalPlayer_handleMouseClick_Hook_BeginCall()
{
    if (!worldEdit->IsEnable())
        return;
    
    if (mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_USE) && hasTool())
        onUse();
}

bool WEBuildersWandTool::LocalPlayer_handleMouseClick_Hook_SkipReal()
{
    if (!worldEdit->IsEnable())
        return false;
    
    return mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_USE) && hasTool();
}

} // namespace we

#endif // MICRO_DIAMOND_ENABLED
