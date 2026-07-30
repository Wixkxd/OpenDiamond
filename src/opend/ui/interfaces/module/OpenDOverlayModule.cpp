#include "OpenDOverlayModule.h"

#include <libs/mc/mc.h>

#include "../../OpenD.h"

OpenDOverlayModule::OpenDOverlayModule(OpenD *opend, const char *configName, EOpenDMessageTable moduleMsgId, EOpenDTextureId moduleIconTexId, bool value)
    : OpenDToggleModule(opend, configName, moduleMsgId, moduleIconTexId, value)
{
    ApplyOverlayPriority();
}

OpenDOverlayModule::~OpenDOverlayModule()
{
    
}

void OpenDOverlayModule::ApplyOverlayPriority()
{
    if (overlayPriorityLevel < 1)
        overlayPriorityLevel = 1;
    else if (overlayPriorityLevel > 10)
        overlayPriorityLevel = 10;

    SetPriority(1010 - overlayPriorityLevel);
}

void OpenDOverlayModule::Overlay(const char *id, std::function<void()> draw, GHVec2 formSize, unsigned int col, GHVec2 defaultPos, float rounding)
{
    GHUI::PushStyleVar(GHUIStyleVar_FormPadding, GHVec2{0.0f, 0.0f});
    if(positions.find(id) == positions.end())
    {
        float defaultPosX = GetConfig(("overlay_" + std::string(id) + "_pos_x").c_str(), defaultPos.x);
        float defaultPosY = GetConfig(("overlay_" + std::string(id) + "_pos_y").c_str(), defaultPos.y);

        GHUI::SetNextFormPos({defaultPosX, defaultPosY});
        positions[id] = GHVec2{defaultPosX, defaultPosY};
    }
    GHUI::SetNextFormSize(formSize);
    GHUI::Begin(id, nullptr, (isImmobilize ? GHUIFormFlags_NoMove : 0) | GHUIFormFlags_NoBackground | GHUIFormFlags_NoNav | GHUIFormFlags_NoResize | GHUIFormFlags_NoTitleBar);
    GHUI::SetFormPos(GHUI::GetCurrentForm(), GHUI::GetFormPos() - GHVec2((int)GHUI::GetFormPos().x % 5, (int)GHUI::GetFormPos().y % 5));
    GHUI::BringFormToDisplayBack(GHUI::GetCurrentForm());

    auto drawList = GHUI::GetFormDrawList();

    drawList->AddRectFilled(GHUI::GetFormPos(), GHUI::GetFormPos() + formSize, col, rounding);

    draw();
    if(saveTime + 1000 < mc::Minecraft::currentTimeMillis())
    {
        InsertConfig(("overlay_" + std::string(id) + "_pos_x").c_str(), GHUI::GetFormPos().x);
        InsertConfig(("overlay_" + std::string(id) + "_pos_y").c_str(), GHUI::GetFormPos().y);
    }
    GHUI::End();
    GHUI::PopStyleVar();
}

void OpenDOverlayModule::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);

    isImmobilize = GetConfig("immobilize", false);
    overlayPriorityLevel = GetConfig("overlay_priority_level", overlayPriorityLevel);
    ApplyOverlayPriority();
}

void OpenDOverlayModule::ModuleBackground()
{
    OpenDToggleModule::ModuleBackground();

    if(saveTime + 1000 < mc::Minecraft::currentTimeMillis())
    {
        saveTime = mc::Minecraft::currentTimeMillis();
    }
}

void OpenDOverlayModule::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_OVERLAY_FREE_EDITION_IMMOBILIZE], &isImmobilize);
    if (GHUI::SliderInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_OVERLAY_PRIORITY], &overlayPriorityLevel, 1, 10))
        ApplyOverlayPriority();

    InsertConfig("immobilize", isImmobilize);
    InsertConfig("overlay_priority_level", overlayPriorityLevel);
}
