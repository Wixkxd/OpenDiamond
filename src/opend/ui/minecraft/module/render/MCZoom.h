#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCZoom : public OpenDToggleModule
{
    int zoom = 80;
    bool isZoomExecuted = false;

public:
    inline MCZoom(OpenD *opend)
        : OpenDToggleModule(opend, ("Zoom"), OPEN_D_MESSAGE_RENDER_ZOOM, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderInt("zoom", &zoom, 0, 100);

        InsertConfig("zoom", zoom);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        zoom = GetConfig("zoom", zoom);
    }

    inline void Main() override
    {
        if(IsEnable()){
            *(float*)0x10B831A0 = 0.5f - (float(zoom) / 200.0f);
            kernel_write_value(0x02F6F780, 0x3CC010B8); //lis r6, 0x10B8
            kernel_write_value(0x02F6F78C, 0xC16631A0); //lfs f11, 0x31A0(r6)
            *(float*)0x10B831A4 = 0.0f;
            kernel_write_value(0x030FCB1C, 0x3D6010B8); //lis r11, 0x10B8
            kernel_write_value(0x030FCB20, 0xC00B31A4); //lfs f0, 0x31A4(r11)
        }
        else if(!(opend->getToggleModule().count("ChangeFov") && opend->getToggleModule().at("ChangeFov")->IsEnable())){
            *(float*)0x10B831A0 = 0.5f;
            kernel_write_value(0x02F6F780, 0x3CC010B8); //lis r6, 0x10B8
            kernel_write_value(0x02F6F78C, 0xC16631A0); //lfs f11, 0x31A0(r6)
            *(float*)0x10B831A4 = 0.1f;
            kernel_write_value(0x030FCB1C, 0x3D6010B8); //lis r11, 0x10B8
            kernel_write_value(0x030FCB20, 0xC00B31A4); //lfs f0, 0x31A4(r11)
        }
        DisableActive();

    }
};