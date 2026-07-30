#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/server/MinecraftServer.hpp>
#include <libs/mc/network/listener/ClientGamePacketListener.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCBlockPacketAPI.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCFastNuker : public OpenDToggleModule, public MCHookEvent
{
    enum EMCFastNukerShape
    {
        MC_FAST_NUKER_SHAPE_CUBE,
        MC_FAST_NUKER_SHAPE_SPHERE,
    };

    int range = 5;
    EMCFastNukerShape shape = MC_FAST_NUKER_SHAPE_CUBE;
    MCBlockPacketAPI &blockPacketAPI;
    uint64_t fastNukerTaskId = 0;

public:
    inline MCFastNuker(OpenD *opend)
        : OpenDToggleModule(opend, ("FastNuker"), OPEN_D_MESSAGE_WORLD_FAST_NUKER, OPEN_D_TEXTURE_NULL)
        , blockPacketAPI(opend->getBlockPacketAPI())
    {
    }

    inline ~MCFastNuker() override = default;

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

        shape = (EMCFastNukerShape) GetConfig("shape", 0);
        range = GetConfig("range", 5);
    }

    inline void Main() override
    {
#ifdef FAST_NUKER_ENABLED
        if (IsEnable())
        {
            if (!fastNukerTaskId || !blockPacketAPI.Exist(fastNukerTaskId))
                StartFastNukerTask();
        }
        else
        {
            if (fastNukerTaskId && blockPacketAPI.Exist(fastNukerTaskId))
                blockPacketAPI.Stop(fastNukerTaskId);
            fastNukerTaskId = 0;
        }
#else
        if (IsEnable())
        {
            opend->getNoticeUI()->notify(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_NOTICE], opend->getOpenDMsgTable()[OPEN_D_MESSAGE_NON_PURCHASE_ALERT], 5.0f);
            DisableToggle();
        }
#endif
    }

private:
#ifdef FAST_NUKER_ENABLED
    inline void StartFastNukerTask()
    {
        auto minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;

        auto me = minecraft->thePlayer;
        if (!me)
            return;

        mc::BlockPos origin(me.get());
        EMCFastNukerShape taskShape = shape;
        int taskRange = range;

        auto ifFunc = [origin, taskRange, taskShape](const mc::BlockPos &pos, std::mutex &mtx) -> bool {
            if (taskShape == MC_FAST_NUKER_SHAPE_SPHERE)
            {
                int dx = pos.x - origin.x;
                int dy = pos.y - origin.y;
                int dz = pos.z - origin.z;
                if (dx * dx + dy * dy + dz * dz >= taskRange * taskRange)
                    return false;
            }

            return MCBlockPacketAPI::DefaultBreakIfFunc(pos, mtx);
        };

        fastNukerTaskId = blockPacketAPI.Break(origin, taskRange, ifFunc);
        blockPacketAPI.SetFastAlgorithm(fastNukerTaskId, true);
        blockPacketAPI.SetInterval(fastNukerTaskId, 20000);
        blockPacketAPI.SetLocalPlayerSendPositionHold(fastNukerTaskId, true);
    }
#endif
};
