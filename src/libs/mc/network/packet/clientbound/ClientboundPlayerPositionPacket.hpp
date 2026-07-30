#pragma once

#include <cstdint>
#include <libs/mc/internal/common.h>
#include <libs/mc/network/packet/Packet.hpp>


namespace mc
{

class Vec3;

class ClientboundPlayerPositionPacket : public Packet
{
public:
    unsigned int field_0x10;
    unsigned int field_0x14;
    Vec3 pos;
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

    static ClientboundPlayerPositionPacket* __ct(ClientboundPlayerPositionPacket *this__, double x, double y, double z, float rot_x, float rot_y)
    {
        return ((ClientboundPlayerPositionPacket*(*)(ClientboundPlayerPositionPacket*, double, double, double, float, float, void*, int))0x021CC4D4)
            (this__, x, y, z, rot_y, rot_x, nullptr, 0);
    }
};
MC_CHECK_SIZE(ClientboundPlayerPositionPacket, 0x58);

class OB_ClientboundPlayerPositionPacket : public OB_Packet
{
public:
    unsigned int field_0x10;
    unsigned int field_0x14;
    Vec3 pos;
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

    static OB_ClientboundPlayerPositionPacket* __ct(OB_ClientboundPlayerPositionPacket *this__, double x, double y, double z, float rot_x, float rot_y)
    {
        return ((OB_ClientboundPlayerPositionPacket*(*)(OB_ClientboundPlayerPositionPacket*, double, double, double, float, float, void*, int))0x021CC4D4)
            (this__, x, y, z, rot_y, rot_x, nullptr, 0);
    }
};
MC_CHECK_SIZE(OB_ClientboundPlayerPositionPacket, 0x58);

}
