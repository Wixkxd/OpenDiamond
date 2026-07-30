#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCChestESP.h"

#include <opend/ui/OpenD.h>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/block/Block.hpp>
#include <libs/mc/block/BlockEntity.hpp>
#include <libs/mc/entity/vehicle/Minecart.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/entity/vehicle/MinecartChest.hpp>
#include <libs/mc/entity/eINSTANCEOF.h>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/Tesselator.hpp>
#include <libs/mc/rendering/GameRenderer.hpp>
#include <libs/mc/util/mth/AABB.hpp>


MCChestESP::MCChestESP(OpenD *opend)
    : OpenDToggleModule(opend, ("ChestESP"), OPEN_D_MESSAGE_RENDER_CHEST_ESP, OPEN_D_TEXTURE_NULL)
    , shouldRenderChestBox(true), shouldRenderChestTracer(true), chestColor(1.0f, 0.66f, 0.0f, 1.0f)
    , shouldRenderTrappedChestBox(true), shouldRenderTrappedChestTracer(true), trappedChestColor(1.0f, 0.125f, 0.0f, 1.0f)
    , shouldRenderEnderChestBox(true), shouldRenderEnderChestTracer(true), enderChestColor(0.0f, 1.0f, 1.0f, 1.0f)
    , shouldRenderShulkerBoxBox(true), shouldRenderShulkerBoxTracer(true), shulkerBoxColor(0.66f, 0.0f, 1.0f, 1.0f)
    , shouldRenderMinecartChestBox(true), shouldRenderMinecartChestTracer(true), minecartChestColor(1.0f, 0.35f, 0.0f, 1.0f)
{
}

void MCChestESP::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();

    GHUI::PushStyleColor(GHUICol_TableHeaderBg, GHVec4(0.0f, 0.0f, 0.0f, 0.0f));

    if (GHUI::BeginTable("OptionsTable", 4, GHUITableFlags_NoBordersInBody))
    {
        GHUI::TableSetupColumn("");
        GHUI::TableSetupColumn(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_CHEST_ESP_BOX]);
        GHUI::TableSetupColumn(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_CHEST_ESP_TRACER]);
        GHUI::TableSetupColumn(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_CHEST_ESP_COLOR]);
        GHUI::TableHeadersRow();

        auto addOption = [&](const char *label, const char *id, bool &box, bool &tracer, float *color) {
            std::string str_id(id);

            GHUI::TableNextRow();

            // Label
            GHUI::TableSetColumnIndex(0);
            GHUI::Text(label);

            // Box
            GHUI::TableSetColumnIndex(1);
            GHUI::ToggleSwitch(("##" + str_id + "_box").c_str(), &box);

            { // Tracer
                GHUI::TableSetColumnIndex(2);
                GHUI::ToggleSwitch(("##" + str_id + "_tracer").c_str(), &tracer);
            }

            // Color
            GHUI::TableSetColumnIndex(3);
            GHUI::ColorEdit4(("##" + str_id + "_color").c_str(), color, GHUIColorEditFlags_NoInputs);

            InsertConfig((str_id + "_box").c_str(), box);
            InsertConfig((str_id + "_tracer").c_str(), tracer);
            InsertConfig((str_id + "_color").c_str(), (int)uint(GHColor(color[0], color[1], color[2], color[3])));
        };

        addOption(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_CHEST_ESP_CHEST], "chest", shouldRenderChestBox, shouldRenderChestTracer, chestColor);
        addOption(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_CHEST_ESP_TRAPPED_CHEST], "trapped_chest", shouldRenderTrappedChestBox, shouldRenderTrappedChestTracer, trappedChestColor);
        addOption(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_CHEST_ESP_ENDER_CHEST], "ender_chest", shouldRenderEnderChestBox, shouldRenderEnderChestTracer, enderChestColor);
        addOption(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_CHEST_ESP_SHULKER_BOX], "shulker_box", shouldRenderShulkerBoxBox, shouldRenderShulkerBoxTracer, shulkerBoxColor);
        addOption(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_CHEST_ESP_MINECART_CHEST], "minecart_chest", shouldRenderMinecartChestBox, shouldRenderMinecartChestTracer, minecartChestColor);

        GHUI::EndTable();
    }

    GHUI::PopStyleColor();
}

