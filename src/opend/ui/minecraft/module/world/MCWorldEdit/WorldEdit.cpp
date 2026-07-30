#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WorldEdit.h"

#include <opend/ui/OpenD.h>
#include <opend/ui/ghui/ghui.h>
#include <utils/VPadInput.h>

#include <libs/mc/container/Inventory.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>

#include "WEHistory.h"
#include "WEState.h"

#include "utils/utils.h"
#include "utils/rendering.h"
#include "utils/constants.h"

#include "tools/WEBucketTool.h"
#include "tools/WEBuildersWandTool.h"
#include "tools/WEClockTool.h"
#include "tools/WEDiamondAxeTool.h"
#include "tools/WEDiamondPickaxeTool.h"
#include "tools/WEDiamondShovelTool.h"
#include "tools/WEGoldenPickaxeTool.h"
#include "tools/WEGoldenShovelTool.h"
#include "tools/WEIronAxeTool.h"
#include "tools/WEIronPickaxeTool.h"
#include "tools/WEStickTool.h"
#include "tools/WEStoneAxeTool.h"
#include "tools/WEStoneHoeTool.h"
#include "tools/WEStoneShovelTool.h"
#include "tools/WETallGrassTool.h"
#include "tools/WETorchTool.h"
#include "tools/WEWoodenAxeTool.h"
#include "tools/WEWoodenHoeTool.h"
#include "tools/WEWoodenPickaxeTool.h"
#include "tools/WEWoodenShovelTool.h"


namespace we
{

WorldEdit::WorldEdit(OpenD *opend, const char *configName, EOpenDMessageTable moduleMsgId, EOpenDTextureId moduleIconTexId, bool value)
    : OpenDToggleModule(opend, configName, moduleMsgId, moduleIconTexId, value)
    , blockPacketAPI(opend->getBlockPacketAPI())
{
    state = new WEState(opend);
    tools = 
        #include "WETools.h"
}

WorldEdit::~WorldEdit()
{
    for (WETool *tool : tools)
        delete tool;
    delete state;
}

void WorldEdit::onEnabled()
{
    getState()->setHookEnabled(true);
}

void WorldEdit::onDisabled()
{
    getState()->setHookEnabled(false);
}

void WorldEdit::onUpdate()
{
    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return;
    
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;

    mc_boost::shared_ptr<mc::ItemInstance> offHandItem = me->inventory->offHand();

    WETool *currentTool{nullptr};

    for (WETool *tool : tools)
    if (*tool == offHandItem)
        currentTool = tool;
    
    getState()->setCurrentTool(currentTool);

    if (currentTool && currentTool->hasTool())
        currentTool->onUpdate();
    
    controlTick(me);

    WEHistory *history = getState()->getHistory();

    while (history->sum_size() > HISTORY_MAX_SIZE)
        history->pop_front();

}

void WorldEdit::controlTick(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me)
{
    struct ButtonHandler
    {
        int64_t pressStartTime = 0;
        bool isPressed = false;
        int64_t lastActionTime = 0;

        bool checkPress(WorldEdit *worldEdit, bool keyDown, int64_t interval, std::function<void()> action)
        {
            bool called = false;
            
            if (keyDown)
            {
                if (!isPressed)
                {
                    pressStartTime = mc::Minecraft::currentTimeMillis();
                    isPressed = true;
                    action();
                    called = true;
                }
            }
            else
            {
                isPressed = false;
            }

            WETool *tool = worldEdit->getState()->getCurrentTool();
            if (tool && tool->hasTool() && !tool->getAutoRepeatEnabled())
                return called;

            if (isPressed)
            {
                int64_t elapsedTime = mc::Minecraft::currentTimeMillis() - pressStartTime;
                if (elapsedTime >= 300)
                {
                    int64_t currentTime = mc::Minecraft::currentTimeMillis();
                    if (currentTime - lastActionTime >= interval)
                    {
                        action();
                        called = true;
                        lastActionTime = currentTime;
                    }
                }
            }
            return called;
        }
    };

    static ButtonHandler useButton, actionButton, decreaseRadius, increaseRadius, decreaseThreshold, increaseThreshold;

    WEState *state = getState();
    WEConfig *config = state->getConfig();

    std::shared_ptr<OpenDControlsUI> executeCtrlsUI = config->getExecuteControlsUI();
    std::shared_ptr<OpenDControlsUI> rangeSetCurrentPosCtrlsUI = config->getRangeSetCurrentPosControlsUI();
    std::shared_ptr<OpenDControlsUI> decreaseRadiusCtrlsUI = config->getDecreaseRadiusControlsUI();
    std::shared_ptr<OpenDControlsUI> increaseRadiusCtrlsUI = config->getIncreaseRadiusControlsUI();
    std::shared_ptr<OpenDControlsUI> decreaseThresholdCtrlsUI = config->getDecreaseThresholdControlsUI();
    std::shared_ptr<OpenDControlsUI> increaseThresholdCtrlsUI = config->getIncreaseThresholdControlsUI();
    
    useButton.checkPress(this, executeCtrlsUI->Hold(), 30, [&]() { onUse(me); });
    
    actionButton.checkPress(this, rangeSetCurrentPosCtrlsUI->Hold(), 60, [&]() {
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> player = mc::Minecraft::GetInstance()->thePlayer;
        if (player)
            onSetPos(Vec3i(player.get()));
    });
    
    if (decreaseRadius.checkPress(this, decreaseRadiusCtrlsUI->Hold(), 100, [&]() { if (state->getRadius() > 0) state->setRadius(state->getRadius() - 1); }) ||
        increaseRadius.checkPress(this, increaseRadiusCtrlsUI->Hold(), 100, [&]() { if (state->getRadius() < 100) state->setRadius(state->getRadius() + 1); }))
    {
        // opend->getNoticeUI()->notify("WorldEdit", std::format("Radius: {}", state->getRadius()), 1.0f);
    }
    
    if (decreaseThreshold.checkPress(this, decreaseThresholdCtrlsUI->Hold(), 100, [&]() { if (state->getThreshold() > 0) state->setThreshold(state->getThreshold() - 1); }) ||
        increaseThreshold.checkPress(this, increaseThresholdCtrlsUI->Hold(), 100, [&]() { if (state->getThreshold() < 100) state->setThreshold(state->getThreshold() + 1); }))
    {
        // opend->getNoticeUI()->notify("WorldEdit", std::format("Threshold: {}", state->getThreshold()), 1.0f);
    }
}

void WorldEdit::onSetPos(const Vec3i &pos)
{
    WERange *range = getState()->getRange();

    if (!range->isStartPosSet())
    {
        range->setStartPos(pos);
        mc::ConsoleUIController::GetUIController()->PlayUISFX(*(mc::SoundEvent **) 0x109C6260_IA);
    }
    else if (!range->isEndPosSet())
    {
        range->setEndPos(pos);
        mc::ConsoleUIController::GetUIController()->PlayUISFX(*(mc::SoundEvent **) 0x109C6260_IA);
    }
    else
    {
        range->clear();
        mc::ConsoleUIController::GetUIController()->PlayUISFX(*(mc::SoundEvent **) 0x109C61A8_IA);
    }

    mc::ConsoleUIController::GetUIController()->PlayUISFX(*(mc::SoundEvent **) 0x109C61A8_IA);
}

void WorldEdit::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me)
{
    WETool *currentTool = getState()->getCurrentTool();

    Vec3i *pos = getLookAt(me.get());

    if (currentTool)
    {
        if (pos)
            currentTool->onUse(me, *pos);
        currentTool->onUse(me);
    }
    
    delete pos;
}

