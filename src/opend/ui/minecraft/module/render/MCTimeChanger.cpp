#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCTimeChanger.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/world/level/Level.hpp>

#include <utils/kernel.hpp>
#include <opend/ui/OpenD.h>

#include <cmath>

float MCTimeChanger::currentTimeOfDay = 0.0f;

MCTimeChanger::MCTimeChanger(OpenD *opend)
    : OpenDToggleModule(opend, ("TimeChanger"), OPEN_D_MESSAGE_RENDER_TIME_CHANGER, OPEN_D_TEXTURE_NULL)
    , timeOfDay(0.5f), moonPhase(-1)
{
}

void MCTimeChanger::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();

    { // Time
        std::string format = std::string("%d ") + opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_TIME_CHANGER_TICKS];
        int worldTime = fmod(timeOfDay * 24000.0f, 24000.0f) + 6000;
        if(GHUI::SliderInt("##Ticks", &worldTime, 0, 23999, format.c_str()))
            timeOfDay = ((worldTime - 6000) % 24000 / 24000.0);
    }
    
    { // Moon phase
        int moonPhaseTmp = moonPhase + 1;
        const char *items[] = {
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_TIME_CHANGER_DEFAULT],
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_TIME_CHANGER_FULL_MOON],
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_TIME_CHANGER_WANING_GIBBOUS],
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_TIME_CHANGER_LAST_QUARTER],
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_TIME_CHANGER_WANING_CRESCENT],
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_TIME_CHANGER_NEW_MOON],
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_TIME_CHANGER_WAXING_CRESCENT],
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_TIME_CHANGER_FIRST_QUARTER],
            opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_TIME_CHANGER_WAXING_GIBBOUS],
        };

        const char *label = opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_TIME_CHANGER_MOON_PHASE];
        GHUI::Combo(label, &moonPhaseTmp, items, GH_ARRAYSIZE(items));

        moonPhase = moonPhaseTmp - 1;
    }

    InsertConfig("time", timeOfDay);
    InsertConfig("moon_phase", moonPhase);
}

void MCTimeChanger::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);

    timeOfDay = GetConfig("time", 0.5f);
    moonPhase = GetConfig("moon_phase", -1);
    
    currentTimeOfDay = timeOfDay;
}

void MCTimeChanger::Main()
{
    const float targetTimeOfDay = GetTargetTimeOfDay();
    
    float prevTimeOfDay = currentTimeOfDay;

    float diff = targetTimeOfDay - currentTimeOfDay;

    if (diff > 0.5f)
        diff -= 1.0f;
    else if (diff < -0.5f)
        diff += 1.0f;

    constexpr float EASE_FACTOR = 0.2f;
    currentTimeOfDay = std::fmod(currentTimeOfDay + diff * EASE_FACTOR + 1.0f, 1.0f);
    
    if (IsActive())
    {
        if (IsEnable())
            ReplaceFunctions(true);
        DisableActive();
    }
    
    if (!IsEnable())
    {
        constexpr float THRESHOLD = 0.0001f;
        bool easingFinished =
            (std::abs(currentTimeOfDay - prevTimeOfDay) < THRESHOLD);
        
        if (easingFinished)
            ReplaceFunctions(false);
    }
}

void MCTimeChanger::ReplaceFunctions(bool enabled)
{
    if (enabled)
    {
        uint32_t ptr = (uint32_t) &Level_getTimeOfDay;
        uint16_t upper = (ptr >> 16) & 0xFFFF;
        uint16_t lower = ptr & 0xFFFF;

        // Level::getSkyColor + 0x68
        kernel_write_value(0x02555488, 0x3D800000 | upper); 
        kernel_write_value(0x0255548C, 0x618C0000 | lower);

        // Level::getSkyDarken + 0x58
        kernel_write_value(0x02555304, 0x3D800000 | upper);
        kernel_write_value(0x02555308, 0x618C0000 | lower);

        // Level::getStarBrightness + 0x18
        kernel_write_value(0x025566B0, 0x3D800000 | upper);
        kernel_write_value(0x025566B4, 0x618C0000 | lower);

        // Level::getFogColor + 0x14c
        kernel_write_value(0x02555E10, 0x3D800000 | upper);
        kernel_write_value(0x02555E18, 0x618C0000 | lower);
        
        // Level::getCloudColor + 0x78
        kernel_write_value(0x02555A3C, 0x3D800000 | upper);
        kernel_write_value(0x02555A40, 0x618C0000 | lower);

        // Level::getSunAngle + 0xc
        kernel_write_value(0x02555998, 0x3D800000 | upper);
        kernel_write_value(0x0255599C, 0x618C0000 | lower);

        // LevelRenderer::renderSky + 0xe20
        kernel_write_value(0x031bd600, 0x3D800000 | upper);
        kernel_write_value(0x031bd604, 0x618C0000 | lower);

        // LevelRenderer::renderSky + 0x1770
        kernel_write_value(0x031BDF50, 0x3D800000 | upper);
        kernel_write_value(0x031BDF54, 0x618C0000 | lower);

        // GameRenderer::setupClearColor + 0x5f0
        kernel_write_value(0x03106520, 0x3D800000 | upper);
        kernel_write_value(0x03106524, 0x618C0000 | lower);
    }
    else
    {
        // Level::getSkyColor + 0x68
        kernel_write_value(0x02555488, 0x3D800255);
        kernel_write_value(0x0255548C, 0x398C504C);

        // Level::getSkyDarken + 0x58
        kernel_write_value(0x02555304, 0x3D800255);
        kernel_write_value(0x02555308, 0x398C504C);

        // Level::getStarBrightness + 0x18
        kernel_write_value(0x025566B0, 0x3D800255);
        kernel_write_value(0x025566B4, 0x398C504C);

        // Level::getFogColor + 0x14c
        kernel_write_value(0x02555E10, 0x3D800255);
        kernel_write_value(0x02555E18, 0x398C504C);
        
        // Level::getCloudColor + 0x78
        kernel_write_value(0x02555A3C, 0x3D800255);
        kernel_write_value(0x02555A40, 0x398C504C);

        // Level::getSunAngle + 0xc
        kernel_write_value(0x02555998, 0x3D800255);
        kernel_write_value(0x0255599C, 0x398C504C);

        // LevelRenderer::renderSky + 0xe20
        kernel_write_value(0x031bd600, 0x3D800255);
        kernel_write_value(0x031bd604, 0x398C504C);

        // LevelRenderer::renderSky + 0x1770
        kernel_write_value(0x031BDF50, 0x3D800255);
        kernel_write_value(0x031BDF54, 0x398C504C);

        // GameRenderer::setupClearColor + 0x5f0
        kernel_write_value(0x03106520, 0x3D800255);
        kernel_write_value(0x03106524, 0x398C504C);
    }
}

float MCTimeChanger::GetTargetTimeOfDay()
{
    if (IsEnable())
        return timeOfDay;

    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me =
        mc::Minecraft::GetInstance()->thePlayer;
    if (!me || !me->level)
        return 0.0f;

    return me->level->getTimeOfDay(1.0f);
}

void MCTimeChanger::Level_getMoonPhase_Hook_GetResult(int &result)
{
    if (!IsEnable() || moonPhase == -1)
        return;
    
    result = moonPhase;
}

float MCTimeChanger::Level_getTimeOfDay(mc::Level *level, float unk_f0)
{
    return currentTimeOfDay;
}

#endif // MICRO_DIAMOND_ENABLED
