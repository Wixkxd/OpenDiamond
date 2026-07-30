#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;
namespace mc { class DataInputStream; }

class MCAntiCrashSkin : public OpenDToggleModule
{
public:
    MCAntiCrashSkin(OpenD *opend);

    static void ApplyHook(bool enable,
        unsigned int hookBegin,
        unsigned int hookEnd,
        void (*newFunc)());

    static void ReadPNGData(mc::DataInputStream *input, char *&buffer, unsigned int &textureSize);

    static void TextureAndGeometryPacket_read();
    static void TexturePacket_read();
    
    void Main() override;
};
