#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCESP.h"

#include <opend/ui/OpenD.h>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/util/mth/AABB.hpp>
#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/entity/Mob.hpp>
#include <libs/mc/entity/MobCategory.hpp>
#include <libs/mc/entity/Villager.hpp>
#include <libs/mc/entity/ArmorStand.hpp>
#include <libs/mc/entity/Dolphin.hpp>
#include <libs/mc/entity/eINSTANCEOF.h>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/rendering/Tesselator.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>


MCESP::MCESP(OpenD *opend)
    : OpenDToggleModule(opend, ("ESP"), OPEN_D_MESSAGE_RENDER_ESP, OPEN_D_TEXTURE_NULL),
      shouldRenderPlayerBox(true), shouldRenderPlayerTracer(true), playerColor(1.0f, 0.0f, 1.0f, 1.0f),
      shouldRenderMobBox(true), shouldRenderMobTracer(true), mobColor(0.0f, 1.0f, 0.0f, 1.0f),
      shouldRenderMonsterBox(true), shouldRenderMonsterTracer(true), monsterColor(1.0f, 0.0f, 0.0f, 1.0f)
{
}

void MCESP::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();

    GHUI::PushStyleColor(GHUICol_TableHeaderBg, GHVec4(0.0f, 0.0f, 0.0f, 0.0f));

    if (GHUI::BeginTable("OptionsTable", 4, GHUITableFlags_NoBordersInBody))
    {
        GHUI::TableSetupColumn("");
        GHUI::TableSetupColumn(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_ESP_BOX]);
        GHUI::TableSetupColumn(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_ESP_TRACER]);
        GHUI::TableSetupColumn(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_ESP_COLOR]);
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

        addOption(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_ESP_PLAYER], "player", shouldRenderPlayerBox, shouldRenderPlayerTracer, playerColor);
        addOption(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_ESP_MOB], "mob", shouldRenderMobBox, shouldRenderMobTracer, mobColor);
        addOption(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_ESP_MONSTER], "monster", shouldRenderMonsterBox, shouldRenderMonsterTracer, monsterColor);

        GHUI::EndTable();
    }

    GHUI::PopStyleColor();
}

void MCESP::SyncConfig(toml::table &config)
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

    syncRenderOption("player", shouldRenderPlayerBox, shouldRenderPlayerTracer, playerColor);
    syncRenderOption("mob", shouldRenderMobBox, shouldRenderMobTracer, mobColor);
    syncRenderOption("monster", shouldRenderMonsterBox, shouldRenderMonsterTracer, monsterColor);
}

void MCESP::drawBox(mc::BufferBuilder *builder, const mc::Vec3 &box, Color &color)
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

void MCESP::drawBoxLines(mc::BufferBuilder *builder, const mc::Vec3 &box, Color &color)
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

void MCESP::renderEsp(float partialTicks, bool onEndCall)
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

        if (!mc::Entity::instanceof(entity, mc::LivingEntity::GetType()))
            continue;
        if (mc::Entity::instanceof(entity, mc::ArmorStand::GetType()))
            continue;

        mc::LivingEntity *livingEntity = reinterpret_cast<mc::LivingEntity*>(entity.get());
        unsigned long long entityType = livingEntity->invoke_GetType();
        mc::MobCategory *mobCategory = mc::MobCategory::getCategory(entityType);

        bool isPlayer = mc::Entity::instanceof(entity, mc::ePlayer);
        bool isMob = mc::Entity::instanceof(entity, mc::eMob);
        bool isFriendly = mc::Entity::instanceof(entity, mc::eVillager) ||
                          mc::Entity::instanceof(entity, mc::eDolphin) ||
                          (mobCategory && mobCategory->isFriendly());
        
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
        
        Color color;
        
        if (isPlayer)
        {
            color = {playerColor[0], playerColor[1], playerColor[2], playerColor[3]};

            if (!shouldRenderPlayerBox)
                goto BOX_END;
        }
        else if (isMob)
        {
            if (isFriendly)
            {
                color = {mobColor[0], mobColor[1], mobColor[2], mobColor[3]};
                
                if (!shouldRenderMobBox)
                    goto BOX_END;
            }
            else
            {
                color = {monsterColor[0], monsterColor[1], monsterColor[2], monsterColor[3]};
                
                if (!shouldRenderMonsterBox)
                    goto BOX_END;
            }
        }

        mc::GlStateManager::pushMatrix();
        mc::GlStateManager::translatef(-box_size.x / 2, 0, -box_size.z / 2);

        if (!onEndCall)
            drawBox(builder, box_size, color);
        drawBoxLines(builder, box_size, color);

        mc::GlStateManager::popMatrix();

    BOX_END:
        if (isPlayer)
        {
            if (!shouldRenderPlayerTracer)
                goto TRACER_END;
        }
        else if (isMob)
        {
            if (isFriendly)
            {
                if (!shouldRenderMobTracer)
                    goto TRACER_END;
            }
            else
            {
                if (!shouldRenderMonsterTracer)
                    goto TRACER_END;
            }
        }
        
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

void MCESP::LevelRenderer_renderEntities_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> *entity, mc::Culler *culler, float partialTicks)
{
    if (!IsEnable())
        return;
    
    LevelRenderer_renderEntities_Hook_partialTicks = partialTicks;
}

void MCESP::LevelRenderer_renderEntities_Hook_BeginCall()
{
    if (!IsEnable())
        return;
    
    renderEsp(LevelRenderer_renderEntities_Hook_partialTicks, false);
}

void MCESP::LevelRenderer_renderEntities_Hook_EndCall()
{
    if (!IsEnable())
        return;
    
    renderEsp(LevelRenderer_renderEntities_Hook_partialTicks, true);
}

#endif // MICRO_DIAMOND_ENABLED
