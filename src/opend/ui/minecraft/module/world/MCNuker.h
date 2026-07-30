#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCBlockPacketAPI.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCNuker : public OpenDToggleModule, public MCHookEvent
{
    enum EMCNukerShape
    {
        MC_NUKER_SHAPE_CUBE,
        MC_NUKER_SHAPE_SPHERE,
    };

    int range = 5;
    EMCNukerShape shape = MC_NUKER_SHAPE_CUBE;
    MCBlockPacketAPI &blockPacketAPI;
    uint64_t nukerTaskId = 0;

public:
    inline MCNuker(OpenD *opend)
        : OpenDToggleModule(opend, ("Nuker"), OPEN_D_MESSAGE_WORLD_NUKER, OPEN_D_TEXTURE_NULL)
        , blockPacketAPI(opend->getBlockPacketAPI())
    {
    }

    inline ~MCNuker() override = default;

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        static const char *items[] = {"Cube", "Sphere"};

        GHUI::Combo("shape", (int *) &shape, items, GH_ARRAYSIZE(items));
        GHUI::SliderInt("range", &range, 0, 100);

        InsertConfig("shape", (int) shape);
        InsertConfig("range", range);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);

        shape = (EMCNukerShape) GetConfig("shape", 0);
        range = GetConfig("range", 5);
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            if (!nukerTaskId || !blockPacketAPI.Exist(nukerTaskId))
                StartNukerTask();
        }
        else
        {
            if (nukerTaskId && blockPacketAPI.Exist(nukerTaskId))
                blockPacketAPI.Stop(nukerTaskId);
            nukerTaskId = 0;
        }
    }

private:
    inline void StartNukerTask()
    {
        auto minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;

        auto me = minecraft->thePlayer;
        if (!me)
            return;

        mc::BlockPos origin(me.get());
        EMCNukerShape taskShape = shape;
        int taskRange = range;

        auto ifFunc = [origin, taskRange, taskShape](const mc::BlockPos &pos, std::mutex &mtx) -> bool {
            if (taskShape == MC_NUKER_SHAPE_SPHERE)
            {
                int dx = pos.x - origin.x;
                int dy = pos.y - origin.y;
                int dz = pos.z - origin.z;
                if (dx * dx + dy * dy + dz * dz >= taskRange * taskRange)
                    return false;
            }

            return MCBlockPacketAPI::DefaultBreakIfFunc(pos, mtx);
        };

        nukerTaskId = blockPacketAPI.Break(origin, taskRange, ifFunc);
        blockPacketAPI.SetFastAlgorithm(nukerTaskId, false);
        blockPacketAPI.SetInterval(nukerTaskId, 50000);
        blockPacketAPI.SetLocalPlayerSendPositionHold(nukerTaskId, true);
    }
};
