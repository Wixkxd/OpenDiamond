#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCChunkBorders.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/rendering/LevelRenderer.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>
#include <libs/mc/rendering/MemoryTracker.hpp>
#include <libs/mc/util/Camera.hpp>
#include <math.h>


MCChunkBorders::MCChunkBorders(OpenD *opend)
    : OpenDToggleModule(opend, ("ChunkBorders"), OPEN_D_MESSAGE_RENDER_CHUNK_BORDERS, OPEN_D_TEXTURE_NULL)
{
}

void MCChunkBorders::Main()
{
    if (!IsActive())
        return;
    DisableActive();

    if (IsEnable())
    {
        if (chunkBorderList == -1)
            chunkBorderList = mc::MemoryTracker::genLists(1);
        mc::GlStateManager::newList(chunkBorderList, 0);
        RenderChunkBorder();
        mc::GlStateManager::endList(0);
    }
    else
    {
        mc::MemoryTracker::releaseLists(chunkBorderList);
    }
}

void MCChunkBorders::RenderChunkBorder()
{
    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

    builder->begin(MC_GL_LINES);

    // vertical lines
    for (int i = 0; i <= 16; i += 2)
    {
        if (i < 16 && i != 0)
        {
            if (i % 4 == 0)
            {
                builder->color(0xFF008DBD); // Green

                builder->vertex(i, 0,   0);
                builder->vertex(i, 512, 0);

                builder->vertex(0, 0,   i);
                builder->vertex(0, 512, i);

                builder->vertex(i, 0,   16);
                builder->vertex(i, 512, 16);

                builder->vertex(16, 0,   i);
                builder->vertex(16, 512, i);
            }
            else
            {
                builder->color(0xFFFFFF00); // Yellow

                builder->vertex(i, 0,   0);
                builder->vertex(i, 512, 0);
                
                builder->vertex(0, 0,   i);
                builder->vertex(0, 512, i);

                builder->vertex(i, 0,   16);
                builder->vertex(i, 512, 16);

                builder->vertex(16, 0,   i);
                builder->vertex(16, 512, i);
            }
        }
        else
        {
            builder->color(0xFF0000FF); // Blue

            builder->vertex(i, 0,   0);
            builder->vertex(i, 512, 0);

            builder->vertex(0, 0,   i);
            builder->vertex(0, 512, i);

            builder->vertex(i, 0,   16);
            builder->vertex(i, 512, 16);

            builder->vertex(16, 0,   i);
            builder->vertex(16, 512, i);
        }
    }

    // horizontal lines
    for (int i = 0; i < 513; i += 2)
    {
        if (i % 16 == 0)
        {
            builder->color(0xFF0000FF); // Blue

            builder->vertex(0,  i, 0);
            builder->vertex(16, i, 0);

            builder->vertex(16, i, 0);
            builder->vertex(16, i, 16);

            builder->vertex(16, i, 16);
            builder->vertex(0,  i, 16);

            builder->vertex(0, i, 16);
            builder->vertex(0, i, 0);
        }
        else
        {
            if (i % 4 == 0)
            {
                builder->color(0xFF008DBD); // Green

                builder->vertex(0,  i, 0);
                builder->vertex(16, i, 0);

                builder->vertex(16, i, 0);
                builder->vertex(16, i, 16);

                builder->vertex(16, i, 16);
                builder->vertex(0,  i, 16);

                builder->vertex(0, i, 16);
                builder->vertex(0, i, 0);
            }
            else
            {
                builder->color(0xFFFFFF00); // Yellow

                builder->vertex(0,  i, 0);
                builder->vertex(16, i, 0);

                builder->vertex(16, i, 0);
                builder->vertex(16, i, 16);

                builder->vertex(16, i, 16);
                builder->vertex(0,  i, 16);

                builder->vertex(0, i, 16);
                builder->vertex(0, i, 0);
            }
        }
    }

    for (int i = 0; i < 9; i++) 
    {
        if (i == 4)
            continue;
        
        int x = (i % 3) * 16 - 16;
        int z = (i / 3) * 16 - 16;

        builder->color(0xFFFF0000);

        builder->vertex(x, 0,   z);
        builder->vertex(x, 512, z);

        builder->vertex(x + 16, 0,   z);
        builder->vertex(x + 16, 512, z);

        builder->vertex(x, 0,   z + 16);
        builder->vertex(x, 512, z + 16);

        builder->vertex(x + 16, 0,   z + 16);
        builder->vertex(x + 16, 512, z + 16);
    }

    builder->end();
}

void MCChunkBorders::OnRender(mc_boost::shared_ptr<mc::Entity> entity, float partialTicks)
{
    if (!IsEnable())
        return;
    
    mc::GlStateManager::disableCull();
    mc::GlStateManager::disableLighting();
    mc::GlStateManager::disableTexture();
    mc::GlStateManager::disableFog();
    
    mc::GlStateManager::pushMatrix();
    
    mc::GlStateManager::translatef(
        -((entity->position.x - entity->prevPos.x) * partialTicks + entity->prevPos.x),
        -((entity->position.y - entity->prevPos.y) * partialTicks + entity->prevPos.y),
        -((entity->position.z - entity->prevPos.z) * partialTicks + entity->prevPos.z));

    int chunkX = std::floor(entity->position.x / 16) * 16;
    int chunkZ = std::floor(entity->position.z / 16) * 16;

    mc::GlStateManager::translatef(chunkX, 0, chunkZ);
    
    mc::GlStateManager::callList(chunkBorderList);

    mc::GlStateManager::popMatrix();

    mc::GlStateManager::enableCull();
    mc::GlStateManager::enableFog();
    mc::GlStateManager::enableLighting();
    mc::GlStateManager::enableTexture();
}

void MCChunkBorders::LevelRenderer_render_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> entity, int arg1, double partialTicks, bool arg3)
{
    if (!IsEnable())
        return;
    
    LevelRenderer_render_Hook_entity = entity;
    LevelRenderer_render_Hook_partialTicks = partialTicks;
}

void MCChunkBorders::LevelRenderer_render_Hook_EndCall()
{
    if (!IsEnable())
        return;

    int activeTexture = mc::GlStateManager::sActiveTexture;
    int originalTexture = mc::GlStateManager::TEXTURES[activeTexture]->texture;
    
    OnRender(LevelRenderer_render_Hook_entity, LevelRenderer_render_Hook_partialTicks);

    mc::GlStateManager::bindTexture(originalTexture);
}

#endif // MICRO_DIAMOND_ENABLED