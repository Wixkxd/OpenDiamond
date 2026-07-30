#pragma once

#include <OpenDiamondConfig.h>
#include <libs/hook/ReplaceFunc.hpp>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCVoiceChanger : public OpenDToggleModule
{
    float pitch = 0.5f;

    static float voicePitch;
    hook::ReplaceFunc<unsigned int, unsigned int, unsigned int, unsigned int, unsigned int> sndMicDevice_RSMP32to8HookObj;

    static unsigned int sndMicDevice_RSMP32to8Hook(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
    {
        float pitchFactor = voicePitch + 1;
        unsigned int uVar1 = 0;
        unsigned int iVar2 = 0;
        short *puVar3 = nullptr;
        short *puVar5 = nullptr;
        float fIndex = 0.0f;

        if (param_3 < 1 || pitchFactor <= 0.0f)
        {
            return uVar1;
        }

        puVar5 = (short *) (param_4);
        puVar3 = (short *) (param_2);

        while (iVar2 < param_3)
        {
            int srcIndex = static_cast<int>(fIndex) * 2; // Calculate the source index based on pitchFactor
            puVar5[uVar1] = puVar3[srcIndex];

            uVar1++;
            fIndex += pitchFactor; // Increment by the pitch factor
            iVar2 = static_cast<unsigned int>(fIndex);
        }

        return uVar1;
    }

public:
    MCVoiceChanger(OpenD *opend)
        : OpenDToggleModule(opend, ("VoiceChanger"), OPEN_D_MESSAGE_MISC_VOICE_CHANGER, OPEN_D_TEXTURE_NULL)
    {
        sndMicDevice_RSMP32to8HookObj.init();
        sndMicDevice_RSMP32to8HookObj.replace(0x0349ebb8, sndMicDevice_RSMP32to8Hook);
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat("pitch", &pitch, 0.5f, 1.5f);

        InsertConfig("pitch", pitch);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        pitch = GetConfig("pitch", 0.5f);
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            voicePitch = pitch;
        }
        else if (IsActive())
        {
            voicePitch = 1.0f;
        }
        DisableActive();
    }
};