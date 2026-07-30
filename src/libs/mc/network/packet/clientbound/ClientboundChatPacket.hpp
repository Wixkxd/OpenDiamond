#pragma once

#include "../../../network/packet/Packet.hpp"
#include <libs/mc/internal/std/vector.hpp>
#include <libs/mc/internal/std/string.hpp>

namespace mc {

    class ClientboundChatPacket : public Packet{
    public:
        enum class EChatPacketMessage {
            unk_0
        };

        ClientboundChatPacket(const mstd::wstring &msg, ClientboundChatPacket::EChatPacketMessage eChatPacketMessage, int unk_i0)
        {
            __ct(this, msg, eChatPacketMessage, unk_i0);
        }
        
        ~ClientboundChatPacket()
        {
            __dt(this);
        }

        mstd::vector<mstd::wstring > str_v;
        unsigned int field_0x20;
        unsigned int field_0x24;
        unsigned int field_0x28;
        unsigned int field_0x2C;
        unsigned int field_0x30;
        unsigned int field_0x34;
        unsigned int field_0x38;
        unsigned int field_0x3C;
        unsigned int field_0x40;
        unsigned int field_0x44;
        unsigned int field_0x48;
        unsigned int field_0x4C;
        unsigned int field_0x50;
        unsigned int field_0x54;
        unsigned int field_0x58;
        unsigned int field_0x5C;
        unsigned int field_0x60;
        unsigned int field_0x64;

        static inline ClientboundChatPacket *__ct(ClientboundChatPacket *ptr, const mstd::wstring &msg, ClientboundChatPacket::EChatPacketMessage eChatPacketMessage, int unk_i0) {
            return ((ClientboundChatPacket*(*)(ClientboundChatPacket*, const mstd::wstring &, ClientboundChatPacket::EChatPacketMessage, int))0x21B7408)
            (ptr, msg, eChatPacketMessage, unk_i0);
        }
        static void __dt(ClientboundChatPacket *this__, bool disposing = false)
        {
            return ((void(*)(ClientboundChatPacket*, bool))0x022052b4)(this__, disposing);
        }
    };
    MC_CHECK_SIZE(ClientboundChatPacket, 0x68);
}