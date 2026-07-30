#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class TexturePacket : public Packet
{
public:
    unsigned int field_0x10;
    unsigned int field_0x14;
    mstd::wstring textureName;
    char *buffer;
    unsigned int textureSize;

    static void create()
    {
        ((void(*)())0x027C1A90)();
    }
    static TexturePacket *__ct(TexturePacket *ptr)
    {
        return ((TexturePacket*(*)(TexturePacket*))0x0299F94C)(ptr);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(TexturePacket*,bool))0x0299FA58)(this, disposing);
    }
    static TexturePacket *__ct(TexturePacket *ptr, const mstd::wstring &arg2, unsigned char *arg3, unsigned int arg4)
    {
        return ((TexturePacket*(*)(TexturePacket*,const mstd::wstring&,unsigned char*,unsigned int))0x0299FB3C)(ptr, arg2, arg3, arg4);
    }
    void handle(PacketListener *arg1)
    {
        ((void(*)(TexturePacket*,PacketListener*))0x0299FC24)(this, arg1);
    }
    void read(DataInputStream *arg1)
    {
        ((void(*)(TexturePacket*,DataInputStream*))0x0299FE10)(this, arg1);
    }
    void write(DataOutputStream *arg1)
    {
        ((void(*)(TexturePacket*,DataOutputStream*))0x0299FF30)(this, arg1);
    }
    void getEstimatedSize()
    {
        ((void(*)(TexturePacket*))0x0299FFD4)(this);
    }
    void getPacketId()
    {
        ((void(*)(TexturePacket*))0x02A0F86C)(this);
    }
};
MC_CHECK_SIZE(TexturePacket, 0x40);

} // namespace mc
