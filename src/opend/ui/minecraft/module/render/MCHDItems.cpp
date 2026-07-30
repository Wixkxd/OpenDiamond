#include "MCHDItems.h"

#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>
#include <libs/mc/rendering/MemoryTracker.hpp>

#include <utils/kernel.hpp>
#include <libs/barista/instruction.h>

MCHDItems::ListID::ListID(int32_t &list)
    : currentList(list)
{
}

void MCHDItems::ListID::NewList()
{
    if (customList == -1)
        customList = mc::MemoryTracker::genLists(1);
    
    mc::GlStateManager::newList(customList, 0);
}

void MCHDItems::ListID::EndList()
{
    mc::GlStateManager::endList(0);
}

void MCHDItems::ListID::ReleaseList()
{
    if (customList != -1)
        mc::MemoryTracker::releaseLists(customList);
    
    customList = -1;
}

void MCHDItems::ListID::Apply(bool enabled)
{
    if (enabled)
    {
        if (defaultList == -1)
            defaultList = currentList;
        
        currentList = customList;
    }
    else
    {
        currentList = defaultList;
    }
}

MCHDItems::MCHDItems(OpenD *opend)
    : OpenDToggleModule(opend, ("HDItems"), OPEN_D_MESSAGE_RENDER_HD_ITEMS, OPEN_D_TEXTURE_NULL),
      itemList(*(int32_t *) IA(0x109CD8D0)),
      glintList(*(int32_t *) IA(0x109CD8C8))
{
}

void MCHDItems::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();

    bool shouldUpdateList = false;
    
    {
        static const char *items[] = {
            ("32x"),
            ("64x"),
            ("128x") /* カクカクすぎて使い物にならない */
        };
        if (GHUI::Combo(("Resolution"), (int *) &resolution, items, GH_ARRAYSIZE(items))) shouldUpdateList |= true;
    }
    if (GHUI::ToggleSwitch(("Adjust thickness"), &adjustThickness)) shouldUpdateList |= true;
    if (GHUI::ToggleSwitch(("Enable glint"), &enableGlint)) shouldUpdateList |= true;

    if (shouldUpdateList)
    {
        UpdateList();
        ApplyList(IsEnable());
    }

    InsertConfig(("resolution"), (int) resolution);
    InsertConfig(("adjust_thickness"), adjustThickness);
    InsertConfig(("enable_glint"), enableGlint);
}

void MCHDItems::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);

    resolution = (eResolution) GetConfig(("resolution"), (int) eResolution::eResolution_32);
    adjustThickness = GetConfig(("adjust_thickness"), true);
    enableGlint = GetConfig(("enable_glint"), true);
}

void MCHDItems::ReleaseList()
{
    itemList.ReleaseList();
    glintList.ReleaseList();
}

void MCHDItems::UpdateList()
{
    ReleaseList();

    itemList.NewList();
    RenderItemBoxes();
    itemList.EndList();

    if (enableGlint)
    {
        glintList.NewList();
        RenderGlintBoxes();
        glintList.EndList();
    }
}

void MCHDItems::ApplyList(bool enabled)
{
    itemList.Apply(enabled);
    glintList.Apply(enabled && enableGlint);
}

int MCHDItems::GetGridSize() const
{
    switch (resolution)
    {
    case eResolution_32: return 32;
    case eResolution_64: return 64;
    case eResolution_128: return 128;
    default: return 32;
    }
}

void MCHDItems::Main()
{    
    if (!IsActive())
        return;
    DisableActive();

    using namespace barista;
    
    if (IsEnable())
    {
        UpdateList();
        kernel_write_value(0x0316F258, LI(r3, 0).encode());
        kernel_write_value(0x03167514, NOP().encode());
        kernel_write_value(0x031674D0, NOP().encode());
    }
    else
    {
        ReleaseList();
        kernel_write_value(0x0316F258, BCTRL().encode());
        kernel_write_value(0x03167514, BCTRL().encode());
        kernel_write_value(0x031674D0, BCTRL().encode());
    }

    ApplyList(IsEnable());
}

