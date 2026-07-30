#pragma once

#include <vector>

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/rendering/LevelRenderer.hpp>
#include <libs/mc/rendering/Culler.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>

#include "../../../../interfaces/module/OpenDToggleModule.h"
#include "../../../MCHookEvent.h"
#include "../../../MCBlockPacketAPI.h"


namespace we
{

class WEState;
class WETool;
struct Vec3i;

class WorldEdit : public OpenDToggleModule, public MCHookEvent
{
private:
    WEState *state;
    std::vector<WETool*> tools;

    mc_boost::shared_ptr<mc::Entity> LevelRenderer_renderEntities_Hook_entity;
    float LevelRenderer_renderEntities_Hook_partialTicks;

public:
    MCBlockPacketAPI &blockPacketAPI;

    WorldEdit(OpenD *opend, const char *configName, EOpenDMessageTable moduleMsgId, EOpenDTextureId moduleIconTexId, bool value = false);
    virtual ~WorldEdit();

    void LevelRenderer_renderEntities_Hook_EndCall() override;
    void LevelRenderer_renderEntities_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> *entity, mc::Culler *culler, float partialTicks) override;

    virtual void ModuleConfigMenuControlsUI() override;
    virtual void ModuleConfigMenu() override;
    virtual void SyncConfig(toml::table &config) override;

    WEState *getState() const { return state; }

    inline uint64_t Break(const mc::BlockPos &pos, int range, MCBlockPacketAPI::BlockPacketIfFunc ifFunc = MCBlockPacketAPI::DefaultBreakIfFunc, MCBlockPacketAPI::BlockPacketSendFunc sendFunc = MCBlockPacketAPI::DefaultBreakSendFunc)
    {
        uint64_t id = blockPacketAPI.Break(pos, range, ifFunc, sendFunc);
        blockPacketAPI.SetLocalPlayerSendPositionHold(id, true);
        return id;
    }

    inline uint64_t Break(const mc::BlockPos &min, const mc::BlockPos &max, MCBlockPacketAPI::BlockPacketIfFunc ifFunc = MCBlockPacketAPI::DefaultBreakIfFunc, MCBlockPacketAPI::BlockPacketSendFunc sendFunc = MCBlockPacketAPI::DefaultBreakSendFunc)
    {
        uint64_t id = blockPacketAPI.Break(min, max, ifFunc, sendFunc);
        blockPacketAPI.SetLocalPlayerSendPositionHold(id, true);
        return id;
    }

    inline uint64_t Put(const mc::BlockPos &pos, int range, MCBlockPacketAPI::BlockPacketIfFunc ifFunc = MCBlockPacketAPI::DefaultPutIfFunc, MCBlockPacketAPI::BlockPacketSendFunc sendFunc = MCBlockPacketAPI::DefaultPutSendFunc)
    {
        uint64_t id = blockPacketAPI.Put(pos, range, ifFunc, sendFunc);
        blockPacketAPI.SetLocalPlayerSendPositionHold(id, true);
        return id;
    }

    inline uint64_t Put(const mc::BlockPos &min, const mc::BlockPos &max, MCBlockPacketAPI::BlockPacketIfFunc ifFunc = MCBlockPacketAPI::DefaultPutIfFunc, MCBlockPacketAPI::BlockPacketSendFunc sendFunc = MCBlockPacketAPI::DefaultPutSendFunc)
    {
        uint64_t id = blockPacketAPI.Put(min, max, ifFunc, sendFunc);
        blockPacketAPI.SetLocalPlayerSendPositionHold(id, true);
        return id;
    }

    void onEnabled();
    void onDisabled();
    void onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me);
    void onSetPos(const Vec3i &pos);
    void controlTick(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me);
    void onUpdate();
    void onRender(mc::Entity *entity, float partialTicks);
};

} // namespace we

using WorldEdit = we::WorldEdit;
