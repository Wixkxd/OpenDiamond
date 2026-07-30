#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <utils/kernel.hpp>

#include <utils/VPadInput.h>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCDebug : public OpenDToggleModule, public MCHookEvent
{
private:
    int intVar = 0;
    float floatVar = 0.0f;
    double doubleVar = 0.0;
    bool boolVar = false;

public:
    MCDebug(OpenD *opend)
        : OpenDToggleModule(opend, ("Debug"), OPEN_D_MESSAGE_OPEN_DIAMOND, OPEN_D_TEXTURE_NULL)
    {
    }

    void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderInt("int_var", &intVar, 0, 10);
        GHUI::SliderFloat("float_var", &floatVar, 0.0f, 10.0f);
        GHUI::SliderDouble("double_var", &doubleVar, 0.0, 10.0);
        GHUI::Checkbox("bool_var", &boolVar);

        // 例外発生テスト
        if (GHUI::Button("Throw Exception"))
        {
            throw std::runtime_error("This is a test exception from MCDebug module.");
        }

        InsertConfig("int_var", intVar);
        InsertConfig("float_var", floatVar);
        InsertConfig("double_var", doubleVar);
        InsertConfig("bool_var", boolVar);
    }

    void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        intVar = GetConfig("int_var", 0);
        floatVar = GetConfig("float_var", 0.0f);
        doubleVar = GetConfig("double_var", 0.0);
        boolVar = GetConfig("bool_var", false);
    }

    void Main() override
    {
        if (IsEnable())
        {
            mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
            if (!minecraft)
                return;

            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
            if (!me)
                return;

            mc::Level *level = me->level;
            if (!level)
                return;
            
            // ...
        }
    }

    void boost_assertion_failed_Hook_GetArg(const char* expr, const char* function, const char* file, long line) override
    {
        DEBUG_FUNCTION_LINE_ERR("Boost assertion failed: %s, function: %s, file: %s, line: %ld", expr, function, file, line);
    }
};
