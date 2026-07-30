#pragma once

namespace mc
{

class Entity;
class AABB;
class Item;

} // namespace mc

namespace we
{

struct Vec3;
struct Vec3i;

Vec3i *getLookAt(mc::Entity *entity, float partialTicks = 0);
bool rayIntersectsAABB(const Vec3 &rayOrigin, const Vec3 &rayDir, const mc::AABB &aabb, double maxDistance);
bool isItemABlock(mc::Item *item);

} // namespace we
