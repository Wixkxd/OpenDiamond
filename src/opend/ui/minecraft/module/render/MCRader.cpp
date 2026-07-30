#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCRader.h"
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/entity/eINSTANCEOF.h>
#include <libs/mc/entity/Monster.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/util/Timer.hpp>


MCRader::MCRader(OpenD *opend)
    : OpenDOverlayModule(opend, ("Rader"), OPEN_D_MESSAGE_RENDER_RADER, OPEN_D_TEXTURE_NULL),
      backgroundColor(0.315f, 0.0f, 0.25f, 0.5f), rounding(5.0f),
      radarSize(200.0f), radarScale(4.0f), compressionFactor(0.7f), enableVerticalFade(true),

      includeNonLivingEntities(true), nonLivingEntitiesColor(0.4f, 0.4f, 0.4f, 0.25f), nonLivingEntitiesScale{3.5f},
      includePlayers(true), playersColor(1.0f, 0.0f, 1.0f, 1.0f), playersScale{3.5f},
      includeMonsters(true), monstersColor(1.0f, 0.0f, 0.0f, 1.0f), monstersScale{3.5f},
      includeMobs(true), mobsColor(0.0f, 1.0f, 0.0f, 1.0f), mobsScale{3.5f}
{
}

void MCRader::ModuleConfigMenu()
{
    OpenDOverlayModule::ModuleConfigMenu();

    GHUI::ColorEdit4("BackgroundColor", backgroundColor, GHUIColorEditFlags_NoInputs);
    GHUI::SliderFloat("Rounding", &rounding, 0.0f, 10.0f);
    
    GHUI::Separator();

    GHUI::SliderFloat("Radar size", &radarSize, 100.0f, 500.0f, "%.0f");
    GHUI::SliderFloat("Radar scale", &radarScale, 1.0f, 10.0f, "%.1f");
    GHUI::SliderFloat("Compression factor", &compressionFactor, 0.0f, 0.7f, "%.3f");
    GHUI::ToggleSwitch("Enable vertical fade", &enableVerticalFade);

    GHUI::Separator();

    GHUI::PushStyleColor(GHUICol_TableHeaderBg, GHVec4(0.0f, 0.0f, 0.0f, 0.0f));

    if (GHUI::BeginTable("OptionsTable", 5, GHUITableFlags_NoBordersInBody))
    {
        GHUI::TableSetupColumn("");
        GHUI::TableSetupColumn("Include");
        GHUI::TableSetupColumn("Color");
        GHUI::TableSetupColumn("Scale");
        GHUI::TableHeadersRow();

        auto addOption = [&](const char *label, const char *id, bool &include, float *color, float &scale) {
            std::string str_id(id);

            GHUI::TableNextRow();

            // Label
            GHUI::TableSetColumnIndex(0);
            GHUI::Text(label);

            // Include
            GHUI::TableSetColumnIndex(1);
            GHUI::ToggleSwitch(("##" + str_id + "_include").c_str(), &include);

            // Color
            GHUI::TableSetColumnIndex(2);
            GHUI::ColorEdit4(("##" + str_id + "_color").c_str(), color, GHUIColorEditFlags_NoInputs);

            // Scale
            GHUI::TableSetColumnIndex(3);
            GHUI::PushItemWidth(GHUI::GetContentRegionAvail().x);
            GHUI::SliderFloat(("##" + str_id + "_scale").c_str(), &scale, 0.0f, 7.5f);
            GHUI::PopItemWidth();

            InsertConfig((str_id + "_include").c_str(), include);
            InsertConfig((str_id + "_color").c_str(), (int) uint(GHColor(color[0], color[1], color[2], color[3])));
            InsertConfig((str_id + "_scale").c_str(), scale);
        };

        addOption("NonLivingEntities", "non_living_entities", includeNonLivingEntities, nonLivingEntitiesColor, nonLivingEntitiesScale);
        addOption("Players", "players", includePlayers, playersColor, playersScale);
        addOption("Monsters", "monsters", includeMonsters, monstersColor, monstersScale);
        addOption("Mobs", "mobs", includeMobs, mobsColor, mobsScale);

        GHUI::EndTable();
    }

    GHUI::PopStyleColor();

    InsertConfig("background_color", (int) uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
    InsertConfig("rounding", rounding);
    
    InsertConfig("radar_size", radarSize);
    InsertConfig("radar_scale", radarScale);
    InsertConfig("compression_factor", compressionFactor);
    InsertConfig("enable_vertical_fade", enableVerticalFade);
}

void MCRader::SyncConfig(toml::table &config)
{
    OpenDOverlayModule::SyncConfig(config);

    auto ibackgroundColor = GetConfig("background_color", (int) uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
    GHVec4 v4backgroundColor = GHColor(ibackgroundColor);
    backgroundColor[0] = v4backgroundColor.x; backgroundColor[1] = v4backgroundColor.y;
    backgroundColor[2] = v4backgroundColor.z; backgroundColor[3] = v4backgroundColor.w;

    rounding = GetConfig("rounding", rounding);

    radarSize = GetConfig("radar_size", radarSize);
    radarScale = GetConfig("radar_scale", radarScale);
    compressionFactor = GetConfig("compression_factor", compressionFactor);
    enableVerticalFade = GetConfig("enable_vertical_fade", enableVerticalFade);

    auto syncRenderOption = [&](const char* id, bool &include, float color[4], float &scale) {
        include = GetConfig((std::string(id) + "_include").c_str(), true);

        auto colorValue = GetConfig((std::string(id) + "_color").c_str(), (int) uint(GHColor(color[0], color[1], color[2], color[3])));
        GHVec4 colorVec = GHColor(colorValue);
        color[0] = colorVec.x; color[1] = colorVec.y;
        color[2] = colorVec.z; color[3] = colorVec.w;

        scale = GetConfig((std::string(id) + "_scale").c_str(), scale);
    };

    syncRenderOption("non_living_entities", includeNonLivingEntities, nonLivingEntitiesColor, nonLivingEntitiesScale);
    syncRenderOption("players", includePlayers, playersColor, playersScale);
    syncRenderOption("monsters", includeMonsters, monstersColor, monstersScale);
    syncRenderOption("mobs", includeMobs, mobsColor, mobsScale);
}

bool MCRader::IsValidTarget(const mc_boost::shared_ptr<mc::Entity> &entity, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &player)
{
    if (entity.get() == player.get())
        return false;
    
    if (!mc::Entity::instanceof(entity, mc::eLivingEntity))
        return includeNonLivingEntities;
    
    if (mc::Entity::instanceof(entity, mc::ePlayer))
        return includePlayers;
    
    if (mc::Entity::instanceof(entity, mc::eMonster))
        return includeMonsters;
    
    if (mc::Entity::instanceof(entity, mc::eMob))
        return includeMobs;
    
    return false;
}

void MCRader::GetEntityParam(const mc_boost::shared_ptr<mc::Entity> &entity, float *color, float &scale)
{
    float *srcColor = nullptr;

    if (!mc::Entity::instanceof(entity, mc::eLivingEntity))
    {
        srcColor = nonLivingEntitiesColor;
        scale = nonLivingEntitiesScale;
    }
    else if (mc::Entity::instanceof(entity, mc::ePlayer))
    {
        srcColor = playersColor;
        scale = playersScale;
    }
    else if (mc::Entity::instanceof(entity, mc::eMonster))
    {
        srcColor = monstersColor;
        scale = monstersScale;
    }
    else if (mc::Entity::instanceof(entity, mc::eMob))
    {
        srcColor = mobsColor;
        scale = mobsScale;
    }

    if (srcColor)
    {
        color[0] = srcColor[0];
        color[1] = srcColor[1];
        color[2] = srcColor[2];
        color[3] = srcColor[3];
    }
    else
    {
        color[0] = 1.0f;
        color[1] = 1.0f;
        color[2] = 1.0f;
        color[3] = 1.0f;
    }
}

void MCRader::Main()
{
    if (!IsEnable())
        return;

    auto drawRader = [=, this]()
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;
        
        auto player = minecraft->thePlayer;
        if (!player)
            return;
        
        mc::Level *level = player->level;
        if (!level)
            return;

        float partialTicks = minecraft->timer->partialTicks;
        
        // Uses thread storage
        mc::Vec3 *playerPos = player->getPos(partialTicks);

        const float yawDiff = std::fmod(player->yaw - player->yaw_old + 540.0f, 360.0f) - 180.0f;
        const float yawDegrees = player->yaw_old + yawDiff * partialTicks;
        const float yawRadians = (180.0f - yawDegrees) * (3.14159265f / 180.0f);

        const float cosYaw = std::cos(yawRadians);
        const float sinYaw = std::sin(yawRadians);

        GHVec2 radarPos = GHUI::GetFormPos();
        const float radarRadius = radarSize * 0.5f;
        const float maxDistance = 100.0f;

        GHDrawList *drawList = GHUI::GetFormDrawList();

        for (const auto &entity : player->level->entities)
        {
            if (!IsValidTarget(entity, player) || entity.get() == player.get())
                continue;

            float color[4];
            float iconScale;
            GetEntityParam(entity, color, iconScale);

            mc::Vec3 pos = {
                entity->prevPos.x + (entity->position.x - entity->prevPos.x) * partialTicks,
                entity->prevPos.y + (entity->position.y - entity->prevPos.y) * partialTicks,
                entity->prevPos.z + (entity->position.z - entity->prevPos.z) * partialTicks};

            if (enableVerticalFade)
            {
                float dy = float(pos.y - playerPos->y);
                float verticalDistance = std::abs(dy);

                const float maxVerticalDistance = 20.0f;
                const float minAlpha = 0.2f;

                float factor = 1.0f - std::min(verticalDistance / maxVerticalDistance, 1.0f);
                color[3] *= (factor * (1.0f - minAlpha) + minAlpha);
            }

            float dx = float(pos.x - playerPos->x);
            float dz = float(pos.z - playerPos->z);

            float distance = std::sqrt(dx * dx + dz * dz);
            
            if (distance > 0.0f)
            {
                float compression = 1.0f - (distance / maxDistance) * compressionFactor;
                compression = std::max(compression, 1.0f - compressionFactor);
                dx *= compression;
                dz *= compression;
            }

            float rotatedX = dx * cosYaw - dz * sinYaw;
            float rotatedY = dx * sinYaw + dz * cosYaw;

            float x = rotatedX * radarScale;
            float y = rotatedY * radarScale;

            GHVec2 point = {
                radarPos.x + radarRadius + x,
                radarPos.y + radarRadius + y};

            drawList->AddCircleFilled(point, iconScale, GHColor(color[0], color[1], color[2], color[3]));
        }

        drawList->AddCircleFilled({radarPos.x + radarRadius, radarPos.y + radarRadius}, 3.0f, GH_COL32(255, 255, 255, 255));
    };

    Overlay("rader", drawRader, {radarSize, radarSize},
            uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])),
            {10.0f, 10.0f}, rounding);
}

#endif // MICRO_DIAMOND_ENABLED