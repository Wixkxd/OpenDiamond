#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"
#include "../../../internal/boost/shared_ptr.hpp"
#include "../../../item/ItemInstance.hpp"

namespace mc
{

class InteractionObject
{
public:
    enum class NameData
    {
        unk,
    };
};

class ClientboundContainerOpenPacket : public Packet
{
public:
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;

    static ClientboundContainerOpenPacket* __ct(ClientboundContainerOpenPacket *this__)
    {
        return ((ClientboundContainerOpenPacket*(*)(ClientboundContainerOpenPacket*))0x021D4854)(this__);
    }
    static ClientboundContainerOpenPacket* __ct(ClientboundContainerOpenPacket *this__, int arg1, int arg2, InteractionObject::NameData arg3, int arg4, int arg5)
    {
        return ((ClientboundContainerOpenPacket*(*)(ClientboundContainerOpenPacket*, int, int, InteractionObject::NameData, int, int))0x021D4EC4)(this__, arg1, arg2, arg3, arg4, arg5);
    }
};

class OB_ClientboundContainerOpenPacket : public OB_Packet
{
public:
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;

    static OB_ClientboundContainerOpenPacket* __ct(OB_ClientboundContainerOpenPacket *this__)
    {
        return ((OB_ClientboundContainerOpenPacket*(*)(OB_ClientboundContainerOpenPacket*))0x021D4854)(this__);
    }
    static OB_ClientboundContainerOpenPacket* __ct(OB_ClientboundContainerOpenPacket *this__, int arg1, int arg2, InteractionObject::NameData arg3, int arg4, int arg5)
    {
        return ((OB_ClientboundContainerOpenPacket*(*)(OB_ClientboundContainerOpenPacket*, int, int, InteractionObject::NameData, int, int))0x021D4EC4)(this__, arg1, arg2, arg3, arg4, arg5);
    }

    static OB_ClientboundContainerOpenPacket* __ct_crash(OB_ClientboundContainerOpenPacket *this__)
    {
        auto p = ((OB_ClientboundContainerOpenPacket*(*)(OB_ClientboundContainerOpenPacket*))0x021D4854)(this__);

        p->field_0x18 = 0xFFFFFFFF;
        p->field_0x1C = 0xFFFFFFFF;
        p->field_0x20 = 0xFFFFFFFF;
        p->field_0x24 = 0xFFFFFFFF;
        return p;
    }
};
}