#pragma once

#include "../Vec3i.h"
#include "../allocator.h"
#include "Direction.h"

#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mc
{

class Level;
class BlockEntity;

} // namespace mc

namespace we::bd
{

class Block
{
private:
    Vec3i pos;
    int blockId, blockData;
    mc_boost::shared_ptr<mc::BlockEntity> blockEntity;
    bool isDoubleSlabBlock{false};
    bool isTrapDoor{false};
    Direction direction{Direction::NONE};

public:
    Block(const Vec3i &pos, int blockId, int blockData, mc_boost::shared_ptr<mc::BlockEntity> blockEntity);
    Block(mc::Level *level, const Vec3i &pos);

    void setPos(const Vec3i &pos) { this->pos = pos; }
    void setBlockId(int blockId) { this->blockId = blockId; }
    void setBlockData(int blockData) { this->blockData = blockData; }
    void setBlockEntity(mc_boost::shared_ptr<mc::BlockEntity> blockEntity);

    Vec3i getPos() const { return pos; }
    int getBlockId() const { return blockId; }
    int getBlockData() const { return blockData; }
    mc_boost::shared_ptr<mc::BlockEntity> getBlockEntity() const { return blockEntity; }

    Direction getDirection() const { return direction; }
    void setDirection(Direction dir) { direction = dir; }

    bool isPlaceable() const;
    bool isCopyable() const;
    Direction createDirection();
    Vec3i getStandingPos() const;
    int getClickCount() const;
    int fixBlockId() const;
    int fixBlockData() const;

    /*
    vector<char> serialize() const;
    static Block *deserialize(const char *data, size_t size);
    */
};

} // namespace we::bd