void MCChestESP::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);

    auto syncRenderOption = [&](const char* id, bool &box, bool &tracer, float color[4]) {
        box = GetConfig((std::string(id) + "_box").c_str(), true);
#if OPEND_EDITION >= OPEND_EDITION_PRO
        tracer = GetConfig((std::string(id) + "_tracer").c_str(), true);
#else
        tracer = false;
#endif

        auto colorValue = GetConfig((std::string(id) + "_color").c_str(), (int)uint(GHColor(color[0], color[1], color[2], color[3])));
        GHVec4 colorVec = GHColor(colorValue);
        color[0] = colorVec.x; color[1] = colorVec.y;
        color[2] = colorVec.z; color[3] = colorVec.w;
    };

    syncRenderOption("chest", shouldRenderChestBox, shouldRenderChestTracer, chestColor);
    syncRenderOption("trapped_chest", shouldRenderTrappedChestBox, shouldRenderTrappedChestTracer, trappedChestColor);
    syncRenderOption("ender_chest", shouldRenderEnderChestBox, shouldRenderEnderChestTracer, enderChestColor);
    syncRenderOption("shulker_box", shouldRenderShulkerBoxBox, shouldRenderShulkerBoxTracer, shulkerBoxColor);
    syncRenderOption("minecart_chest", shouldRenderMinecartChestBox, shouldRenderMinecartChestTracer, minecartChestColor);
}

void MCChestESP::drawBox(mc::BufferBuilder *builder, const mc::Vec3 &box, Color &color)
{
    mc::GlStateManager::color4f(color.r, color.g, color.b, color.a * 0.25);
    builder->begin(mc::BufferBuilder::DrawMode::QUADS_STRIP);

    builder->vertex(0,     0,     0    );
    builder->vertex(box.x, 0,     0    );
    builder->vertex(box.x, box.y, 0    );
    builder->vertex(0,     box.y, 0    );

    builder->vertex(0,     0,     box.z);
    builder->vertex(box.x, 0,     box.z);
    builder->vertex(box.x, box.y, box.z);
    builder->vertex(0,     box.y, box.z);

    builder->vertex(0,     box.y, 0    );
    builder->vertex(box.x, box.y, 0    );
    builder->vertex(box.x, box.y, box.z);
    builder->vertex(0,     box.y, box.z);

    builder->vertex(0,     0,    0     );
    builder->vertex(box.x, 0,    0     );
    builder->vertex(box.x, 0,    box.z );
    builder->vertex(0,     0,    box.z );

    builder->vertex(0,     0,     0    );
    builder->vertex(0,     box.y, 0    );
    builder->vertex(0,     box.y, box.z);
    builder->vertex(0,     0,     box.z);

    builder->vertex(box.x, 0,     0    );
    builder->vertex(box.x, box.y, 0    );
    builder->vertex(box.x, box.y, box.z);
    builder->vertex(box.x, 0,     box.z);

    builder->end();
}

void MCChestESP::drawBoxLines(mc::BufferBuilder *builder, const mc::Vec3 &box, Color &color)
{
    mc::GlStateManager::color4f(color.r, color.g, color.b, color.a);
    builder->begin(mc::BufferBuilder::DrawMode::LINES);

    builder->vertex(0,     0,     0    );
    builder->vertex(box.x, 0,     0    );

    builder->vertex(box.x, 0,     0    );
    builder->vertex(box.x, 0,     box.z);

    builder->vertex(box.x, 0,     box.z);
    builder->vertex(0,     0,     box.z);

    builder->vertex(0,     0,     box.z);
    builder->vertex(0,     0,     0    );

    builder->vertex(0,     box.y, 0    );
    builder->vertex(box.x, box.y, 0    );

    builder->vertex(box.x, box.y, 0    );
    builder->vertex(box.x, box.y, box.z);

    builder->vertex(box.x, box.y, box.z);
    builder->vertex(0,     box.y, box.z);

    builder->vertex(0,     box.y, box.z);
    builder->vertex(0,     box.y, 0    );

    builder->vertex(0,     0,     0    );
    builder->vertex(0,     box.y, 0    );

    builder->vertex(box.x, 0,     0    );
    builder->vertex(box.x, box.y, 0    );

    builder->vertex(box.x, 0,     box.z);
    builder->vertex(box.x, box.y, box.z);

    builder->vertex(0,     0,     box.z);
    builder->vertex(0,     box.y, box.z);

    builder->end();
}

