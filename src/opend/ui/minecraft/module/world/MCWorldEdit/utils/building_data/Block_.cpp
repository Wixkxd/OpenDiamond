#include "Block.h"

#include <libs/mc/block/StairBlock.hpp>
#include <libs/mc/block/DoorBlock.hpp>
#include <libs/mc/block/HalfSlabBlock.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/block/BlockEntity.hpp>

// #include <cstring>


namespace we::bd
{

Block::Block(const Vec3i &pos, int blockId, int blockData, mc_boost::shared_ptr<mc::BlockEntity> blockEntity)
    : pos(pos), blockId(blockId), blockData(blockData), blockEntity(blockEntity)
{
    createDirection();
}

Block::Block(mc::Level *level, const Vec3i &pos)
    : pos(pos),
    blockId(level->getBlockId(pos.x, pos.y, pos.z)),
    blockData(level->getBlockData(pos.x, pos.y, pos.z)),
    blockEntity(level->getBlockEntity({pos.x, pos.y, pos.z}))
{
    createDirection();
}

void Block::setBlockEntity(mc_boost::shared_ptr<mc::BlockEntity> blockEntity)
{
    this->blockEntity = blockEntity;
}

bool Block::isPlaceable() const
{
    int fixedBlockId = fixBlockId();
    
    switch (fixedBlockId)
    {
        case 34: return false; // piston_head
        case 8: return false; // flowing water
        case 10: return false; // flowing lava
    }
    
    mc::Block *block = mc::Block::byId(fixedBlockId);
    
    if (mc::HalfSlabBlock::isFullSlab(block))
        return false;
    
    if (mc::DoorBlock::isDoor(block) && blockData >= 8)
        return false;
    
    return true;
}

bool Block::isCopyable() const
{
    mc::Block *block = mc::Block::byId(blockId);
    
    if (mc::DoorBlock::isDoor(block) && blockData >= 8)
        return false;
    
    if (blockId == 26 && blockData >= 8)
        return false;
    
    return true;
}

Direction Block::createDirection()
{
    int fixedBlockId = fixBlockId();
    
    mc::Block *block = mc::Block::byId(blockId);
    
    direction = Direction::NONE;

    if (blockId == 26) // bed
    {
        direction |= Direction::DOWN;
        
        switch (blockData)
        {
            case 0: direction |= Direction::SOUTH; break;
            case 1: direction |= Direction::WEST; break;
            case 2: direction |= Direction::NORTH; break;
            case 3: direction |= Direction::EAST; break;
        }

        return direction;
    }
    
    if (blockId == 33 || blockId == 29 || blockId == 23 || blockId == 158) // piston, dropper, dispencer
    {
        switch (blockData % 8)
        {
            case 0: direction |= Direction::DOWN; break;
            case 1: direction |= Direction::UP; break;

            case 2: direction |= Direction::SOUTH; break;
            case 3: direction |= Direction::NORTH; break;
            case 4: direction |= Direction::EAST; break;
            case 5: direction |= Direction::WEST; break;
        }

        return direction;
    }

    if (blockId == 77 || blockId == 143 || blockId == 310 || blockId == 307 || blockId == 309 || blockId == 306 || blockId == 308) // button
    {
        switch (blockData % 8)
        {
            case 0: direction |= Direction::UP; break;
            case 1: direction |= Direction::EAST; break;
            case 2: direction |= Direction::WEST; break;
            case 3: direction |= Direction::SOUTH; break;
            case 4: direction |= Direction::NORTH; break;
            case 5: direction |= Direction::DOWN; break;
        }

        direction |= Direction::APPLY_FACING;

        return direction;
    }

    // FIXME
    if (blockId == 69) // lever
    {
        switch (blockData % 8)
        {
            case 1: direction |= Direction::EAST; break;
            case 2: direction |= Direction::WEST; break;
            case 3: direction |= Direction::SOUTH; break;
            case 4: direction |= Direction::NORTH; break;

            case 5: direction |= Direction::DOWN | Direction::SOUTH; break;
            case 6: direction |= Direction::DOWN | Direction::EAST; break;

            case 0: direction |= Direction::UP | Direction::SOUTH; break;
            case 7: direction |= Direction::UP | Direction::EAST; break;
        }

        direction |= Direction::APPLY_FACING;

        return direction;
    }

    if (blockId == 50 || blockId == 76) // torch
    {
        switch (blockData)
        {
            case 1: direction |= Direction::EAST; break;
            case 2: direction |= Direction::WEST; break;
            case 3: direction |= Direction::SOUTH; break;
            case 4: direction |= Direction::NORTH; break;
            case 5: direction |= Direction::DOWN; break;
        }

        direction |= Direction::APPLY_FACING;

        return direction;
    }

    if (blockId == 145) // anvil
    {
        switch (blockData % 4)
        {
            case 0: direction |= Direction::EAST; break;
            case 1: direction |= Direction::SOUTH; break;
            case 2: direction |= Direction::WEST; break;
            case 3: direction |= Direction::NORTH; break;
        }

        return direction;
    }

    if (blockId == 145) // end portal
    {
        switch (blockData % 4)
        {
            case 0: direction |= Direction::WEST; break;
            case 1: direction |= Direction::NORTH; break;
            case 2: direction |= Direction::SOUTH; break;
            case 3: direction |= Direction::EAST; break;
        }

        return direction;
    }

    if (blockId == 106) // vine
    {
        switch (blockData)
        {
            case 1: direction |= Direction::NORTH; break;
            case 2: direction |= Direction::EAST; break;
            case 4: direction |= Direction::SOUTH; break;
            case 8: direction |= Direction::WEST; break;
        }

        direction |= Direction::APPLY_FACING;

        return direction;
    }

    if (blockId == 65) // ladder
    {
        switch (blockData)
        {
            case 2: direction |= Direction::NORTH; break;
            case 3: direction |= Direction::SOUTH; break;
            case 4: direction |= Direction::WEST; break;
            case 5: direction |= Direction::EAST; break;
        }

        direction |= Direction::APPLY_FACING;

        return direction;
    }

    if (blockId == 154) // hopper
    {
        switch (blockData)
        {
            case 0: direction |= Direction::DOWN; break;
            case 2: direction |= Direction::SOUTH; break;
            case 4: direction |= Direction::EAST; break;
            case 3: direction |= Direction::NORTH; break;
            case 5: direction |= Direction::WEST; break;
        }

        direction |= Direction::APPLY_FACING;

        return direction;
    }

    if (fixedBlockId == 93 || fixedBlockId == 149) // repeater, comparator
    {
        switch (blockData % 4)
        {
            case 0: direction |= Direction::NORTH; break;
            case 1: direction |= Direction::EAST; break;
            case 2: direction |= Direction::SOUTH; break;
            case 3: direction |= Direction::WEST; break;
        }

        return direction;
    }

    if (blockId == 54 || blockId == 146 || blockId == 130 || blockId == 61 || blockId == 62) // chest, furnace
    {
        switch (blockData)
        {
            case 2: direction |= Direction::SOUTH; break;
            case 3: direction |= Direction::NORTH; break;
            case 4: direction |= Direction::EAST; break;
            case 5: direction |= Direction::WEST; break;
        }

        return direction;
    }

    // TODO 旗、スカル追加

    if (blockId == 96 || blockId == 274 || blockId == 275 || blockId == 276 || blockId == 277 || blockId == 278 || blockId == 167) // trap door
    {
        direction |= blockData >= 8 ? Direction::UP : Direction::DOWN;
        
        switch (blockData % 4)
        {
            case 0: direction |= Direction::NORTH; break;
            case 1: direction |= Direction::SOUTH; break;
            case 2: direction |= Direction::WEST; break;
            case 3: direction |= Direction::EAST; break;
        }

        direction |= Direction::APPLY_FACING;

        return direction;
    }

    if (mc::DoorBlock::isDoor(block)) // door
    {
        direction |= Direction::DOWN;
        
        switch (blockData % 4)
        {
            case 0: direction |= Direction::EAST; break;
            case 1: direction |= Direction::SOUTH; break;
            case 2: direction |= Direction::WEST; break;
            case 3: direction |= Direction::NORTH; break;
        }

        return direction;
    }
    
    if (blockId == 218) // observer
    {
        switch (blockData)
        {
            case 0: direction |= Direction::DOWN; break;
            case 1: direction |= Direction::UP; break;

            case 2: direction |= Direction::NORTH; break;
            case 3: direction |= Direction::SOUTH; break;
            case 4: direction |= Direction::WEST; break;
            case 5: direction |= Direction::EAST; break;
        }

        return direction;
    }
    
    if (blockId == 198) // end rod
    {
        switch (blockData)
        {
            case 0: direction |= Direction::UP; break;
            case 1: direction |= Direction::DOWN; break;

            case 2: direction |= Direction::NORTH; break;
            case 3: direction |= Direction::SOUTH; break;
            case 4: direction |= Direction::WEST; break;
            case 5: direction |= Direction::EAST; break;
        }

        direction |= Direction::APPLY_FACING;

        return direction;
    }

    if (blockId == 17 || blockId == 162 || blockId == 300 || blockId == 295 || blockId == 296 || blockId == 297 || blockId == 298 || blockId == 299 || blockId == 202 || blockId == 216 || blockId == 170) // log, purpur pillar, bone, hay
    {
        if      (blockData < 4)  direction |= Direction::DOWN;
        else if (blockData < 8)  direction |= Direction::EAST;
        else if (blockData < 12) direction |= Direction::SOUTH;

        direction |= Direction::APPLY_FACING;

        return direction;
    }

    if (mc::HalfSlabBlock::isHalfSlab(block))
    {
        direction |= mc::HalfSlabBlock::isBottomSlab(blockData) ? Direction::DOWN : Direction::UP;
        return direction;
    }

    if (blockData < 4)
        direction |= Direction::DOWN;
    else
        direction |= Direction::UP;

    switch (blockData % 4)
    {
        case 0: direction |= Direction::EAST; break;
        case 1: direction |= Direction::WEST; break;
        case 2: direction |= Direction::SOUTH; break;
        case 3: direction |= Direction::NORTH; break;
    }

    return direction;
}

Vec3i Block::getStandingPos() const
{
    Direction direction = getDirection();
    Vec3i pos = getPos();

    if      (direction & Direction::WEST)  pos.x += 2, pos.y--;
    else if (direction & Direction::EAST)  pos.x -= 2, pos.y--;
    else if (direction & Direction::NORTH) pos.z += 2, pos.y--;
    else if (direction & Direction::SOUTH) pos.z -= 2, pos.y--;
    else if (direction & Direction::UP) pos.y++;
    else pos.y -= 2;
    
    return pos;
}

int Block::getClickCount() const
{
    int count = 1;

    int fixedBlockId = fixBlockId();

    mc::Block *block = mc::Block::byId(getBlockId());
    
    if (mc::HalfSlabBlock::isFullSlab(block))
        count++;
    
    if (mc::DoorBlock::isDoor(block) && blockData >= 4 && blockData <= 7)
        count++;
    
    if (blockId == 96 || blockId == 274 || blockId == 275 || blockId == 276 || blockId == 277 || blockId == 278 || blockId == 167) // trap door
    {
        if ((blockData >= 4 && blockData <= 7) || (blockData >= 12 && blockData <= 15))
            count++;
    }

    if (fixedBlockId == 149) // comparator
    {
        if (blockData >= 4)
            count++;
    }

    if (fixedBlockId == 69) // lever
    {
        if (blockData >= 8)
            count++;
    }

    if (fixedBlockId == 93) // repeater
        count += std::floor(blockData / 4);
    
    return count;
}

int Block::fixBlockId() const
{
    int newBlockId = blockId;

    mc::Block *block = mc::Block::byId(getBlockId());
    
    if (mc::HalfSlabBlock::isFullSlab(block))
        newBlockId++;
    
    if (blockId == 94)
        newBlockId--;
    
    if (blockId == 26)
        newBlockId = 355;

    switch (blockId)
    {
        case 64: newBlockId = 324; break;
        case 71: newBlockId = 330; break;
        case 193: newBlockId = 427; break;
        case 194: newBlockId = 428; break;
        case 195: newBlockId = 429; break;
        case 196: newBlockId = 430; break;
        case 197: newBlockId = 431; break;
    }

    return newBlockId;
}

int Block::fixBlockData() const
{
    return 0;
}

/*
vector<char> Block::serialize() const
{
    vector<char> buf(sizeof(Vec3i) + sizeof(int) * 2);

    std::memcpy(buf.data(), &pos, sizeof(Vec3i));
    std::memcpy(buf.data() + sizeof(Vec3i), &blockId, sizeof(int));
    std::memcpy(buf.data() + sizeof(Vec3i) + sizeof(int), &blockData, sizeof(int));

    return buf;
}

Block *Block::deserialize(const char *data, size_t size)
{
    Vec3i posTmp;
    int idTmp;
    int dataTmp;

    std::memcpy(&posTmp, data, sizeof(Vec3i));
    std::memcpy(&idTmp, data + sizeof(Vec3i), sizeof(int));
    std::memcpy(&dataTmp, data + sizeof(Vec3i) + sizeof(int), sizeof(int));

    return new Block(posTmp, idTmp, dataTmp, nullptr);
}
*/

} // namespace we::bd