void WorldEdit::onRender(mc::Entity *entity, float partialTicks)
{
    WETool *currentTool = getState()->getCurrentTool();
    
    if (currentTool)
    {
        currentTool->onRender(entity, partialTicks);

        if (currentTool->shouldDisableRendering())
            return;
    }

    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return;
    
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;
    
    WERange *range = getState()->getRange();

    if (!range->isEndPosSet() && !range->isStartPosSet())
        return;

    WERange *tempRange = new WERange();
    tempRange->setStartPos(range->getStartPos());
    tempRange->setEndPos(range->getEndPos());

    if (!range->isEndPosSet())
    {
        Vec3i pos(me.get());
        tempRange->setEndPos(pos);
    }

    Vec3i maxPos = tempRange->getMaxPos();
    Vec3i minPos = tempRange->getMinPos();

    maxPos++;

    delete tempRange;


    mc::GlStateManager::pushMatrix();
    rendering::SetupStates();
    mc::GlStateManager::disableDepthTest();
    rendering::AdjustPositionWithEntity(entity, partialTicks);

    
    mc::GlStateManager::translatef(minPos.x, minPos.y, minPos.z);
    mc::GlStateManager::scalef(maxPos.x - minPos.x, maxPos.y - minPos.y, maxPos.z - minPos.z);

    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

    builder->begin(mc::BufferBuilder::DrawMode::LINES);
    mc::GlStateManager::color4f(1.0f, 1.0f, 1.0f, 1.0f);
    rendering::vertex::cubeForLines(builder);
    builder->end();


    mc::GlStateManager::enableDepthTest();
    rendering::FinalizeStates();
    mc::GlStateManager::popMatrix();
}

