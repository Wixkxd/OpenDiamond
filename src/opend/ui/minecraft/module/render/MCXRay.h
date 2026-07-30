#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

#include <unordered_set>

class OpenD;

class MCXRay : public OpenDToggleModule, public MCHookEvent
{
private:
    struct BlockInfo
    {
        int blockId;
        int blockData;

        bool operator==(const BlockInfo &other) const
        {
            return blockId == other.blockId && blockData == other.blockData;
        }
    };

    struct BlockInfoHash
    {
        size_t operator()(const BlockInfo &info) const
        {
            size_t h1 = std::hash<int>{}(info.blockId);
            size_t h2 = std::hash<int>{}(info.blockData);
            return h1 ^ (h2 << 1);
        }
    };

    std::unordered_set<BlockInfo, BlockInfoHash> mBlocks;
    bool mSkipReal{false};
    mc::BlockRenderer *mBlockRenderer{nullptr};

    void refreshLevelRenderer();

public:
    MCXRay(OpenD *opend);

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;
    void Main() override;

    //void BlockRenderer_tesselateInWorld_Hook_BeginCall() override;
    //void BlockRenderer_tesselateInWorld_Hook_EndCall() override;
    //void BlockRenderer_tesselateInWorld_Hook_GetArg(
    //    mc::BlockRenderer *this__,
    //    const mc::BlockState *blockState,
    //    const mc::BlockPos &blockPos,
    //    const mc::BlockState *blockState2,
    //    mc_boost::shared_ptr<mc::BlockEntity> blockEntity) override;
    //bool BlockRenderer_tesselateInWorld_Hook_SkipReal() override;
};