void MCChestESP::renderEsp(mc_boost::shared_ptr<mc::BlockEntity> blockEntity, double posx, double posy, double posz, float partialTicks, bool onEndCall)
{
    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();

    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;

    mc::Level *level = blockEntity->getLevel();
    if (!level)
        return;
    
    mc::Block *block = blockEntity->getBlock();
    const mc::BlockPos &blockPos = blockEntity->pos;
    
    const int blockId = block->getId();

    BlockType blockType;
    if (blockId == 54)
        blockType = BlockType::CHEST;
    else if (blockId == 146)
        blockType = BlockType::TRAPPED_CHEST;
    else if (blockId == 130)
        blockType = BlockType::ENDER_CHEST;
    else if (blockId >= 219 && blockId <= 234)
        blockType = BlockType::SHULKER_BOX;
    else
        return;

    Color color;
    switch (blockType)
    {
        case BlockType::CHEST:
            color = {chestColor[0], chestColor[1], chestColor[2], chestColor[3]};
            break;
        case BlockType::TRAPPED_CHEST:
            color = {trappedChestColor[0], trappedChestColor[1], trappedChestColor[2], trappedChestColor[3]};
            break;
        case BlockType::ENDER_CHEST:
            color = {enderChestColor[0], enderChestColor[1], enderChestColor[2], enderChestColor[3]};
            break;
        case BlockType::SHULKER_BOX:
            color = {shulkerBoxColor[0], shulkerBoxColor[1], shulkerBoxColor[2], shulkerBoxColor[3]};
            break;
        default:
            return;
    }

    mc::GlStateManager::pushMatrix();
    {
        mc::GlStateManager::disableCull();
        mc::GlStateManager::disableLighting();
        if (!onEndCall)
            mc::GlStateManager::disableDepthTest();
        mc::GlStateManager::disableAlphaTest();
        mc::GlStateManager::disableFog();
        mc::GlStateManager::disableTexture();
        mc::GlStateManager::enableBlend();
        mc::GlStateManager::blendFunc(MC_GL_SRC_ALPHA, MC_GL_ONE_MINUS_SRC_ALPHA);

        {
            mc::GlStateManager::translatef(posx, posy, posz);

            mc::GlStateManager::pushMatrix();

            float tracerX = 0.5f;
            float tracerZ = 0.5f;

            if (blockId == 54 || blockId == 146) // Chest or Trapped chest
            {
                if (level->getBlockId(blockPos.x + 1, blockPos.y, blockPos.z) == blockId) {
                    mc::GlStateManager::scalef(2.0f, 1.0f, 1.0f);
                    tracerX += 0.5f;
                } else if (level->getBlockId(blockPos.x, blockPos.y, blockPos.z + 1) == blockId) {
                    mc::GlStateManager::scalef(1.0f, 1.0f, 2.0f);
                    tracerZ += 0.5f;
                } else if (level->getBlockId(blockPos.x - 1, blockPos.y, blockPos.z) == blockId || 
                        level->getBlockId(blockPos.x, blockPos.y, blockPos.z - 1) == blockId) {
                    mc::GlStateManager::popMatrix();
                    goto END;
                }
            }

            if (blockId >= 219 && blockId <= 234) // Shulker box
            {
                mc::BlockState *blockState = block->invoke_getBlockState(blockEntity->getData());
                mc::AABB *aabb = block->invoke_getOutlineAABB(blockState, level, blockPos);
                mc::GlStateManager::scalef(aabb->max.x - aabb->min.x, aabb->max.y - aabb->min.y, aabb->max.z - aabb->min.z);
            }

            minecraft->gameRenderer->turnOffLightLayer(0.0);
            
            mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

            {
                if (blockType == BlockType::CHEST && !shouldRenderChestBox) goto ESP_END;
                else if (blockType == BlockType::TRAPPED_CHEST && !shouldRenderTrappedChestBox) goto ESP_END;
                else if (blockType == BlockType::ENDER_CHEST && !shouldRenderEnderChestBox) goto ESP_END;
                else if (blockType == BlockType::SHULKER_BOX && !shouldRenderShulkerBoxBox) goto ESP_END;
                
                if (!onEndCall)
                {
                    mc::GlStateManager::color4f(color.r, color.g, color.b, color.a * 0.25);

                    builder->begin(mc::BufferBuilder::DrawMode::QUADS_STRIP);

                    builder->vertex(0, 0, 0);
                    builder->vertex(1, 0, 0);
                    builder->vertex(1, 1, 0);
                    builder->vertex(0, 1, 0);

                    builder->vertex(0, 0, 1);
                    builder->vertex(1, 0, 1);
                    builder->vertex(1, 1, 1);
                    builder->vertex(0, 1, 1);

                    builder->vertex(0, 1, 0);
                    builder->vertex(1, 1, 0);
                    builder->vertex(1, 1, 1);
                    builder->vertex(0, 1, 1);

                    builder->vertex(0, 0, 0);
                    builder->vertex(1, 0, 0);
                    builder->vertex(1, 0, 1);
                    builder->vertex(0, 0, 1);

                    builder->vertex(0, 0, 0);
                    builder->vertex(0, 1, 0);
                    builder->vertex(0, 1, 1);
                    builder->vertex(0, 0, 1);

                    builder->vertex(1, 0, 0);
                    builder->vertex(1, 1, 0);
                    builder->vertex(1, 1, 1);
                    builder->vertex(1, 0, 1);
                    
                    builder->end();
                }

                mc::GlStateManager::color4f(color.r, color.g, color.b, color.a);

                builder->begin(mc::BufferBuilder::DrawMode::LINES);

                builder->vertex(0, 0, 0);
                builder->vertex(1, 0, 0);
                builder->vertex(1, 1, 0);
                builder->vertex(0, 1, 0);

                builder->vertex(0, 0, 1);
                builder->vertex(1, 0, 1);
                builder->vertex(1, 1, 1);
                builder->vertex(0, 1, 1);

                builder->vertex(0, 1, 0);
                builder->vertex(1, 1, 0);
                builder->vertex(1, 1, 1);
                builder->vertex(0, 1, 1);

                builder->vertex(0, 0, 0);
                builder->vertex(1, 0, 0);
                builder->vertex(1, 0, 1);
                builder->vertex(0, 0, 1);

                builder->vertex(0, 0, 0);
                builder->vertex(0, 1, 0);
                builder->vertex(0, 1, 1);
                builder->vertex(0, 0, 1);

                builder->vertex(1, 0, 0);
                builder->vertex(1, 1, 0);
                builder->vertex(1, 1, 1);
                builder->vertex(1, 0, 1);

                builder->vertex(0, 0, 0);
                builder->vertex(0, 0, 1);
                builder->vertex(1, 0, 1);
                builder->vertex(1, 0, 0);
                
                builder->vertex(0, 1, 0);
                builder->vertex(0, 1, 1);
                builder->vertex(1, 1, 1);
                builder->vertex(1, 1, 0);
                
                builder->end();
            }

        ESP_END:
            mc::GlStateManager::popMatrix();

            if ((blockType == BlockType::CHEST && !shouldRenderChestTracer) ||
                (blockType == BlockType::TRAPPED_CHEST && !shouldRenderTrappedChestTracer) ||
                (blockType == BlockType::ENDER_CHEST && !shouldRenderEnderChestTracer) ||
                (blockType == BlockType::SHULKER_BOX && !shouldRenderShulkerBoxTracer))
                goto END;
            
            float yaw = (me->yaw - me->yaw_old) * partialTicks + me->yaw_old;
            float pitch = (me->pitch - me->pitch_old) * partialTicks + me->pitch_old;

            float yaw_rad = yaw * M_PI / 180.0f;
            float pitch_rad = pitch * M_PI / 180.0f;

            float dx = sin(yaw_rad) * cos(pitch_rad);
            float dy = sin(pitch_rad);
            float dz = cos(yaw_rad) * cos(pitch_rad);

            mc::Vec3 eye_pos(
                (me->position.x - me->prevPos.x) * partialTicks + me->prevPos.x + -dx,
                (me->position.y - me->prevPos.y) * partialTicks + me->prevPos.y + me->invoke_getEyeHeight() + -dy,
                (me->position.z - me->prevPos.z) * partialTicks + me->prevPos.z + dz
            );

            mc::GlStateManager::color4f(color.r, color.g, color.b, color.a);

            builder->begin(mc::BufferBuilder::DrawMode::LINES);

            builder->vertex(tracerX, 0.5f, tracerZ);
            builder->vertex(
                eye_pos.x - blockPos.x,
                eye_pos.y - blockPos.y,
                eye_pos.z - blockPos.z
            );

            builder->end();
        }
    
    END:
        minecraft->gameRenderer->turnOnLightLayer(0.0);
        mc::GlStateManager::color4f(1.0f, 1.0f, 1.0f, 1.0f);
        mc::GlStateManager::enableCull();
        mc::GlStateManager::enableTexture();
        mc::GlStateManager::enableAlphaTest();
        if (!onEndCall)
            mc::GlStateManager::enableDepthTest();
        mc::GlStateManager::enableFog();
        mc::GlStateManager::enableLighting();
    }
    mc::GlStateManager::popMatrix();
}

