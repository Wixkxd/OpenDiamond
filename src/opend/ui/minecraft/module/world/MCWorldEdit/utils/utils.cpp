#include "utils.h"

#include "Vec3.h"
#include "Vec3i.h"

#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/item/Item.hpp>
#include <libs/mc/block/Block.hpp>
#include <libs/mc/util/mth/AABB.hpp>
#include <libs/mc/world/level/Level.hpp>

#include <algorithm>

namespace we
{

Vec3i *getLookAt(mc::Entity *entity, float partialTicks)
{
    const double maxDistance = 200;
    
    mc::Level *level = entity->level;
    if (!level)
        return nullptr;

    Vec3 pos(
        entity->prevPos.x + (entity->position.x - entity->prevPos.x) * partialTicks,
        entity->prevPos.y + (entity->position.y - entity->prevPos.y) * partialTicks + entity->invoke_getEyeHeight(),
        entity->prevPos.z + (entity->position.z - entity->prevPos.z) * partialTicks
    );

    float yaw = entity->yaw_old + (entity->yaw - entity->yaw_old) * partialTicks;
    float pitch = entity->pitch_old + (entity->pitch - entity->pitch_old) * partialTicks;

    float yawRad = yaw * M_PI / 180.0f;
    float pitchRad = pitch * M_PI / 180.0f;

    float cosPitch = cos(pitchRad);
    float sinPitch = sin(pitchRad);
    float sinYaw = sin(yawRad);
    float cosYaw = cos(yawRad);

    Vec3 direction(
        -sinYaw * cosPitch,
        -sinPitch,
        cosYaw * cosPitch
    );

    int x = static_cast<int>(std::floor(pos.x));
    int y = static_cast<int>(std::floor(pos.y));
    int z = static_cast<int>(std::floor(pos.z));

    double dirX = direction.x;
    double dirY = direction.y;
    double dirZ = direction.z;

    double invDirX = (dirX == 0) ? std::numeric_limits<double>::max() : 1.0 / dirX;
    double invDirY = (dirY == 0) ? std::numeric_limits<double>::max() : 1.0 / dirY;
    double invDirZ = (dirZ == 0) ? std::numeric_limits<double>::max() : 1.0 / dirZ;

    int stepX = (dirX > 0) ? 1 : -1;
    int stepY = (dirY > 0) ? 1 : -1;
    int stepZ = (dirZ > 0) ? 1 : -1;

    double tMaxX = (dirX > 0) ? (floor(pos.x + 1) - pos.x) * invDirX : (pos.x - floor(pos.x)) * -invDirX;
    double tMaxY = (dirY > 0) ? (floor(pos.y + 1) - pos.y) * invDirY : (pos.y - floor(pos.y)) * -invDirY;
    double tMaxZ = (dirZ > 0) ? (floor(pos.z + 1) - pos.z) * invDirZ : (pos.z - floor(pos.z)) * -invDirZ;

    while (true)
    {
        mc::BlockPos blockPos(x, y, z);
        mc::Block *block = level->getBlock(blockPos);

        if (block && block->getId() != 0)
        {
            int blockData = level->getBlockData(x, y, z);
            mc::BlockState *blockState = block->invoke_getBlockState(blockData);
            mc::AABB *aabb = block->invoke_getOutlineAABB(blockState, level, blockPos);

            double distance = std::min({tMaxX, tMaxY, tMaxZ});
            
            if (aabb && rayIntersectsAABB(pos, direction, *aabb, distance))
                return new Vec3i(x, y, z);
        }

        if (tMaxX < tMaxY)
        {
            if (tMaxX < tMaxZ)
            {
                if (tMaxX > maxDistance)
                    break;
                x += stepX;
                tMaxX += std::abs(invDirX);
            }
            else
            {
                if (tMaxZ > maxDistance)
                    break;
                z += stepZ;
                tMaxZ += std::abs(invDirZ);
            }
        }
        else
        {
            if (tMaxY < tMaxZ)
            {
                if (tMaxY > maxDistance)
                    break;
                y += stepY;
                tMaxY += std::abs(invDirY);
            }
            else
            {
                if (tMaxZ > maxDistance)
                    break;
                z += stepZ;
                tMaxZ += std::abs(invDirZ);
            }
        }
    }

    return nullptr;
}

bool rayIntersectsAABB(const Vec3 &rayOrigin, const Vec3 &rayDir, const mc::AABB &aabb, double maxDistance)
{
    double tmin = 0.0;
    double tmax = maxDistance;

    double invDirX = 1.0 / rayDir.x;
    double t1 = (aabb.min.x - rayOrigin.x) * invDirX;
    double t2 = (aabb.max.x - rayOrigin.x) * invDirX;
    
    tmin = std::max(tmin, std::min(t1, t2));
    tmax = std::min(tmax, std::max(t1, t2));
    
    if (tmax <= tmin)
        return false;

    double invDirY = 1.0 / rayDir.y;
    t1 = (aabb.min.y - rayOrigin.y) * invDirY;
    t2 = (aabb.max.y - rayOrigin.y) * invDirY;
    
    tmin = std::max(tmin, std::min(t1, t2));
    tmax = std::min(tmax, std::max(t1, t2));
    
    if (tmax <= tmin)
        return false;

    double invDirZ = 1.0 / rayDir.z;
    t1 = (aabb.min.z - rayOrigin.z) * invDirZ;
    t2 = (aabb.max.z - rayOrigin.z) * invDirZ;
    
    tmin = std::max(tmin, std::min(t1, t2));
    tmax = std::min(tmax, std::max(t1, t2));
    
    return tmax > tmin;
}

bool isItemABlock(mc::Item *item)
{
    return item->getId() != 0 && item->isItemABlock();
}

} // namespace we
