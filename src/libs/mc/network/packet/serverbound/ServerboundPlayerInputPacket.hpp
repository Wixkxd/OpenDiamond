#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundPlayerInputPacket : public Packet{
        public:
        static Packet* __ct(float arg0, float arg1, bool arg2, bool arg3)
        {
            return ((Packet*(*)(void*, float, float, bool, bool))0x28AF754)(nullptr, arg0, arg1, arg2, arg3);
        }
    };
}