void MCHDItems::RenderItemBoxes()
{
    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

    TextureMetrics m(GetGridSize(), adjustThickness);

    builder->begin();
    for (int x = 0; x < m.gridSize; ++x)
    {
        for (int y = 0; y < m.gridSize; ++y)
        {
            float minX = x * m.onePixel;
            float maxX = minX + m.onePixel;
            float minY = y * m.onePixel;
            float maxY = minY + m.onePixel;
            float minZ = -m.onePixel * m.minZOffset;
            float maxZ = 0.0f;

            float u = (m.gridSize - 1 - x) * m.itemsUScale + m.itemsUOffset;
            float v = (m.gridSize - 1 - y) * m.itemsVScale + m.itemsUOffset;

            // --- bottom
            builder->normal(0, -1, 0);
            builder->vertexUV(minX, minY, minZ, u, v);
            builder->vertexUV(maxX, minY, minZ, u, v);
            builder->vertexUV(maxX, minY, maxZ, u, v);
            builder->vertexUV(minX, minY, maxZ, u, v);

            // --- top
            builder->normal(0, 1, 0);
            builder->vertexUV(minX, maxY, minZ, u, v);
            builder->vertexUV(minX, maxY, maxZ, u, v);
            builder->vertexUV(maxX, maxY, maxZ, u, v);
            builder->vertexUV(maxX, maxY, minZ, u, v);

            // --- north
            builder->normal(0, 0, -1);
            builder->vertexUV(minX, minY, minZ, u, v);
            builder->vertexUV(minX, maxY, minZ, u, v);
            builder->vertexUV(maxX, maxY, minZ, u, v);
            builder->vertexUV(maxX, minY, minZ, u, v);

            // --- south
            builder->normal(0, 0, 1);
            builder->vertexUV(minX, minY, maxZ, u, v);
            builder->vertexUV(maxX, minY, maxZ, u, v);
            builder->vertexUV(maxX, maxY, maxZ, u, v);
            builder->vertexUV(minX, maxY, maxZ, u, v);

            // --- west
            builder->normal(-1, 0, 0);
            builder->vertexUV(minX, minY, minZ, u, v);
            builder->vertexUV(minX, minY, maxZ, u, v);
            builder->vertexUV(minX, maxY, maxZ, u, v);
            builder->vertexUV(minX, maxY, minZ, u, v);

            // --- east
            builder->normal(1, 0, 0);
            builder->vertexUV(maxX, minY, minZ, u, v);
            builder->vertexUV(maxX, maxY, minZ, u, v);
            builder->vertexUV(maxX, maxY, maxZ, u, v);
            builder->vertexUV(maxX, minY, maxZ, u, v);
        }
    }
    builder->end();
}

void MCHDItems::RenderGlintBoxes()
{
    mc::GlStateManager::depthFunc(MC_GL_LEQUAL);

    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

    TextureMetrics m(GetGridSize(), adjustThickness);

    builder->begin();
    builder->color(0.5f, 0.25f, 0.8f, 1.0f);
    for (int x = 0; x < m.gridSize; ++x)
    {
        for (int y = 0; y < m.gridSize; ++y)
        {
            float minX = x * m.onePixel;
            float maxX = minX + m.onePixel;
            float minY = y * m.onePixel;
            float maxY = minY + m.onePixel;
            float minZ = -m.onePixel * m.minZOffset;
            float maxZ = 0.0f;

            float uMin = (m.gridSize - 1 - x) * m.glintUScale + m.glintUOffset;
            float vMin = (m.gridSize - 1 - y) * m.glintVScale + m.glintVOffset;
            float uMax = uMin + m.glintUScale;
            float vMax = vMin + m.glintVScale;

            // --- bottom
            builder->normal(0, -1, 0);
            builder->vertexUV(minX, minY, minZ, uMin, vMax);
            builder->vertexUV(maxX, minY, minZ, uMax, vMax);
            builder->vertexUV(maxX, minY, maxZ, uMax, vMin);
            builder->vertexUV(minX, minY, maxZ, uMin, vMin);

            // --- top
            builder->normal(0, 1, 0);
            builder->vertexUV(minX, maxY, minZ, uMin, vMax);
            builder->vertexUV(minX, maxY, maxZ, uMin, vMin);
            builder->vertexUV(maxX, maxY, maxZ, uMax, vMin);
            builder->vertexUV(maxX, maxY, minZ, uMax, vMax);

            // --- north
            builder->normal(0, 0, -1);
            builder->vertexUV(minX, minY, minZ, uMax, vMax);
            builder->vertexUV(minX, maxY, minZ, uMax, vMin);
            builder->vertexUV(maxX, maxY, minZ, uMin, vMin);
            builder->vertexUV(maxX, minY, minZ, uMin, vMax);

            // --- south
            builder->normal(0, 0, 1);
            builder->vertexUV(minX, minY, maxZ, uMin, vMax);
            builder->vertexUV(maxX, minY, maxZ, uMax, vMax);
            builder->vertexUV(maxX, maxY, maxZ, uMax, vMin);
            builder->vertexUV(minX, maxY, maxZ, uMin, vMin);

            // --- west
            builder->normal(-1, 0, 0);
            builder->vertexUV(minX, minY, minZ, uMin, vMax);
            builder->vertexUV(minX, minY, maxZ, uMax, vMax);
            builder->vertexUV(minX, maxY, maxZ, uMax, vMin);
            builder->vertexUV(minX, maxY, minZ, uMin, vMin);

            // --- east
            builder->normal(1, 0, 0);
            builder->vertexUV(maxX, minY, minZ, uMax, vMax);
            builder->vertexUV(maxX, maxY, minZ, uMax, vMin);
            builder->vertexUV(maxX, maxY, maxZ, uMin, vMin);
            builder->vertexUV(maxX, minY, maxZ, uMin, vMax);
        }
    }
    builder->end();

    mc::GlStateManager::depthFunc(MC_GL_LESS);
}
