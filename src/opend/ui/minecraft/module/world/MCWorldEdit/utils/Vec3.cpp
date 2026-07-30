#include "Vec3.h"

#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/util/BlockPos.hpp>
#include <libs/mc/util/Vec3.hpp>

namespace we
{

Vec3::Vec3()
    : x(0), y(0), z(0)
{
}

Vec3::Vec3(double x, double y, double z)
    : x(x), y(y), z(z)
{
}

Vec3::Vec3(int x, int y, int z)
    : x(x), y(y), z(z)
{
}

Vec3::Vec3(const mc::BlockPos &blockPos)
    : x(blockPos.x), y(blockPos.y), z(blockPos.z)
{
}

Vec3::Vec3(mc::Entity *entity)
{
    mc::Vec3 pos = entity->position;
    x = pos.x;
    y = pos.y;
    z = pos.z;
}

Vec3 Vec3::cross(const Vec3& other) const
{
    return Vec3(
        y * other.z - z * other.y,
        z * other.x - x * other.z,
        x * other.y - y * other.x
    );
}

Vec3 Vec3::normalized() const
{
    float len = length();
    return len > 0 ? Vec3(x/len, y/len, z/len) : *this;
}

float Vec3::length() const
{
    return std::sqrt(x*x + y*y + z*z);
}

Vec3 Vec3::operator^(const Vec3& other) const
{
    return cross(other);
}

Vec3 *Vec3::operator++(int)
{
    this->x += 1;
    this->y += 1;
    this->z += 1;
    return this;
}

Vec3 *Vec3::operator--(int)
{
    this->x -= 1;
    this->y -= 1;
    this->z -= 1;
    return this;
}

Vec3 *Vec3::operator+=(const Vec3 &other)
{
    this->x += other.x;
    this->y += other.y;
    this->z += other.z;
    return this;
}

Vec3 *Vec3::operator-=(const Vec3 &other)
{
    this->x -= other.x;
    this->y -= other.y;
    this->z -= other.z;
    return this;
}

bool Vec3::operator==(const Vec3& other) const
{
    return x == other.x && y == other.y && z == other.z;
}

bool Vec3::operator==(const mc::BlockPos& other) const
{
    return x == std::floor(other.x) &&
            y == std::floor(other.y) &&
            z == std::floor(other.z);
}

Vec3 Vec3::operator+(const Vec3 &other) const
{
    return Vec3(x + other.x, y + other.y, z + other.z);
}

Vec3 Vec3::operator-(const Vec3 &other) const
{
    return Vec3(x - other.x, y - other.y, z - other.z);
}

Vec3 Vec3::operator-() const {
    return Vec3(-x, -y, -z);
}

Vec3 Vec3::operator*(int scalar) const
{
    return Vec3(x * scalar, y * scalar, z * scalar);
}

} // namespace we
