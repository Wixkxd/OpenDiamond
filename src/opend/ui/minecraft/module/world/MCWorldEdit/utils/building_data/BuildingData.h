#pragma once

#include "../allocator.h"
#include "../Vec3i.h"
#include "Block.h"
#include <libs/mc/world/level/Level.hpp>
#include <optional>
#include <deque>


namespace we
{

namespace bd
{
class Block;

class BuildingData
{   
private:
    deque<Block*> blocks;
    Vec3i posOffset;
    void getDirection();
    
public:
    BuildingData();
    ~BuildingData();

    using iterator = typename deque<Block*>::iterator;
    using const_iterator = typename deque<Block*>::const_iterator;
    
    iterator begin() { return blocks.begin(); }
    iterator end() { return blocks.end(); }
    const_iterator begin() const { return blocks.begin(); }
    const_iterator end() const { return blocks.end(); }
    const_iterator cbegin() const { return blocks.cbegin(); }
    const_iterator cend() const { return blocks.cend(); }
    
    void push(Block *block);
    void push(mc::Level *level, const Vec3i &pos);
    void push(Block *block, const Vec3i &offset);
    void push(mc::Level *level, const Vec3i &pos, const Vec3i &offset);
    Block *back();
    void pop_back();

    std::size_t size() { return blocks.size(); }
    bool empty() { return blocks.empty(); }
    Block *at(unsigned long index) { return blocks.at(index); }
    void free() { for (Block *block : blocks) delete block; }
    void clear() { free(); blocks.clear(); }

    Vec3i getMinPos();
    Vec3i getMaxPos();

    Block *getBlock(const Vec3i &pos);
    Block *getBlock(const mc::BlockPos &pos);

    void rotate(float angleDegrees);
};

} // namespace we::bd

using BuildingData = bd::BuildingData;

} // namespace we
