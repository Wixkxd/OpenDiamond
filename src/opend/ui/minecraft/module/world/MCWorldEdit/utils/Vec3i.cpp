#include "Vec3i.h"

#include <libs/mc/util/BlockPos.hpp>
#include <libs/mc/util/Vec3.hpp>
#include <libs/mc/entity/Entity.hpp>

namespace we
{

Vec3i::Vec3i()
    : x(0), y(0), z(0)
{
}

Vec3i::Vec3i(int x, int y, int z)
    : x(x), y(y), z(z)
{
}

Vec3i::Vec3i(double x, double y, double z)
    : x(x), y(y), z(z)
{
}

Vec3i::Vec3i(const mc::BlockPos &blockPos)
    : x(blockPos.x), y(blockPos.y), z(blockPos.z)
{
}

Vec3i::Vec3i(mc::Entity *entity)
{
    mc::Vec3 pos = entity->position;
    x = std::floor(pos.x);
    y = std::floor(pos.y);
    z = std::floor(pos.z);
}

bool Vec3i::operator==(const Vec3i& other) const
{
    return x == other.x && y == other.y && z == other.z;
}

bool Vec3i::operator==(const mc::BlockPos& other) const
{
    return x == other.x && y == other.y && z == other.z;
}

Vec3i *Vec3i::operator++(int)
{
    this->x += 1;
    this->y += 1;
    this->z += 1;
    return this;
}

Vec3i *Vec3i::operator--(int)
{
    this->x -= 1;
    this->y -= 1;
    this->z -= 1;
    return this;
}

Vec3i *Vec3i::operator+=(const Vec3i &other)
{
    this->x += other.x;
    this->y += other.y;
    this->z += other.z;
    return this;
}

Vec3i *Vec3i::operator-=(const Vec3i &other)
{
    this->x -= other.x;
    this->y -= other.y;
    this->z -= other.z;
    return this;
}

Vec3i Vec3i::operator+(const Vec3i &other) const
{
    return Vec3i(x + other.x, y + other.y, z + other.z);
}

Vec3i Vec3i::operator-(const Vec3i &other) const
{
    return Vec3i(x - other.x, y - other.y, z - other.z);
}

Vec3i Vec3i::operator-() const
{
    return Vec3i(-x, -y, -z);
}

Vec3i Vec3i::operator*(int scalar) const
{
    return Vec3i(x * scalar, y * scalar, z * scalar);
}

} // namespace we
