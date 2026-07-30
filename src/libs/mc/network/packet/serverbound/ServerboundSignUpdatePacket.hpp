#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"
#include <mc/internal/boost/shared_ptr.hpp>
#include <mc/internal/std/string.hpp>
#include <mc/entity/player/LocalPlayer.hpp>
#include <mc/entity/Entity.hpp>
#include <mc/util/BlockPos.hpp>

namespace mc{
    class ServerboundSignUpdatePacket : public Packet{
        public:
        static Packet* __ct(BlockPos arg0, mstd::wstring arg1, bool arg2 = false){
            return ((Packet*(*)(void*, BlockPos, mstd::wstring, bool))0x28B14EC)(nullptr, arg0, arg1, arg2);
        }
        static void updateSign(mstd::wstring message){
            BlockPos pos = BlockPos(LocalPlayer::getInstance());

            mc_boost::shared_ptr<Packet> packet(ServerboundSignUpdatePacket::__ct(pos, message));
            ClientPacketListener::getInstance()->send(packet);
        }
    };
}