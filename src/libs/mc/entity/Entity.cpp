#include "Entity.hpp"

#include <utils/strUtils.h>

namespace mc
{

mstd::wstring *Entity::createDisplayName()
{
    mstd::wstring *wcstr = new mstd::wstring;
    this->invoke_getDisplayName(*wcstr);
    return wcstr;
}

std::string Entity::getDisplayName()
{
    auto name = createDisplayName();
    std::string result;

    result = UCS2ToUTF8(name->c_str());

    delete name;
    return result;
}

void Entity::lookAt(const Vec3& targetPosition, float speed, float heightOffset, double g, double v_0)
{
    // プレイヤーからターゲットへのベクトルを計算
    float deltaX = targetPosition.x - this->position.x;
    float deltaY = targetPosition.y + heightOffset - this->getEyeHeight() - this->position.y;
    float deltaZ = targetPosition.z - this->position.z;

    // 水平距離の計算
    double h_distance = std::sqrt(deltaX * deltaX + deltaZ * deltaZ);
    double h_distanceSq = h_distance * h_distance;
    double v_0Sq = v_0 * v_0;
    double v_0Pow4 = v_0Sq * v_0Sq;

    // ターゲットのヨー角度を計算
    float targetYaw = std::atan2(-deltaX, deltaZ) * 180.0f / M_PI;

    // 重力を考慮したピッチ角度を計算
    double arg_y = g > 0.0 ? 
                    -std::atan2(v_0Sq - std::sqrt(v_0Pow4 - g * (g * h_distanceSq + 2.0 * deltaY * v_0Sq)), g * h_distance) * (180.0 / M_PI) : 
                    -std::atan2(deltaY, sqrt(deltaX * deltaX + deltaZ * deltaZ)) * 180.0f / 3.14159265f;

    // ヨー角度の差を計算
    float deltaYaw = fmod(targetYaw - this->yaw + 180.0f, 360.0f) - 180.0f;

    // ピッチ角度の差を計算
    float deltaPitch = static_cast<float>(arg_y - this->pitch);

    // deltaYawが180度以上の場合は調整
    if (deltaYaw < -180.0f) {
        deltaYaw += 360.0f;
    } else if (deltaYaw > 180.0f) {
        deltaYaw -= 360.0f;
    }

    // speedを考慮して少しずつターゲット方向に向ける
    deltaYaw *= speed;
    deltaPitch *= speed;

    this->yaw += deltaYaw;
    this->pitch += deltaPitch;

    // pitchを[-90, 90]に制限
    this->pitch = std::clamp(this->pitch, -90.0f, 90.0f);
}

} // namespace mc
