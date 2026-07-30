#pragma once

namespace mc
{

class BlockPos;
class Entity;

} // namespace mc

namespace we
{

struct Vec3
{
    double x, y, z;

    Vec3();
    Vec3(double x, double y, double z);
    Vec3(int x, int y, int z);
    Vec3(const mc::BlockPos &blockPos);
    Vec3(mc::Entity *entity);

    Vec3 cross(const Vec3& other) const;
    Vec3 normalized() const;
    float length() const;

    Vec3 operator^(const Vec3& other) const;
    Vec3 *operator++(int);
    Vec3 *operator--(int);
    Vec3 *operator+=(const Vec3 &other);
    Vec3 *operator-=(const Vec3 &other);
    bool operator==(const Vec3& other) const;
    bool operator==(const mc::BlockPos& other) const;
    Vec3 operator+(const Vec3 &other) const;
    Vec3 operator-(const Vec3 &other) const;
    Vec3 operator-() const;
    Vec3 operator*(int scalar) const;
};

} // namespace we
