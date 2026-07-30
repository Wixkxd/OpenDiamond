#include "WEHistory.h"
#include "utils/allocator.h"
#include "utils/constants.h"
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/util/BlockPos.hpp>


namespace we
{

WEHistory::WEHistory()
{
}

WEHistory::~WEHistory()
{
    while (!history.empty())
        pop_back();
}

bool WEHistory::DefaultIfFunc(const mc::BlockPos &blockPos)
{
    return true;
}

void WEHistory::push_back(BuildingData *data)
{
    if (data->empty())
    {
        delete data;
        return;
    }

    if (sum_size() >= HISTORY_MAX_SIZE)
        return;
    history.push_back(data);
}

void WEHistory::push_back(mc::Level *level, vector<Vec3i> blocks, std::function<bool(const mc::BlockPos&)> ifFunc)
{
    BuildingData *data = new BuildingData();

    for (Vec3i &pos : blocks)
    if (ifFunc({pos.x, pos.y, pos.z}))
    {
        if (sum_size() >= HISTORY_MAX_SIZE)
            break;
        data->push(level, pos);
    }
    
    if (data->empty())
    {
        delete data;
        return;
    }

    history.push_back(data);
}

void WEHistory::push_back(mc::Level *level, const mc::BlockPos &minPos, const mc::BlockPos &maxPos, std::function<bool(const mc::BlockPos&)> ifFunc)
{
    BuildingData *data = new BuildingData();

    for (int x = minPos.x; x <= maxPos.x; x++)
    for (int y = minPos.y; y <= maxPos.y; y++)
    for (int z = minPos.z; z <= maxPos.z; z++)
    if (ifFunc({x, y, z}))
    {
        if (sum_size() >= HISTORY_MAX_SIZE)
            break;
        data->push(level, {x, y, z});
    }

    if (data->empty())
    {
        delete data;
        return;
    }

    history.push_back(data);
}

void WEHistory::push_back(mc::Level *level, const mc::BlockPos &pos, int radius, std::function<bool(const mc::BlockPos&)> ifFunc)
{
    push_back(level, {pos.x - radius, pos.y - radius, pos.z - radius}, {pos.x + radius, pos.y + radius, pos.z + radius}, ifFunc);
}

void WEHistory::pop_back()
{
    if (!history.empty())
    {
        delete back();
        history.pop_back();
    }
}

void WEHistory::pop_front()
{
    if (!history.empty())
    {
        delete front();
        history.pop_front();
    }
}

BuildingData *WEHistory::back() const
{
    return history.back();
}

BuildingData *WEHistory::front() const
{
    return history.front();
}

bool WEHistory::empty() const
{
    return history.empty();
}

std::size_t WEHistory::size() const
{
    return history.size();
}

std::size_t WEHistory::sum_size() const
{
    std::size_t size = 0;
    for (BuildingData *data : history)
        size += data->size();
    return size;
}

} // namespace we
