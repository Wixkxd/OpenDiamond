#pragma once

#include <cmath>
#include "../internal/UseInternalAllocator.hpp"

namespace mc
{

class Vec3i;

class Vec3 : public UseInternalAllocator
{
public:
    double x, y, z;

    Vec3(double x, double y, double z)
    {
        ((void(*)(Vec3*, double, double, double))0x02A21470)(this, x, y, z);
    }

    Vec3()
    {
        ((void(*)(Vec3*, double, double, double))0x02A21470)(this, 0.0, 0.0, 0.0);
    }

    double distanceTo(const Vec3 &other) const
    {
        return ((double(*)(const Vec3*, const Vec3&))0x02A21938)(this, other);
    }

    float magnitude() const
    {
        return std::sqrt(x*x + y*y + z*z);
    }

    float lengthSquared() const
    {
        return x * x + y * y + z * z;
    }

    Vec3 normalize() const
    {
        float mag = magnitude();
        if (mag > 0)
            return Vec3(x / mag, y / mag, z / mag);
        else
            return Vec3();
    }

    float dot(const Vec3 &other) const
    {
        return x*other.x + y*other.y + z*other.z;
    }

    Vec3 cross(const Vec3 &other) const
    {
        return Vec3(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        );
    }

    float dist(const Vec3 &other) const
    {
        return std::sqrt((x - other.x) * (x - other.x) +
                         (y - other.y) * (y - other.y) +
                         (z - other.z) * (z - other.z));
    }

    static mc::Vec3 viewDirection(float yaw, float pitch)
    {
        float yawRad = yaw * (M_PI / 180.0f);
        float pitchRad = pitch * (M_PI / 180.0f);

        float x = -std::cos(pitchRad) * std::sin(yawRad);
        float y = -std::sin(pitchRad);
        float z = std::cos(pitchRad) * std::cos(yawRad);

        return mc::Vec3(x, y, z).normalize();
    }

    static Vec3 *newTemp(double x, double y, double z)
    {
        return ((Vec3*(*)(double, double, double))0x02A21574)(x, y, z);
    }

    static Vec3 *newTemp(const Vec3i *vec)
    {
        return ((Vec3*(*)(const Vec3i *))0x02A2164C)(vec);
    }

    static Vec3 *newTemp(const Vec3 *vec)
    {
        return ((Vec3*(*)(const Vec3 *))0x02A216C4)(vec);
    }

    const Vec3 operator+(const Vec3 &o) const
    {
        return Vec3(x + o.x, y + o.y, z + o.z);
    }

    const Vec3 operator-(const Vec3 &o) const
    {
        return Vec3(x - o.x, y - o.y, z - o.z);
    }

    const Vec3 operator*(float o) const
    {
        return Vec3(x * o, y * o, z * o);
    }

    const Vec3 operator/(float o) const
    {
        return Vec3(x / o, y / o, z / o);
    }

    const Vec3 operator-() const {
        return Vec3(-x, -y, -z);
    }

    Vec3 &operator+=(const Vec3 &o)
    {
        x += o.x; y += o.y; z += o.z;
        return *this;
    }

    Vec3 &operator-=(const Vec3 &o)
    {
        x -= o.x; y -= o.y; z -= o.z;
        return *this;
    }

    Vec3 &operator*=(float o)
    {
        x *= o; y *= o; z *= o;
        return *this;
    }

    Vec3 &operator/=(float o)
    {
        x /= o; y /= o; z /= o;
        return *this;
    }

    bool operator==(const Vec3 &o) const
    {
        return x == o.x && y == o.y && z == o.z;
    }

    bool operator!=(const Vec3 &o) const
    {
        return !(*this == o);
    }

};

} // namespace mc
