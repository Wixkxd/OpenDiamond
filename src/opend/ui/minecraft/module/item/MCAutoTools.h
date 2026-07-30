#pragma once
#include <utils/VPadInput.h>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/enchantment/Rarity.hpp>
#include <libs/mc/enchantment/Enchantment.hpp>
#include <libs/mc/enchantment/Enchantments.hpp>
#include <libs/mc/enchantment/EnchantmentHelper.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/world/gamemode/MultiPlayerGameMode.hpp>
#include <libs/mc/util/HitResult.hpp>

#include "../../define/MCIsHostInMiniGame.h"

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAutoTools : public OpenDToggleModule
{
public:
    inline MCAutoTools(OpenD *opend)
        : OpenDToggleModule(opend, ("AutoTools"), OPEN_D_MESSAGE_ITEM_AUTO_TOOLS, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;
        
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;

        mc::Level *level = me->level;
        if (!level)
            return;

        if (IsEnable() && mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_ACTION) && !operation_prohibited && !MC_IS_HOST_IN_MINI_GAME)
        {
            mc::HitResult::Type hitType = minecraft->hitResult->typeOfHit;

            int slot = -1;

            if (hitType == mc::HitResult::Type::BLOCK && !minecraft->gameModes[0]->isCreative())
            {
                mc::Block *block = level->getBlock(minecraft->hitResult->blockPos);
                if (!block)
                    return;

                mc::BlockState *blockState = block->invoke_getBlockState(0);
                if (!blockState)
                    return;

                slot = getBestSlot(me, blockState);
            }

            if (slot != -1)
                me->inventory->currentItem = slot;
        }
    }
    
    static inline float getEnchantLvl(mc_boost::shared_ptr<mc::ItemInstance> item)
    {
        int lvl = 0;
        lvl += mc::EnchantmentHelper::getItemEnchantmentLevel(mc::Enchantments::EFFICIENCY, item);
        return lvl * 0.5f;
    }

    static inline int getBestSlot(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, mc::BlockState *blockState)
    {
        int bestSlot = -1;
        float bestSpeed = 1.0f;

        for (int slot = 0; slot < 9; slot++)
        {
            mc::not_null_ptr<mc::ItemInstance> item(me->inventory->getItem(slot));
            if (item->isEmpty())
                continue;

            float speed = item->getDestroySpeed(blockState) + (item->isEnchanted() ? getEnchantLvl(item) : 0);

            if (speed > bestSpeed)
            {
                bestSpeed = speed;
                bestSlot = slot;
            }
        }

        return bestSlot;
    }
};