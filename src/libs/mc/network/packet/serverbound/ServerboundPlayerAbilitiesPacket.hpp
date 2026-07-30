#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundPlayerAbilitiesPacket : public Packet{
        public:
        static Packet* __ct(int /* Abilities */ arg0)
        {
            return ((Packet*(*)(void*, int))0x28AE600)(nullptr, arg0);
        }
    };
}