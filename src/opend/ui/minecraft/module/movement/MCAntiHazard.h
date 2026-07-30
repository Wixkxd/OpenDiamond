#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/block/CactusBlock.hpp>
#include <libs/mc/util/mth/AABB.hpp>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class MCAntiHazard : public OpenDToggleModule, public MCHookEvent
{
    int blockId{0};
public:
    MCAntiHazard(OpenD *parent)
        : OpenDToggleModule(parent, ("AntiHazard"), OPEN_D_MESSAGE_MOVEMENT_ANTI_HAZARD, OPEN_D_TEXTURE_NULL)
    {

    }

    inline void Main() override
    {
        if(!IsActive()) return;

        auto cactusAABB = mc::CactusBlock::DEFAULT_CLIP_AABB;
        
        if(IsEnable())
        {
            if(cactusAABB)
            {
                cactusAABB->min = mc::Vec3();
                cactusAABB->max = mc::Vec3(1.0, 1.0, 1.0);
                //fire
                kernel_write_value(0x0236523C, 0x4BD830C4);
            }
        }
        else
        {
            if(cactusAABB)
            {
                cactusAABB->min = mc::Vec3(0.0625, 0.0, 0.0625);
                cactusAABB->max = mc::Vec3(0.9375, 0.9375, 0.9375);
                //fire
                kernel_write_value(0x0236523C, 0x3C601006);
            }
        }

        DisableActive();
    }

    void Block_getClipAABB_Hook_GetArg(mc::Block * this__, mc::BlockState const *blockState, mc::LevelSource *levelSource, mc::BlockPos const &blockPos) override
    {
        blockId = this__->getId();
    }
    void Block_getClipAABB_Hook_GetResult(mc::AABB *&aabb)
    {
        if(!IsEnable()) return;

        static mc::AABB *customMagmaAABB{nullptr};

        if(!customMagmaAABB) customMagmaAABB = new mc::AABB{{0.0, 0.0, 0.0}, {1.0, 1.3, 1.0}};

        if(blockId == 213) aabb = customMagmaAABB;
    }
};