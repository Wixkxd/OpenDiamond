#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"
#include "../../../internal/std/string.hpp"

namespace mc{
    class ServerboundPreLoginPacket{
        public:
        static Packet* __ct(const mstd::wstring &arg0)
        {
            return ((Packet*(*)(void*, const mstd::wstring&))0x28AFC9C)(nullptr, arg0);
        }
    };
}