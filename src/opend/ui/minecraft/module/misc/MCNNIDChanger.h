#pragma once

#include <string>

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>
#include <utils/strUtils.h>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCNNIDChanger : public OpenDToggleModule
{
    char nnid[64]{};
    wchar_t originNNid[0xA0]{};

    static inline bool IsProfilePointerValid(mc::CProfile *profile)
    {
        uintptr_t ptr = reinterpret_cast<uintptr_t>(profile);
        return ptr >= 0x10000000 && ptr < 0x20000000;
    }

    static inline bool IsProfileDetailsPointerValid(mc::CProfile::PROFILE_DETAILS *details)
    {
        uintptr_t ptr = reinterpret_cast<uintptr_t>(details);
        return ptr >= 0x10000000 && ptr < 0x20000000;
    }

    static inline mc::CProfile *GetClientProfile()
    {
        mc::CProfile *profile = mc::CProfile::getInstance();
        return IsProfilePointerValid(profile) ? profile : nullptr;
    }

    static inline mc::CProfile *GetGameProfile()
    {
        mc::CProfile *profile = *(mc::CProfile **) 0x109CED18_IA;
        if (!IsProfilePointerValid(profile))
            return nullptr;

        if (!IsProfileDetailsPointerValid(profile->getProfileDetails()))
            return nullptr;

        return profile;
    }

    static inline void CopyWideBounded(wchar_t *dst, size_t dstCount, const wchar_t *src)
    {
        if (!dst || dstCount == 0)
            return;

        if (!src)
        {
            dst[0] = L'\0';
            return;
        }

        size_t i = 0;
        for (; i + 1 < dstCount && src[i]; ++i)
            dst[i] = src[i];
        dst[i] = L'\0';
    }

    inline void setNNID(const char *src)
    {
        if (!src)
            return;

        std::wstring wstr = UTF8ToUCS2(src);
        if (wstr.size() >= 0xA0)
            wstr.resize(0x9F);

        if (mc::CProfile *clientProfile = GetClientProfile())
            clientProfile->setNNID(wstr.c_str());

        mc::CProfile *gameProfile = GetGameProfile();
        if (gameProfile && gameProfile != GetClientProfile())
            gameProfile->setNNID(wstr.c_str());
    }
public:
    MCNNIDChanger(OpenD *opend)
        : OpenDToggleModule(opend, ("NNIDChanger"), OPEN_D_MESSAGE_MISC_NNID_CHANGER, OPEN_D_TEXTURE_NULL)
    {
        if (mc::CProfile *profile = GetClientProfile())
            CopyWideBounded(originNNid, sizeof(originNNid) / sizeof(originNNid[0]), profile->getNNID());
        else if (mc::CProfile *profile = GetGameProfile())
            CopyWideBounded(originNNid, sizeof(originNNid) / sizeof(originNNid[0]), profile->getNNID());
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        if(GHUI::InputText("NNID", nnid, 64))
        {
            if(IsEnable()) setNNID(nnid);
            InsertConfig("nnid", std::string(nnid));
        }
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        std::string savedNnid = GetConfig("nnid", UCS2ToUTF8(originNNid));
        strncpy(nnid, savedNnid.c_str(), sizeof(nnid) - 1);
        nnid[sizeof(nnid) - 1] = '\0';
    }

    inline void Main() override
    {
        if (!IsActive()) return;
        setNNID(IsEnable() ? nnid : UCS2ToUTF8(originNNid).c_str());
        DisableActive();
    }
};
