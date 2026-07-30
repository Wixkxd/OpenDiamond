#include "AABB.hpp"

#include "../BlockPos.hpp"

namespace mc
{

void AABB::setPos(double x, double y, double z)
{
    min.x = (x - 0.3) + 0.5;
    max.x = (x + 0.3) + 0.5;
    min.y = (y - 0.9);
    max.y = (y + 0.9);
    min.z = (z - 0.3) + 0.5;
    max.z = (z + 0.3) + 0.5;
}
void AABB::setPos(const BlockPos &blockPos)
{
    min.x = (blockPos.x - 0.3);
    max.x = (blockPos.x + 0.3);
    min.y = (blockPos.y - 0.9);
    max.y = (blockPos.y + 0.9);
    min.z = (blockPos.z - 0.3);
    max.z = (blockPos.z + 0.3);
}
void AABB::setPos(const Vec3 &vec3)
{
    min.x = vec3.x - 0.3;
    max.x = vec3.x + 0.3;
    min.y = vec3.y - 0.9;
    max.y = vec3.y + 0.9;
    min.z = vec3.z - 0.3;
    max.z = vec3.z + 0.3;
}

} // namespace mc
