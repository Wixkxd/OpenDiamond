#include "BuildingData.h"

#include <libs/mc/util/BlockPos.hpp>

#include <cmath>

namespace we::bd
{

BuildingData::BuildingData()
{
}

BuildingData::~BuildingData()
{
    while (!empty())
        pop_back();
}

void BuildingData::push(Block *block)
{
    if (!block->isCopyable())
    {
        delete block;
        return;
    }

    blocks.push_back(block);
}

void BuildingData::push(mc::Level *level, const Vec3i &pos)
{
    int blockId = level->getBlockId(pos.x, pos.y, pos.z);
    int blockData = level->getBlockData(pos.x, pos.y, pos.z);

    mc_boost::shared_ptr<mc::BlockEntity> blockEntity = level->getBlockEntity({pos.x, pos.y, pos.z});

    push(new Block(pos, blockId, blockData, blockEntity.get()));
}

void BuildingData::push(Block *block, const Vec3i &offset)
{
    posOffset = offset;
    block->setPos(block->getPos() + offset);
    push(block);
}

void BuildingData::push(mc::Level *level, const Vec3i &pos, const Vec3i &offset)
{
    posOffset = offset;
    push(level, pos + offset);
}

Block *BuildingData::back()
{
    return blocks.back();
}

void BuildingData::pop_back()
{
    if (!blocks.empty())
    {
        delete back();
        blocks.pop_back();
    }
}

Vec3i BuildingData::getMinPos()
{
    if (blocks.empty())
        return Vec3i(0, 0, 0);
    
    Vec3i minPos = blocks[0]->getPos();
    
    for (Block* block : blocks)
    {
        const Vec3i &pos = block->getPos();

        minPos.x = std::min(minPos.x, pos.x);
        minPos.y = std::min(minPos.y, pos.y);
        minPos.z = std::min(minPos.z, pos.z);
    }
    
    return minPos;
}

Vec3i BuildingData::getMaxPos()
{
    if (blocks.empty())
        return Vec3i(0, 0, 0);
    
    Vec3i maxPos = blocks[0]->getPos();
    
    for (Block* block : blocks)
    {
        const Vec3i &pos = block->getPos();
        
        maxPos.x = std::max(maxPos.x, pos.x);
        maxPos.y = std::max(maxPos.y, pos.y);
        maxPos.z = std::max(maxPos.z, pos.z);
    }
    
    return maxPos;
}

Block *BuildingData::getBlock(const Vec3i &pos)
{
    for (Block *block : blocks)
    if (block->getPos() == pos)
        return block;

    return nullptr;
}

Block *BuildingData::getBlock(const mc::BlockPos &pos)
{
    for (Block *block : blocks)
    if (block->getPos() == pos)
        return block;

    return nullptr;
}

void BuildingData::rotate(float angleDegrees)
{
    float angleRad = angleDegrees * (M_PI / 180.0f);
    float cosA = std::cos(angleRad);
    float sinA = std::sin(angleRad);

    for (Block *block : blocks)
    {
        float relX = float(block->getPos().x) - float(posOffset.x);
        float relZ = float(block->getPos().z) - float(posOffset.z);

        float rotatedX = relX * cosA - relZ * sinA;
        float rotatedZ = relX * sinA + relZ * cosA;

        int finalX = int(std::round(rotatedX + posOffset.x));
        int finalZ = int(std::round(rotatedZ + posOffset.z));

        block->setPos(Vec3i(finalX, block->getPos().y, finalZ));
        block->setDirection(rotateDirectionXZ(block->getDirection(), angleDegrees));
    }
}

} // namespace we::bd