void MCChestESP::renderEsp(float partialTicks, bool onEndCall)
{
    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> player = minecraft->thePlayer;
    if (!player)
        return;
    
    mc::Level *level = player->level;
    if (!level)
        return;
    
    mc::Vec3 me_pos(
        (player->position.x - player->prevPos.x) * partialTicks + player->prevPos.x,
        (player->position.y - player->prevPos.y) * partialTicks + player->prevPos.y,
        (player->position.z - player->prevPos.z) * partialTicks + player->prevPos.z
    );
    
    for (mc_boost::shared_ptr<mc::Entity> &entity : level->entities)
    {
        if (entity.get() == player.get())
            continue;

        if (!mc::Entity::instanceof(entity, mc::eMinecartChest))
            continue;
        
        mc::GlStateManager::disableCull();
        mc::GlStateManager::disableLighting();
        if (!onEndCall)
            mc::GlStateManager::disableDepthTest();
        mc::GlStateManager::disableFog();
        mc::GlStateManager::disableTexture();
        mc::GlStateManager::enableBlend();
        mc::GlStateManager::blendFunc(MC_GL_SRC_ALPHA, MC_GL_ONE_MINUS_SRC_ALPHA);
        mc::GlStateManager::pushMatrix();

        mc::Vec3 target_pos(
            (entity->position.x - entity->prevPos.x) * partialTicks + entity->prevPos.x,
            (entity->position.y - entity->prevPos.y) * partialTicks + entity->prevPos.y,
            (entity->position.z - entity->prevPos.z) * partialTicks + entity->prevPos.z
        );
        entity->prevPos = entity->position;

        mc::Vec3 box_size(
            entity->boundingBox->max.x - entity->boundingBox->min.x,
            entity->boundingBox->max.y - entity->boundingBox->min.y,
            entity->boundingBox->max.z - entity->boundingBox->min.z
        );

        mc::GlStateManager::translatef(
            target_pos.x - me_pos.x,
            target_pos.y - me_pos.y,
            target_pos.z - me_pos.z
        );

        mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();
        
        Color color(minecartChestColor[0], minecartChestColor[1], minecartChestColor[2], minecartChestColor[3]);

        if (!shouldRenderMinecartChestBox)
            goto BOX_END;

        mc::GlStateManager::pushMatrix();
        mc::GlStateManager::translatef(-box_size.x / 2, 0, -box_size.z / 2);

        if (!onEndCall)
            drawBox(builder, box_size, color);
        drawBoxLines(builder, box_size, color);

        mc::GlStateManager::popMatrix();

    BOX_END:
        if (!shouldRenderMinecartChestTracer)
            goto TRACER_END;
        
        {
            float yaw = (player->yaw - player->yaw_old) * partialTicks + player->yaw_old;
            float pitch = (player->pitch - player->pitch_old) * partialTicks + player->pitch_old;

            float yaw_rad = yaw * M_PI / 180.0f;
            float pitch_rad = pitch * M_PI / 180.0f;

            float dx = sin(yaw_rad) * cos(pitch_rad);
            float dy = sin(pitch_rad);
            float dz = cos(yaw_rad) * cos(pitch_rad);

            mc::Vec3 eye_pos(
                me_pos.x + -dx,
                me_pos.y + player->invoke_getEyeHeight() + -dy,
                me_pos.z + dz
            );

            mc::GlStateManager::color4f(color.r, color.g, color.b, color.a);

            builder->begin(mc::BufferBuilder::DrawMode::LINES);

            builder->vertex(0, box_size.y / 2, 0);
            builder->vertex(
                eye_pos.x - target_pos.x,
                eye_pos.y - target_pos.y,
                eye_pos.z - target_pos.z
            );

            builder->end();
        }
        
    TRACER_END:
        mc::GlStateManager::color4f(1.0f, 1.0f, 1.0f, 1.0f);
        mc::GlStateManager::popMatrix();
        mc::GlStateManager::enableCull();
        if (!onEndCall)
            mc::GlStateManager::enableDepthTest();
        mc::GlStateManager::enableTexture();
        mc::GlStateManager::enableFog();
        mc::GlStateManager::enableLighting();
    }
}

