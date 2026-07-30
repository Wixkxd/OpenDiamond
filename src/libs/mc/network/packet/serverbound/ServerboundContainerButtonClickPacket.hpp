#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundContainerButtonClickPacket{
        public:
        static Packet* __ct(int arg0, int arg1)
        {
            return ((Packet*(*)(void*, int, int))0x28AA6A0)(nullptr, arg0, arg1);
        }
    };
}