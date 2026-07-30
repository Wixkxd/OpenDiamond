#pragma once

#include "utils/allocator.h"
#include "utils/building_data/BuildingData.h"
#include <functional>


namespace we
{

class WEHistory
{
public:
    using IfFunc = std::function<bool(const mc::BlockPos&)>;
    
private:
    deque<BuildingData*> history;

public:
    WEHistory();
    ~WEHistory();

    static bool DefaultIfFunc(const mc::BlockPos &blockPos);

    void push_back(BuildingData *data);
    void push_back(mc::Level *level, vector<Vec3i> blocks, IfFunc ifFunc = DefaultIfFunc);
    void push_back(mc::Level *level, const mc::BlockPos &minPos, const mc::BlockPos &maxPos, IfFunc ifFunc = DefaultIfFunc);
    void push_back(mc::Level *level, const mc::BlockPos &pos, int radius, IfFunc ifFunc = DefaultIfFunc);
    void pop_back();
    void pop_front();
    BuildingData *back() const;
    BuildingData *front() const;
    bool empty() const;
    std::size_t size() const;
    std::size_t sum_size() const;
};

} // namespace we
