#pragma once

#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/std/vector.hpp>
#include "Packet.hpp"

namespace mc
{

class DataInputStream;
class DataOutputStream;
class DLCSkinFile;
class PacketListener;
class SKIN_BOX;

class TextureAndGeometryPacket : public Packet
{
public:
    unsigned int field_0x10;
    unsigned int field_0x14;
    mstd::wstring textureName;
    int field7_0x38;
    char *buffer;
    unsigned int textureSize;
    SKIN_BOX **field10_0x44;
    unsigned int field11_0x48;
    float field12_0x4c;
    float field13_0x50;
    float field14_0x54;
    float field15_0x58;
    float field16_0x5c;
    float field17_0x60;
    float field_0x64;
    float field_0x68;
    float field_0x6C;
    float field_0x70;
    float field_0x74;
    float field_0x78;
    float field_0x7C;
    float field_0x80;
    float field_0x84;
    float field27_0x88;
    float field28_0x8c;
    int field29_0x90;
    int field30_0x94;
    int field31_0x98;
    unsigned int field_0x9C;

    static void create()
    {
        ((void(*)())0x027C2E58)();
    }
    static TextureAndGeometryPacket *__ct(TextureAndGeometryPacket *ptr)
    {
        return ((TextureAndGeometryPacket*(*)(TextureAndGeometryPacket*))0x0299FFDC)(ptr);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(TextureAndGeometryPacket*,bool))0x029A0104)(this, disposing);
    }
    static TextureAndGeometryPacket *__ct(TextureAndGeometryPacket *ptr, const mstd::wstring &arg2, unsigned char *arg3, unsigned int arg4)
    {
        return ((TextureAndGeometryPacket*(*)(TextureAndGeometryPacket*,const mstd::wstring&,unsigned char*,unsigned int))0x029A08E0)(ptr, arg2, arg3, arg4);
    }
    static TextureAndGeometryPacket *__ct(TextureAndGeometryPacket *ptr, const mstd::wstring &arg2, unsigned char *arg3, unsigned int arg4, DLCSkinFile *arg5)
    {
        return ((TextureAndGeometryPacket*(*)(TextureAndGeometryPacket*,const mstd::wstring&,unsigned char*,unsigned int,DLCSkinFile*))0x029A0B7C)(ptr, arg2, arg3, arg4, arg5);
    }
    static TextureAndGeometryPacket *__ct(TextureAndGeometryPacket *ptr, const mstd::wstring &arg2, unsigned char *arg3, unsigned int arg4, mstd::vector<SKIN_BOX*> *arg5, MC_UNDEFINED_TYPE(_SkinAdjustments) arg6)
    {
        return ((TextureAndGeometryPacket*(*)(TextureAndGeometryPacket*,const mstd::wstring&,unsigned char*,unsigned int,mstd::vector<SKIN_BOX*>*,MC_UNDEFINED_TYPE(_SkinAdjustments)))0x029A0EF4)(ptr, arg2, arg3, arg4, arg5, arg6);
    }
    void handle(PacketListener *arg1)
    {
        ((void(*)(TextureAndGeometryPacket*,PacketListener*))0x029A127C)(this, arg1);
    }
    void read(DataInputStream *arg1)
    {
        ((void(*)(TextureAndGeometryPacket*,DataInputStream*))0x029A1468)(this, arg1);
    }
    void write(DataOutputStream *arg1)
    {
        ((void(*)(TextureAndGeometryPacket*,DataOutputStream*))0x029A184C)(this, arg1);
    }
    void getEstimatedSize()
    {
        ((void(*)(TextureAndGeometryPacket*))0x029A1BB8)(this);
    }
    void getPacketId()
    {
        ((void(*)(TextureAndGeometryPacket*))0x02A0F874)(this);
    }
};
MC_CHECK_SIZE(TextureAndGeometryPacket, 0xA0);

} // namespace mc
