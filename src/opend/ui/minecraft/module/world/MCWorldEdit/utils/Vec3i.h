#pragma once

#include <cstddef>
#include <functional>

namespace mc
{

class BlockPos;
class Entity;

} // namespace mc

namespace we
{

struct Vec3i
{
    int x, y, z;

    Vec3i();
    Vec3i(int x, int y, int z);
    Vec3i(double x, double y, double z);
    Vec3i(const mc::BlockPos &blockPos);
    Vec3i(mc::Entity *entity);

    bool operator==(const Vec3i& other) const;
    bool operator==(const mc::BlockPos& other) const;
    Vec3i *operator++(int);
    Vec3i *operator--(int);
    Vec3i *operator+=(const Vec3i &other);
    Vec3i *operator-=(const Vec3i &other);
    Vec3i operator+(const Vec3i &other) const;
    Vec3i operator-(const Vec3i &other) const;
    Vec3i operator-() const;
    Vec3i operator*(int scalar) const;
};

} // namespace we

namespace std
{

template <>
struct hash<we::Vec3i>
{
    size_t operator()(const we::Vec3i& vec) const
    {
        return ((size_t)vec.x * 73856093) ^ ((size_t)vec.y * 19349663) ^ ((size_t)vec.z * 83492791);
    }
};

} // namespace std
