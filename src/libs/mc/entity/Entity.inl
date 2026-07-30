#include "Entity.hpp"

#include <libs/mc/internal/std/vector.hpp>

namespace mc
{

template<class T>
mc_boost::shared_ptr<T> Entity::getClosestEntity(mstd::vector<mc_boost::shared_ptr<T>>& entities, float maxRange, float maxAngle, float heightOffset, bool prioritizeAngle) {
    // yawとpitchから視線方向ベクトルを計算
    mc::Vec3 viewDirection = mc::Vec3::viewDirection(yaw, pitch);

    maxAngle *= 0.5f;

    mc_boost::shared_ptr<T> closestEntity = nullptr;
    float closestDistanceSquared = std::numeric_limits<float>::max();
    float smallestAngle = maxAngle;

    for (auto& entity : entities) {
        if (this == entity.get() || !entity->isAlive()) continue;

        mc::Vec3 entityPosition = entity->position;

        entityPosition.y = entityPosition.y + heightOffset;

        mc::Vec3 toEntity = entityPosition - this->position;
        float distanceSquared = toEntity.lengthSquared();

        // 距離が範囲内であるか確認
        if (distanceSquared <= maxRange * maxRange) {
            mc::Vec3 toEntityNormalized = toEntity.normalize();
            float dotProduct = toEntityNormalized.dot(viewDirection);
            float angle = acos(dotProduct);  // 視線方向とエンティティへのベクトルの角度を計算

            // 距離に基づいて角度を補正（距離が近いほど大きな角度を許容）
            float distance = std::sqrt(distanceSquared);
            float adjustedMaxAngle = maxAngle * (1.0f + (maxRange - distance) / maxRange);  // 距離が近いほど許容角度を広げる

            // 補正された角度での判定
            if (angle <= adjustedMaxAngle) {
                if (prioritizeAngle) {
                    // 角度を優先する場合
                    if (angle < smallestAngle || (angle == smallestAngle && distanceSquared < closestDistanceSquared)) {
                        smallestAngle = angle;
                        closestDistanceSquared = distanceSquared;
                        closestEntity = entity;
                    }
                } else {
                    // 距離を優先する場合
                    if (distanceSquared < closestDistanceSquared || (distanceSquared == closestDistanceSquared && angle < smallestAngle)) {
                        closestDistanceSquared = distanceSquared;
                        smallestAngle = angle;
                        closestEntity = entity;
                    }
                }
            }
        }
    }

    return closestEntity;
}

} // namespace mc