void WorldEdit::ModuleConfigMenuControlsUI()
{
    OpenDToggleModule::ModuleConfigMenuControlsUI();

    WEConfig *weconfig = getState()->getConfig();

    std::shared_ptr<OpenDControlsUI> executeCtrlsUI = weconfig->getExecuteControlsUI();
    std::shared_ptr<OpenDControlsUI> rangeSetCurrentPosCtrlsUI = weconfig->getRangeSetCurrentPosControlsUI();
    std::shared_ptr<OpenDControlsUI> decreaseRadiusCtrlsUI = weconfig->getDecreaseRadiusControlsUI();
    std::shared_ptr<OpenDControlsUI> increaseRadiusCtrlsUI = weconfig->getIncreaseRadiusControlsUI();
    std::shared_ptr<OpenDControlsUI> decreaseThresholdCtrlsUI = weconfig->getDecreaseThresholdControlsUI();
    std::shared_ptr<OpenDControlsUI> increaseThresholdCtrlsUI = weconfig->getIncreaseThresholdControlsUI();

    GHUI::TextUnformatted("ExecuteControls");
    executeCtrlsUI->Update();
    InsertConfig("execute_button_code", (int) executeCtrlsUI->GetButtonCode());
    
    GHUI::TextUnformatted("RangeSetCurrentPosControls");
    rangeSetCurrentPosCtrlsUI->Update();
    InsertConfig("range_set_current_pos_button_code", (int) rangeSetCurrentPosCtrlsUI->GetButtonCode());

    GHUI::TextUnformatted("DecreaseRadiusControls");
    decreaseRadiusCtrlsUI->Update();
    InsertConfig("decrease_radius_button_code", (int) decreaseRadiusCtrlsUI->GetButtonCode());
    
    GHUI::TextUnformatted("IncreaseRadiusControls");
    increaseRadiusCtrlsUI->Update();
    InsertConfig("increase_radius_button_code", (int) increaseRadiusCtrlsUI->GetButtonCode());
    
    GHUI::TextUnformatted("DecreaseThresholdControls");
    decreaseThresholdCtrlsUI->Update();
    InsertConfig("decrease_threshold_button_code", (int) decreaseThresholdCtrlsUI->GetButtonCode());
    
    GHUI::TextUnformatted("IncreaseThresholdControls");
    increaseThresholdCtrlsUI->Update();
    InsertConfig("increase_threshold_button_code", (int) increaseThresholdCtrlsUI->GetButtonCode());
}

void WorldEdit::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();

    WEConfig *weconfig = getState()->getConfig();
    
    bool renderingEnabled = weconfig->isRenderingEnabled();
    if (GHUI::ToggleSwitch("Rendering", &renderingEnabled))
        weconfig->setRenderingEnabled(renderingEnabled);
    
    InsertConfig("rendering", weconfig->isRenderingEnabled());
}

void WorldEdit::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);

    WEConfig *weconfig = getState()->getConfig();

    weconfig->setRenderingEnabled(GetConfig("rendering", true));

    std::shared_ptr<OpenDControlsUI> executeCtrlsUI = weconfig->getExecuteControlsUI();
    std::shared_ptr<OpenDControlsUI> rangeSetCurrentPosCtrlsUI = weconfig->getRangeSetCurrentPosControlsUI();
    std::shared_ptr<OpenDControlsUI> decreaseRadiusCtrlsUI = weconfig->getDecreaseRadiusControlsUI();
    std::shared_ptr<OpenDControlsUI> increaseRadiusCtrlsUI = weconfig->getIncreaseRadiusControlsUI();
    std::shared_ptr<OpenDControlsUI> decreaseThresholdCtrlsUI = weconfig->getDecreaseThresholdControlsUI();
    std::shared_ptr<OpenDControlsUI> increaseThresholdCtrlsUI = weconfig->getIncreaseThresholdControlsUI();
    
    executeCtrlsUI->SetButtonCode(GetConfig("execute_button_code", (int) executeCtrlsUI->GetButtonCode()));
    rangeSetCurrentPosCtrlsUI->SetButtonCode(GetConfig("range_set_current_pos_button_code", (int) rangeSetCurrentPosCtrlsUI->GetButtonCode()));
    decreaseRadiusCtrlsUI->SetButtonCode(GetConfig("decrease_radius_button_code", (int) decreaseRadiusCtrlsUI->GetButtonCode()));
    increaseRadiusCtrlsUI->SetButtonCode(GetConfig("increase_radius_button_code", (int) increaseRadiusCtrlsUI->GetButtonCode()));
    decreaseThresholdCtrlsUI->SetButtonCode(GetConfig("decrease_threshold_button_code", (int) decreaseThresholdCtrlsUI->GetButtonCode()));
    increaseThresholdCtrlsUI->SetButtonCode(GetConfig("increase_threshold_button_code", (int) increaseThresholdCtrlsUI->GetButtonCode()));
}

void WorldEdit::LevelRenderer_renderEntities_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> *entity, mc::Culler *culler, float partialTicks)
{
    if (!getState()->isHookEnabled() || !getState()->getConfig()->isRenderingEnabled())
        return;
    
    LevelRenderer_renderEntities_Hook_entity = *entity;
    LevelRenderer_renderEntities_Hook_partialTicks = partialTicks;
}

void WorldEdit::LevelRenderer_renderEntities_Hook_EndCall() // FIXME: 後ろに半透明のブロックがあるとWEの描画が隠れてしまう
{
    if (!getState()->isHookEnabled() || !getState()->getConfig()->isRenderingEnabled())
        return;

    mc::GlStateManager::pushMatrix();
    onRender(LevelRenderer_renderEntities_Hook_entity.get(), LevelRenderer_renderEntities_Hook_partialTicks);
    mc::GlStateManager::popMatrix();
}

} // namespace we

#endif // MICRO_DIAMOND_ENABLED
