#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCWeatherChanger.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <utils/kernel.hpp>
#include <opend/ui/OpenD.h>

float MCWeatherChanger::currentRainLevel = 0.0f;
float MCWeatherChanger::currentThunderLevel = 0.0f;

MCWeatherChanger::MCWeatherChanger(OpenD *opend)
    : OpenDToggleModule(opend, ("MCWeatherChanger"), OPEN_D_MESSAGE_RENDER_WEATHER_CHANGER, OPEN_D_TEXTURE_NULL)
{
}

void MCWeatherChanger::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();

    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_WEATHER_CHANGER_RAIN], &rainEnabled);
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_WEATHER_CHANGER_THUNDER], &thunderEnabled);
    
    InsertConfig("rain_enabled", rainEnabled);
    InsertConfig("thunder_enabled", thunderEnabled);
}

void MCWeatherChanger::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);

    rainEnabled = GetConfig("rain_enabled", true);
    thunderEnabled = GetConfig("thunder_enabled", true);
}

void MCWeatherChanger::Main()
{
    const float targetRainLevel    = GetTargetRainLevel();
    const float targetThunderLevel = GetTargetThunderLevel();
    
    float prevRainLevel    = currentRainLevel;
    float prevThunderLevel = currentThunderLevel;
    
    constexpr float EASE_FACTOR = 0.1f;
    currentRainLevel    += (targetRainLevel    - currentRainLevel)    * EASE_FACTOR;
    currentThunderLevel += (targetThunderLevel - currentThunderLevel) * EASE_FACTOR;
    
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
            (std::abs(currentRainLevel    - prevRainLevel)    < THRESHOLD) &&
            (std::abs(currentThunderLevel - prevThunderLevel) < THRESHOLD);
        
        if (easingFinished)
            ReplaceFunctions(false);
    }
}

