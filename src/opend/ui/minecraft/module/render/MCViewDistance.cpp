#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCViewDistance.h"

#include <opend/ui/OpenD.h>
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/rendering/LevelRenderer.hpp>
#include <utils/kernel.hpp>


MCViewDistance::MCViewDistance(OpenD *opend)
    : OpenDToggleModule(opend, ("ViewDistance"), OPEN_D_MESSAGE_RENDER_VIEW_DISTANCE, OPEN_D_TEXTURE_NULL),
      viewDistance(50)
{
}

void MCViewDistance::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();

    GHUI::SliderInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_VIEW_DISTANCE], &viewDistance, 1, 100);
    if (IsEnable() && GHUI::IsItemDeactivatedAfterEdit())
        EnableOverwriteViewDistance(true);

    InsertConfig("view_distance", viewDistance);
}

void MCViewDistance::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);

    viewDistance = GetConfig("view_distance", 50);
}

void MCViewDistance::EnableOverwriteViewDistance(bool enabled)
{
    uintptr_t address = 0x0318E744;
    
    if (enabled)
        kernel_write_value(address, 0x3BA00000 | viewDistance);
    else
        kernel_write_value(address, 0x83A10008);

    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (mc::LevelRenderer *levelRenderer = minecraft->levelRenderer)
        levelRenderer->allChanged();
}

void MCViewDistance::Main()
{
    if (IsActive())
        EnableOverwriteViewDistance(IsEnable());
    DisableActive();
}

#endif // MICRO_DIAMOND_ENABLED