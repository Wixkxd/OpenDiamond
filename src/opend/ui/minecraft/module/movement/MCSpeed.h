#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/category/OpenDCategory.h"
#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCSpeed : public OpenDToggleModule, public MCHookEvent
{
    float speed = 1.0f;

    mc::LocalPlayer *me = nullptr;
    float originSpeed = 0.0f;

    mc::LocalPlayer *LivingEntity_travel_Hook_this__;

public:
    inline MCSpeed(OpenD *opend)
        : OpenDToggleModule(opend, ("Speed"), OPEN_D_MESSAGE_MOVEMENT_SPEED, OPEN_D_TEXTURE_NULL)
    {
        originSpeed = *(float *) IA(0x1066ACC8);
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderFloat("speed", &speed, 0.0f, 10.0f);

        InsertConfig("speed", speed);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        speed = GetConfig("speed", 1.0f);
    }

    inline void Main() override
    {
        me = mc::Minecraft::GetInstance()->thePlayer.get();
    }

    inline void LivingEntity_travel_Hook_GetArg(mc::LocalPlayer *this__, float, float, float) override
    {
        LivingEntity_travel_Hook_this__ = this__;
    }

    inline void LivingEntity_travel_Hook_BeginCall() override
    {
        if (me != LivingEntity_travel_Hook_this__)
            return;
        if (IsEnable())
            *(float *) 0x1066ACC8_IA = speed;
    }

    inline void LivingEntity_travel_Hook_EndCall() override
    {
        if (me != LivingEntity_travel_Hook_this__)
            return;
        *(float *) 0x1066ACC8_IA = originSpeed;
    }
};