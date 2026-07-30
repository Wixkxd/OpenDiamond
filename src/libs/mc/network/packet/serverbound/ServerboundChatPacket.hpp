#pragma once

#include "../../..//internal/std/string.hpp"
#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundChatPacket : public Packet{
        public:
        static Packet* __ct(const mstd::wstring &arg0)
        {
            return ((Packet*(*)(void*, const mstd::wstring&))0x28A98DC)(nullptr, arg0);
        }
    };
}