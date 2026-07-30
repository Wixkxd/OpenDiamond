#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"
#include "../../../internal/boost/shared_ptr.hpp"
#include "../../../entity/Entity.hpp"

namespace mc{
    class ServerboundPlayerCommandPacket : public Packet{
        public:
        enum class Action{
            startSneaking = 0,
            stopSneaking = 1,
            leaveBed = 2,
            startSprinting = 3,
            stopSprinting = 4,
            startJumpWithHorse = 5,
            stopJumpWithHorse = 6,
            openHorseInventory = 7,
            startFlyingWithElytra = 8,
            startSwim = 9,
            stopSwim = 10,
            startRiptide = 11,
            stopRiptide = 12,
        };
        static Packet* __ct(void *ptr, mc_boost::shared_ptr<Entity> entity, Action action)
        {
            return ((Packet*(*)(void*, mc_boost::shared_ptr<Entity>, Action))0x028AF170)(ptr, entity, action);
        }
        static Packet* __ct(void *ptr, mc_boost::shared_ptr<Entity> entity, Action action, int32_t arg2)
        {
            return ((Packet*(*)(void*, mc_boost::shared_ptr<Entity>, Action, int32_t))0x28AF284)(ptr, entity, action, arg2);
        }
    };
    class OB_ServerboundPlayerCommandPacket : public OB_Packet{
        public:
        enum class Action{
            startSneaking = 0,
            stopSneaking = 1,
            leaveBed = 2,
            startSprinting = 3,
            stopSprinting = 4,
            startJumpWithHorse = 5,
            stopJumpWithHorse = 6,
            openHorseInventory = 7,
            startFlyingWithElytra = 8,
            startSwim = 9,
            stopSwim = 10,
            startRiptide = 11,
            stopRiptide = 12,
        };
        static OB_Packet* __ct(void *ptr, mc_boost::shared_ptr<Entity> entity, Action action)
        {
            return ((OB_Packet*(*)(void*, mc_boost::shared_ptr<Entity>, Action))(0x028AF170))(ptr, entity, action);
        }
        static OB_Packet* __ct(void *ptr, mc_boost::shared_ptr<Entity> entity, Action action, int32_t arg2)
        {
            return ((OB_Packet*(*)(void*, mc_boost::shared_ptr<Entity>, Action, int32_t))(0x28AF284))(ptr, entity, action, arg2);
        }
    };
}