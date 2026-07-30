#pragma once

#include <cstdint>
#include "../../../entity/player/PlayerUID.hpp"
#include "../../../network/packet/Packet.hpp"
#include "../../../internal/boost/shared_ptr.hpp"
#include "../../../item/ItemInstance.hpp"

namespace mc {
    class Player;

    class ClientboundAddPlayerPacket : public Packet {
    public:
        static ClientboundAddPlayerPacket* __ct(ClientboundAddPlayerPacket *this__)
        {
            return ((ClientboundAddPlayerPacket*(*)(ClientboundAddPlayerPacket*))0x021D0FCC)(this__);
        }

        static ClientboundAddPlayerPacket* __ct(
            ClientboundAddPlayerPacket *this__, mc_boost::shared_ptr<Player> player, PlayerUID uid, PlayerUID suid, int unk0, int unk1, int unk2, int unk3, int unk4, int unk5
        ){
            return ((ClientboundAddPlayerPacket*(*)(ClientboundAddPlayerPacket*, mc_boost::shared_ptr<Player>*, PlayerUID, PlayerUID, int, int, int, int, int, int))0x021D0FCC)
            (this__, &player, uid , suid, unk0, unk1, unk2, unk3, unk4, unk5);
        }

        void handle(PacketListener *listener) {
            return ((void(*)(ClientboundAddPlayerPacket*, PacketListener*))0x021D1F3C)(this, listener);
        }
    };
}