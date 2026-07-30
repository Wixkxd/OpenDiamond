#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCFastCraft : public OpenDToggleModule
{
    OpenDControlsUI fastCraftControlsUI;
public:
    MCFastCraft(OpenD *opend)
        : OpenDToggleModule(opend, ("FastCraft"), OPEN_D_MESSAGE_ITEM_FAST_CRAFT, OPEN_D_TEXTURE_NULL)
        , fastCraftControlsUI(opend, "FastCraftUIControls", BUTTON_X | BUTTON_A)
    {
    }

    inline void ModuleConfigMenuControlsUI() override
    {
        OpenDToggleModule::ModuleConfigMenuControlsUI();
        
        GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_ITEM_FAST_CRAFT]);
        fastCraftControlsUI.Update();
        InsertConfig("fast_craft_button_code", (int)fastCraftControlsUI.GetButtonCode());
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        fastCraftControlsUI.SetButtonCode(GetConfig("fast_craft_button_code", (int)fastCraftControlsUI.GetButtonCode()));
    }

    inline void Main() override
    {
        if (!IsEnable())
            return;

        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();

        if (!minecraft)
            return;

        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;

        mc::CInput *input = mc::CInput::instance;
        if (!input)
            return;

        if (fastCraftControlsUI.Hold())
            input->pressedButton = 0x41A00000;
    }
};