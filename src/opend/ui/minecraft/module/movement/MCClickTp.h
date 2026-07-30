#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include "../../../interfaces/module/OpenDToggleModule.h"

namespace mc
{

class MultiplayerLocalPlayer;
class BlockPos;
class Entity;
class AABB;
class Vec3;

} // namespace mc

class OpenD;

class MCClickTP : public OpenDToggleModule
{
private:
    OpenDControlsUI clickTpControlsUI;

    bool shouldPlaySound;
    double maxDistance;

public:
    MCClickTP(OpenD *parent);

    void ModuleConfigMenu() override;
    void ModuleConfigMenuControlsUI() override;
    void SyncConfig(toml::table &config) override;

    void Main() override;
    
    mc::BlockPos *GetLookAt(mc::Entity *entity, float partialTicks = 0);
    bool RayIntersectsAABB(const mc::Vec3 &rayOrigin, const mc::Vec3 &rayDir, const mc::AABB &aabb, double maxDistance);

    static void Teleport(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, double x, double y, double z, bool shouldPlaySound);
    static void Teleport(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const mc::BlockPos &pos, bool shouldPlaySound);
};