void MCChestESP::BlockEntityRenderDispatcher_render_Hook_GetArg(mc::BlockEntityRenderDispatcher *this__, mc_boost::shared_ptr<mc::BlockEntity> blockEntity, double posx, double posy, double posz, float partialTicks, int unk_i0, bool unk_b0, float unk_f1, bool unk_b1)
{
    if (!IsEnable())
        return;
    
    BlockEntityRenderDispatcher_render_Hook_blockEntity = blockEntity;
    BlockEntityRenderDispatcher_render_Hook_posx = posx;
    BlockEntityRenderDispatcher_render_Hook_posy = posy;
    BlockEntityRenderDispatcher_render_Hook_posz = posz;
    BlockEntityRenderDispatcher_render_Hook_partialTicks = partialTicks;
}

void MCChestESP::BlockEntityRenderDispatcher_render_Hook_BeginCall()
{
    if (!IsEnable())
        return;

    renderEsp(
        BlockEntityRenderDispatcher_render_Hook_blockEntity,
        BlockEntityRenderDispatcher_render_Hook_posx,
        BlockEntityRenderDispatcher_render_Hook_posy,
        BlockEntityRenderDispatcher_render_Hook_posz,
        BlockEntityRenderDispatcher_render_Hook_partialTicks,
        false
    );
}

void MCChestESP::BlockEntityRenderDispatcher_render_Hook_EndCall()
{
    if (!IsEnable())
        return;
    
    renderEsp(
        BlockEntityRenderDispatcher_render_Hook_blockEntity,
        BlockEntityRenderDispatcher_render_Hook_posx,
        BlockEntityRenderDispatcher_render_Hook_posy,
        BlockEntityRenderDispatcher_render_Hook_posz,
        BlockEntityRenderDispatcher_render_Hook_partialTicks,
        true
    );
}

void MCChestESP::LevelRenderer_renderEntities_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> *entity, mc::Culler *culler, float partialTicks)
{
    if (!IsEnable())
        return;
    
    LevelRenderer_renderEntities_Hook_partialTicks = partialTicks;
}

void MCChestESP::LevelRenderer_renderEntities_Hook_BeginCall()
{
    if (!IsEnable())
        return;
    
    renderEsp(LevelRenderer_renderEntities_Hook_partialTicks, false);
}

void MCChestESP::LevelRenderer_renderEntities_Hook_EndCall()
{
    if (!IsEnable())
        return;
    
    renderEsp(LevelRenderer_renderEntities_Hook_partialTicks, true);
}

#endif // MICRO_DIAMOND_ENABLED
