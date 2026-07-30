#pragma once

#include <algorithm>
#include <mutex>
#include <utility>
#include <vector>

#include <libs/hook/ReplaceFunc.hpp>

#include <coreinit/thread.h>

#include <libs/mc/client/sound/SoundSource.hpp>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/std/vector.hpp>
#include <libs/mc/util/InteractionHand.hpp>
#include <libs/mc/util/not_null_ptr.hpp>

#include "MCHookEventMacro.h"

namespace mc
{

class AABB;
class Block;
class BlockEntity;
class BlockEntityRenderDispatcher;
class BlockPos;
class BlockRenderer;
class BlockState;
class ChestBlockEntity;
class ClientboundPlayerPositionPacket;
class ClientboundSoundPacket;
class ClientPacketListener;
class CraftItemPacket;
class Culler;
class DamageSource;
class Direction;
class DisconnectPacket;
class DoorBlock;
class Enchantment;
class Entity;
class ElementStorage;
class Explosion;
class FJ_Cursor;
class Font;
class FoodData;
class HitResult;
class ItemEntity;
class ItemInstance;
class IUI_StartGame;
class Level;
class LevelChunk;
class LevelRenderer;
class LevelSource;
class LivingEntity;
class LocalPlayer;
class MultiPlayerGameMode;
class MultiPlayerLevel;
class Packet;
class Player;
class ServerboundContainerClickPacket;
class ServerboundContainerClosePacket;
class ServerboundInteractPacket;
class ServerboundMovePlayerPosPacket;
class ServerboundPlayerActionPacket;
class ServerboundUseItemOnPacket;
class ServerboundUseItemPacket;
class ServerGamePacketListenerImpl;
class ServerPlayer;
class ServerPlayerGameMode;
class SignBlockEntity;
class Snowball;
class SoundEvent;
class TextureAtlasSprite;
class TradeItemPacket;
class UIScene_LoadCreateJoinMenu;

} // namespace mc

namespace nn
{

class CPlatformNetworkManagerNintendo;
class NQRNetworkPlayer;
class NQRNetworkManager_WiiU;

} // namespace nn

class MCHookEvent
{
public:
    #include "../MCHookEvents.hpp"

protected:
    static std::vector<MCHookEvent *> hookEvents;
    static inline std::mutex hookEventsMtx;
    const char *hookEventHandlerName{nullptr};

public:
    inline MCHookEvent()
    {
        std::lock_guard<std::mutex> lock(hookEventsMtx);
        hookEvents.emplace_back(this);
    }

    inline ~MCHookEvent()
    {
        std::lock_guard<std::mutex> lock(hookEventsMtx);
        auto it = std::find(hookEvents.begin(), hookEvents.end(), this);

        if (it != hookEvents.end())
        {
            hookEvents.erase(it);
        }
    }

    static inline std::vector<MCHookEvent *> &RetrieveHandlers() { return hookEvents; };
    static inline std::vector<MCHookEvent *> RetrieveHandlersSnapshot()
    {
        std::lock_guard<std::mutex> lock(hookEventsMtx);
        return hookEvents;
    };
};
