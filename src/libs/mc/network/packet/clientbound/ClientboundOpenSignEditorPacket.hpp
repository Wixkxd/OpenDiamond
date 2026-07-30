#pragma once

#include "../Packet.hpp"
#include "../../../util/BlockPos.hpp"

namespace mc {

class ClientboundOpenSignEditorPacket : public Packet {
public:

    static inline ClientboundOpenSignEditorPacket *__ct(ClientboundOpenSignEditorPacket *ptr, BlockPos *blockPos) {
        return ((ClientboundOpenSignEditorPacket*(*)(ClientboundOpenSignEditorPacket*, BlockPos*))0x021e76ec)(ptr, blockPos);
    }

};

class OB_ClientboundOpenSignEditorPacket : public OB_Packet {
public:

    static inline OB_ClientboundOpenSignEditorPacket *__ct(OB_ClientboundOpenSignEditorPacket *ptr, BlockPos_OB *blockPos) {
        return ((OB_ClientboundOpenSignEditorPacket*(*)(OB_ClientboundOpenSignEditorPacket*, BlockPos_OB*))0x021e76ec)(ptr, blockPos);
    }

};

}