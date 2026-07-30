#pragma once

#include <cstdint>
#include "../../../internal/std/string.hpp"
#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundCustomPayloadPacket : public Packet{
        public:
        static Packet* __ct(const mstd::wstring &arg0, /* arrayWithLength__tm__3_Uc */ int arg1)
        {
            return ((Packet*(*)(void*, const mstd::wstring&, int))0x28ABBCC)(nullptr, arg0, arg1);
        }
    };
}