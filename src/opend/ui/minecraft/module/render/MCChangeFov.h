#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCChangeFov : public OpenDToggleModule
{
    int fov = 50;
    bool isChangeFovExecuted = false;

public:
    inline MCChangeFov(OpenD *opend)
        : OpenDToggleModule(opend, ("ChangeFov"), OPEN_D_MESSAGE_RENDER_CHANGE_FOV, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderInt("fov", &fov, 0, 100);

        InsertConfig("fov", fov);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);

        fov = GetConfig("fov", fov);
    }

    inline void Main() override
    {
        if(opend->getToggleModule().count("Zoom") && opend->getToggleModule().at("Zoom")->IsEnable()) return;
        *(float *)0x10B831A0 = IsEnable() ? 0.5f + (float(fov) / 200.0f) : 0.5f;
        kernel_write_value(0x02F6F780, 0x3CC010B8); // lis r6, 0x10B8
        kernel_write_value(0x02F6F78C, 0xC16631A0); // lfs f11, 0x31A0(r6)
        *(float *)0x10B831A8 = IsEnable() ? *(float *)0x10B831A0 * 3.0f : 1.5f;
        kernel_write_value(0x030FCAFC, 0x3D8010B8); // lis r12, 0x10B8
        kernel_write_value(0x030FCB04, 0xC1AC31A8); // lfs f13, 0x31A8(r12)
        DisableActive();
    }
};