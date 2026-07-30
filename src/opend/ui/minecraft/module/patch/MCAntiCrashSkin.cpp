#include "MCAntiCrashSkin.h"

#include <libs/mc/network/packet/TextureAndGeometryPacket.hpp>
#include <libs/mc/network/packet/TexturePacket.hpp>
#include <libs/mc/client/stream/DataInputStream.hpp>
#include <libs/hook/Patch.h>
#include <libs/barista/instruction.h>
#include <utils/kernel.hpp>

MCAntiCrashSkin::MCAntiCrashSkin(OpenD *opend)
    : OpenDToggleModule(opend, ("AntiCrashSkin"), OPEN_D_MESSAGE_PATCH_ANTI_CRASH_SKIN, OPEN_D_TEXTURE_NULL)
{
}

void MCAntiCrashSkin::ApplyHook(bool enable,
    unsigned int hookBegin,
    unsigned int hookEnd,
    void (*newFunc)())
{
    static std::unordered_map<unsigned int, unsigned int> defaultInstr;
    static std::unordered_map<unsigned int, unsigned int> replacedInstr;

    if (enable)
    {
        if (replacedInstr[hookBegin] == 0)
        {
            if (defaultInstr[hookBegin] == 0)
                defaultInstr[hookBegin] = *(unsigned int *) hookBegin;

            using namespace barista;
            hook::Patch::injectInstruction((void *) hookBegin, new unsigned int[] {
                STWU(r1, {-0x10, r1}).encode(),
                MFLR(r0).encode(),
                STW(r0, {0x14, r1}).encode(),

                LIS(r12, ((unsigned int) newFunc >> 16) & 0xFFFF).encode(),
                ORI(r12, r12, (unsigned int) newFunc & 0xFFFF).encode(),
                MTCTR(r12).encode(),
                BCTRL().encode(),

                LWZ(r0, {0x14, r1}).encode(),
                MTLR(r0).encode(),
                ADDI(r1, r1, 0x10).encode()
            }, sizeof(unsigned int[10]));

            replacedInstr[hookBegin] = *(unsigned int *) hookBegin;
        }
        else
        {
            kernel_write_value(hookBegin, replacedInstr[hookBegin]);
        }

        const unsigned int hookBegin_0x4 = hookBegin + 0x4;
        static std::unordered_map<unsigned int, unsigned int> jumpBackup;
        jumpBackup[hookBegin_0x4] = *(unsigned int *) hookBegin_0x4;
        kernel_write_value(hookBegin_0x4, barista::B(hookEnd - hookBegin_0x4).encode());
    }
    else
    {
        if (defaultInstr[hookBegin] != 0)
            kernel_write_value(hookBegin, defaultInstr[hookBegin]);
        const unsigned int hookBegin_0x4 = hookBegin + 0x4;
        kernel_write_value(hookBegin_0x4, *(unsigned int *) hookBegin_0x4);
    }
}

void MCAntiCrashSkin::ReadPNGData(mc::DataInputStream *input, char *&buffer, unsigned int &textureSize)
{
    std::vector<char> data;
    data.reserve(0x10000);

    for (int i = 0; i < 8; ++i)
        data.push_back(input->invoke_readByte());

    char type[4];
    do
    {
        uint32_t length = 0;
        for (int i = 0; i < 4; ++i)
            length = (length << 8) | static_cast<unsigned char>(input->invoke_readByte());

        for (int i = 0; i < 4; ++i)
            type[i] = input->invoke_readByte();

        data.push_back((length >> 24) & 0xFF);
        data.push_back((length >> 16) & 0xFF);
        data.push_back((length >> 8) & 0xFF);
        data.push_back(length & 0xFF);

        data.insert(data.end(), type, type + 4);

        for (uint32_t i = 0; i < length; ++i)
            data.push_back(input->invoke_readByte());

        for (int i = 0; i < 4; ++i)
            data.push_back(input->invoke_readByte());
    }
    while (std::memcmp(type, "IEND", 4) != 0);

    buffer = ((char*(*)(unsigned int))0x0382ABC0)(data.size()); // __nwa
    std::memcpy(buffer, data.data(), data.size());
}

void MCAntiCrashSkin::TextureAndGeometryPacket_read()
{
    register mc::TextureAndGeometryPacket *this_ asm("r29");
    register mc::DataInputStream *input asm("r30");
    
    this_->textureSize = input->invoke_readShort();
    
    if (this_->textureSize != 0)
        ReadPNGData(input, this_->buffer, this_->textureSize);
}

void MCAntiCrashSkin::TexturePacket_read()
{
    register mc::TexturePacket *this_ asm("r28");
    register mc::DataInputStream *input asm("r29");

    this_->textureSize = input->invoke_readShort();
    
    if (this_->textureSize != 0)
        ReadPNGData(input, this_->buffer, this_->textureSize);
}

void MCAntiCrashSkin::Main()
{
    if (IsActive())
    {
        // anti crash skin
        constexpr unsigned int HOOK_READ_SKIN_REPLACE_BEGIN = 0x029A150C;
        constexpr unsigned int HOOK_READ_SKIN_REPLACE_END = 0x029A1574;
        ApplyHook(IsEnable(), HOOK_READ_SKIN_REPLACE_BEGIN, HOOK_READ_SKIN_REPLACE_END, TextureAndGeometryPacket_read);
        
        // anti crash cape
        constexpr unsigned int HOOK_READ_CAPE_REPLACE_BEGIN = 0x0299FE8C;
        constexpr unsigned int HOOK_READ_CAPE_REPLACE_END = 0x0299FF10;
        ApplyHook(IsEnable(), HOOK_READ_CAPE_REPLACE_BEGIN, HOOK_READ_CAPE_REPLACE_END, TexturePacket_read);
    }
    DisableActive();
}