void MCWeatherChanger::ReplaceFunctions(bool enabled)
{
    if (enabled)
    {
        { // Rain
        uint32_t ptr = (uint32_t) &Level_getRainLevel;
        uint16_t upper = (ptr >> 16) & 0xFFFF;
        uint16_t lower = ptr & 0xFFFF;

        // GameRenderer::tickRain + 0xa8
        kernel_write_value(0x030FCDC8, 0x3D800000 | upper);
        kernel_write_value(0x030FCDCC, 0x618C0000 | lower);

        // GameRenderer::renderSnowAndRain + 0xec
        kernel_write_value(0x0310D9CC, 0x3D800000 | upper);
        kernel_write_value(0x0310D9D0, 0x618C0000 | lower);

        // LevelRenderer::renderSky + 0x16f4
        kernel_write_value(0x031BDED4, 0x3D800000 | upper);
        kernel_write_value(0x031BDED8, 0x618C0000 | lower);

        // GameRenderer::setupClearColor + 0x630
        kernel_write_value(0x03106560, 0x3D800000 | upper);
        kernel_write_value(0x0310656C, 0x618C0000 | lower);

        // GameRenderer::setupClearColor + 0x6c8
        kernel_write_value(0x031065F8, 0x3D800000 | upper);
        kernel_write_value(0x03106600, 0x618C0000 | lower);

        // Level::getCloudColor + 0x178
        kernel_write_value(0x02555B3C, 0x3D800000 | upper);
        kernel_write_value(0x02555b44, 0x618C0000 | lower);

        // Level::getSkyColor + 0x2e0
        kernel_write_value(0x02555700, 0x3D800000 | upper);
        kernel_write_value(0x02555708, 0x618C0000 | lower);

        // Level::getSkyDarken + 0xc4
        kernel_write_value(0x02555370, 0x3D800000 | upper);
        kernel_write_value(0x02555374, 0x618C0000 | lower);
        } // Rain

        { // Thunder
        uint32_t ptr = (uint32_t) &Level_getThunderLevel;
        uint16_t upper = (ptr >> 16) & 0xFFFF;
        uint16_t lower = ptr & 0xFFFF;

        // Level::getSkyDarken + 0xf4
        kernel_write_value(0x025553A0, 0x3D800000 | upper);
        kernel_write_value(0x025553A4, 0x618C0000 | lower);

        // Level::getSkyColor + 0x358
        kernel_write_value(0x02555778, 0x3D800000 | upper);
        kernel_write_value(0x0255577C, 0x618C0000 | lower);

        // Level::getCloudColor + 0x218
        kernel_write_value(0x02555BDC, 0x3D800000 | upper);
        kernel_write_value(0x02555BE4, 0x618C0000 | lower);
        
        // GameRenderer::setupClearColor + 0x744
        kernel_write_value(0x03106674, 0x3D800000 | upper);
        kernel_write_value(0x03106678, 0x618C0000 | lower);
        } // Thunder
    }
    else
    {
        { // Rain
        // GameRenderer::tickRain + 0xa8
        kernel_write_value(0x030FCDC8, 0x3D800255);
        kernel_write_value(0x030FCDCC, 0x398C50D0);

        // GameRenderer::renderSnowAndRain + 0xec
        kernel_write_value(0x0310D9CC, 0x3D800255);
        kernel_write_value(0x0310D9D0, 0x398C50D0);

        // LevelRenderer::renderSky + 0x16f4
        kernel_write_value(0x031BDED4, 0x3D800255);
        kernel_write_value(0x031BDED8, 0x398C50D0);

        // GameRenderer::setupClearColor + 0x630
        kernel_write_value(0x03106560, 0x3D800255);
        kernel_write_value(0x0310656C, 0x398C50D0);

        // GameRenderer::setupClearColor + 0x6c8
        kernel_write_value(0x031065F8, 0x3D800255);
        kernel_write_value(0x03106600, 0x398C50D0);

        // Level::getCloudColor + 0x178
        kernel_write_value(0x02555B3C, 0x3D800255);
        kernel_write_value(0x02555b44, 0x398C50D0);

        // Level::getSkyColor + 0x2e0
        kernel_write_value(0x02555700, 0x3D800255);
        kernel_write_value(0x02555708, 0x398C50D0);

        // Level::getSkyDarken + 0xc4
        kernel_write_value(0x02555370, 0x3D800255);
        kernel_write_value(0x02555374, 0x398C50D0);
        } // Rain

        { // Thunder
        // Level::getSkyDarken + 0xf4
        kernel_write_value(0x025553A0, 0x3D800255);
        kernel_write_value(0x025553A4, 0x398C50E4);

        // Level::getSkyColor + 0x358
        kernel_write_value(0x02555778, 0x3D800255);
        kernel_write_value(0x0255577C, 0x398C50E4);

        // Level::getCloudColor + 0x218
        kernel_write_value(0x02555BDC, 0x3D800255);
        kernel_write_value(0x02555BE4, 0x398C50E4);
        
        // GameRenderer::setupClearColor + 0x744
        kernel_write_value(0x03106674, 0x3D800255);
        kernel_write_value(0x03106678, 0x398C50E4);
        } // Thunder
    }
}

float MCWeatherChanger::GetTargetRainLevel()
{
    const float targetRainLevel = rainEnabled ? 1.0f : 0.0f;
    if (IsEnable())
        return targetRainLevel;

    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me =
        mc::Minecraft::GetInstance()->thePlayer;
    if (!me || !me->level)
        return 0.0f;

    return me->level->getRainLevel(1.0f);
}

float MCWeatherChanger::GetTargetThunderLevel()
{
    const float targetThunderLevel = thunderEnabled ? 1.0f : 0.0f;
    if (IsEnable())
        return targetThunderLevel;

    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me =
        mc::Minecraft::GetInstance()->thePlayer;
    if (!me || !me->level)
        return 0.0f;

    return me->level->getThunderLevel(1.0f);
}

float MCWeatherChanger::Level_getRainLevel(mc::Level *this_, float unk_f0)
{
    return currentRainLevel;
}

float MCWeatherChanger::Level_getThunderLevel(mc::Level *this_, float unk_f0)
{
    return currentThunderLevel;
}

#endif // MICRO_DIAMOND_ENABLED