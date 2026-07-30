#pragma once

#include "../../../network/packet/Packet.hpp"
#include "../../..//internal/boost/shared_ptr.hpp"
#include "../../..//entity/Entity.hpp"

namespace mc{
    class ServerboundMoveVehiclePacket : public Packet{
        public:
        static Packet* __ct(mc_boost::shared_ptr<Entity> arg0)
        {
            return ((Packet*(*)(void*, mc_boost::shared_ptr<Entity>))0x28ADBC0)(nullptr, arg0);
        }
    };
}