#pragma once

#include "../../../network/packet/Packet.hpp"

namespace mc{
    class ServerboundChatAutoCompletePacket : public Packet{
        public:
        static Packet* __ct()
        {
            return ((Packet*(*)(void*))0x28A9270)(nullptr);
        }
    };
}