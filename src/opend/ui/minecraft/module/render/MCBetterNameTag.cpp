#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCBetterNameTag.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/entity/ItemEntity.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/item/Item.hpp>
#include <libs/mc/entity/EquipmentSlot.hpp>
#include <libs/mc/rendering/EntityRenderDispatcher.hpp>
#include <libs/mc/rendering/PlayerRenderer.hpp>
#include <libs/mc/rendering/TextureAtlasSprite.hpp>
#include <libs/mc/rendering/Renderer.hpp>
#include <libs/mc/rendering/GameRenderer.hpp>
#include <libs/mc/client/file/File.hpp>
#include <libs/mc/client/file/FileInputStream.hpp>
#include <opend/infrastructure/resource/TextureData.h>
#include <libs/mc/util/Camera.hpp>
#include <libs/mc/util/Timer.hpp>
#include <libs/mc/util/swprintf.hpp>
#include <libs/mc/util/mth/AABB.hpp>
#include <libs/mc/block/Block.hpp>
#include <opend/ui/OpenD.h>
#include <opend/ui/ghui/ghui.h>
#include <opend/ui/minecraft/module/misc/MCRoleTag.h>
#include <opend/ui/minecraft/MCRoleManager.h> // Added for MCRoleManager
#include <opend/ui/minecraft/MCPlayerTeam.h> // Added for team color support
#include <utils/strUtils.h>

GHU32 ApplyAlpha(GHU32 color, float alpha)
{
    return (color & 0x00FFFFFF) | ((GHU32)(((color >> 24) & 0xFF) * alpha) << 24);
}

// ===== Configuration Constants =====
namespace
{
    // Layout Constants (unified)
    constexpr float INDICATOR_HEIGHT = 0.0f; // Used for both name tags and HP indicators
    constexpr float INDICATOR_VERTICAL_OFFSET = 0.3f; // Used for both name tags and HP indicators
    constexpr float NAMETAG_HORIZONTAL_PADDING = 7.0f;
    constexpr float NAMETAG_VERTICAL_PADDING = 2.0f;
    constexpr float HP_HORIZONTAL_PADDING = 6.0f;
    constexpr float HP_VERTICAL_PADDING = 1.0f;
    constexpr float BORDER_RADIUS = 5.0f;

    // New constants for icon
    constexpr float ICON_SIZE = 16.0f;
    constexpr float ICON_PADDING_BETWEEN_TEXT = 0.5f;
    
    // Equipment display constants
    constexpr float EQUIPMENT_ITEM_SIZE = 40.0f;          // 背景枠のサイズ（大きめ）
    constexpr float EQUIPMENT_ICON_SIZE = 35.0f;          // アイテムアイコンのサイズ（背景より小さく）
    constexpr float EQUIPMENT_SPACING = 4.0f;             // アイテム間のスペースを増加
    constexpr float EQUIPMENT_NAMETAG_PADDING = 2.0f;     // NameTagとの間の最小パディングを増加
    constexpr float EQUIPMENT_ITEM_PADDING = 4.0f;        // アイテム枠内のパディング
    
    // Durability bar constants
    constexpr float DURABILITY_BAR_HEIGHT = 2.0f;
    constexpr float DURABILITY_BAR_WIDTH_RATIO = 0.8f; // アイテムサイズに対する比率
    constexpr float DURABILITY_BAR_OFFSET = 3.0f; 

    // Behavior Constants
    constexpr float MIN_Z_THRESHOLD = 0.1f;
    constexpr float SCREEN_BOUNDS_MARGIN = 1.5f;
    constexpr float DEFAULT_MAX_HEALTH = 20.0f;

    // Scaling Constants
    constexpr float BASE_DISTANCE = 10.0f; // Reference distance for normal size
    constexpr float MIN_SCALE = 0.3f;      // Minimum scale factor
    constexpr float MAX_SCALE = 2.0f;      // Maximum scale factor
    constexpr float SCALE_FALLOFF = 0.8f;  // How quickly scale decreases with distance

    // Color Constants
    constexpr GHU32 WHITE_COLOR = GH_COL32(255, 255, 255, 255);
    constexpr GHU32 BLACK_BG_COLOR = GH_COL32(0, 0, 0, 128);
    constexpr GHU32 HP_BG_COLOR = GH_COL32(0, 0, 0, 160);
    constexpr GHU32 BORDER_COLOR = GH_COL32(255, 255, 255, 96);
    constexpr GHU32 HEALTH_BAR_BG = GH_COL32(64, 64, 64, 255);
    constexpr GHU32 HIGH_HEALTH_COLOR = GH_COL32(0, 255, 0, 255);
    constexpr GHU32 MID_HEALTH_COLOR = GH_COL32(255, 255, 0, 255);
    constexpr GHU32 LOW_HEALTH_COLOR = GH_COL32(255, 0, 0, 255);
}

// ===== Main Module Functions =====

void MCBetterNameTag::Main()
{
    // Patch the original nametag rendering
    //kernel_write_value(0x0330F26C, IsEnable() ? 0x4E800020 : 0x9421FFA0);

    if (IsEnable())
    {
        RenderAllPlayerNameTags();
        if (config.showEntities)
        {
            RenderAllEntityNameTags();
        }
    }
}

void MCBetterNameTag::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();
    
#if OPEND_EDITION == OPEND_EDITION_DEV || OPEND_EDITION == OPEND_EDITION_PRO
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_BETTER_NAME_TAG_HP_INDICATOR], &config.hpIndicator);
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_BETTER_NAME_TAG_INVISIBLE], &config.invisible);
#endif

#if OPEND_EDITION == OPEND_EDITION_DEV || OPEND_EDITION == OPEND_EDITION_PRO || OPEND_EDITION == OPEND_EDITION_PREMIUM
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_BETTER_NAME_TAG_WALL_PENETRATION], &config.wallPenetration); // TODO: Add to message table
#endif

#if OPEND_EDITION == OPEND_EDITION_DEV || OPEND_EDITION == OPEND_EDITION_PRO
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_BETTER_NAME_TAG_SHOW_PLAYER_EQUIPMENT], &config.showPlayerEquipment);
#endif
    
    // Entity options
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_BETTER_NAME_TAG_SHOW_ENTITIES], &config.showEntities);
    if (config.showEntities)
    {
        GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_BETTER_NAME_TAG_SHOW_MOBS_DEPRECATED], &config.showMobs);
#if OPEND_EDITION == OPEND_EDITION_DEV || OPEND_EDITION == OPEND_EDITION_PRO
        if(config.showMobs) GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_BETTER_NAME_TAG_SHOW_MOB_EQUIPMENT], &config.showMobEquipment);
#endif
        
        GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_BETTER_NAME_TAG_SHOW_ITEMS], &config.showItems);
        if (config.showItems)
        {
            GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_BETTER_NAME_TAG_SHOW_ITEM_DURABILITY], &config.showItemDurability);
        }
        GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_BETTER_NAME_TAG_SHOW_OTHER_ENTITIES], &config.showOtherEntities);
    }
    
    // Team color options
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_BETTER_NAME_TAG_SHOW_TEAM_COLORS], &config.showTeamColors);
    
    SaveConfigToTable();
}

void MCBetterNameTag::SyncConfig(toml::table &configTable)
{
    OpenDToggleModule::SyncConfig(configTable);
    
    InitializeDefaultConfig();
    LoadConfigFromTable(configTable);
    ApplyEditionRestrictions();
}

// ===== Configuration Management Implementation =====

void MCBetterNameTag::InitializeDefaultConfig()
{
    // 基本設定
    config.showEntities = false;
    config.showMobs = true;
    config.showItems = true;
    config.showOtherEntities = false;
    config.showItemDurability = true;
    config.showTeamColors = true;
    config.showEquipmentDurability = true;
    
    // エディション制限設定（デフォルトでfalse、エディションチェック後に設定）
    config.hpIndicator = false;
    config.wallPenetration = false;
    config.invisible = false;
    config.showPlayerEquipment = false;
    config.showMobEquipment = false;
}

void MCBetterNameTag::LoadConfigFromTable(toml::table &configTable)
{
    config.showEntities = GetConfig("showEntities", false);
    config.showMobs = GetConfig("showMobs", true);
    config.showItems = GetConfig("showItems", true);
    config.showItemDurability = GetConfig("showItemDurability", true);
    config.showOtherEntities = GetConfig("showOtherEntities", false);
    config.showTeamColors = GetConfig("showTeamColors", true);
    
#if OPEND_EDITION == OPEND_EDITION_DEV || OPEND_EDITION == OPEND_EDITION_PRO || OPEND_EDITION == OPEND_EDITION_PREMIUM
    config.wallPenetration = GetConfig("wallPenetration", true);
    config.invisible = GetConfig("invisible", true);
#endif

#if OPEND_EDITION == OPEND_EDITION_DEV || OPEND_EDITION == OPEND_EDITION_PRO
    config.hpIndicator = GetConfig("hpIndicator", true);
    config.showPlayerEquipment = GetConfig("showPlayerEquipment", true);
    config.showMobEquipment = GetConfig("showMobEquipment", true);
#endif
}

void MCBetterNameTag::SaveConfigToTable()
{
    InsertConfig("hpIndicator", config.hpIndicator);
    InsertConfig("wallPenetration", config.wallPenetration);
    InsertConfig("invisible", config.invisible);
    InsertConfig("showEntities", config.showEntities);
    InsertConfig("showMobs", config.showMobs);
    InsertConfig("showItems", config.showItems);
    InsertConfig("showItemDurability", config.showItemDurability);
    InsertConfig("showOtherEntities", config.showOtherEntities);
    InsertConfig("showTeamColors", config.showTeamColors);
    InsertConfig("showPlayerEquipment", config.showPlayerEquipment);
    InsertConfig("showMobEquipment", config.showMobEquipment);
}

void MCBetterNameTag::ApplyEditionRestrictions()
{
#if OPEND_EDITION == OPEND_EDITION_FREE
    config.wallPenetration = false;
    config.invisible = false;
    config.showPlayerEquipment = false;
    config.showMobEquipment = false;
#endif

#if OPEND_EDITION == OPEND_EDITION_FREE || OPEND_EDITION == OPEND_EDITION_PREMIUM
    config.hpIndicator = false;
    config.showPlayerEquipment = false;
    config.showMobEquipment = false;
#endif
}

bool MCBetterNameTag::IsConfigValid() const
{
    // Basic validation - can be extended as needed
    return true;
}

void MCBetterNameTag::GameRenderer_renderNameTagInWorld_Hook_GetArg(mc::Font *font, mstd::wstring const &name, float arg3, float arg4, float arg5, int arg6, float arg7, float arg8, bool arg9, bool arg10, int arg11, float arg12)
{
    renderName = UCS2ToUTF8(name.c_str());
}

bool MCBetterNameTag::GameRenderer_renderNameTagInWorld_Hook_SkipReal()
{
    if (!IsEnable())
        return false;

    GameData gameData = GetGameData();
    if (!gameData.IsValid())
        return false;

    for (auto player : gameData.level->players)
        if (renderName == player->getDisplayName())
            return true;
    for (auto entity : gameData.level->entities)
        if (renderName == entity->getDisplayName())
            return config.showEntities;
    return false;
}

// ===== Core Rendering Logic =====

void MCBetterNameTag::RenderAllPlayerNameTags()
{
    GameData gameData = GetGameData();
    if (!gameData.IsValid())
        return;

    // Check if rendering is prohibited
    if (operation_prohibited)
    {
        return;
    }

    float partialTicks = GetPartialTicks(gameData.minecraft);

    for (auto &player : gameData.level->players)
    {
        if (player.get() == gameData.me.get() && gameData.gameRenderer->getCameraThirdPerson() == 0)
            continue; // Skip self
        if(!config.invisible && gameData.me->isInvisibleTo(player)) 
            continue;

        RenderPlayerNameTag(gameData, player, partialTicks);
    }
}

MCBetterNameTag::GameData MCBetterNameTag::GetGameData() const
{
    GameData data;
    data.minecraft = mc::Minecraft::GetInstance();

    if (data.minecraft)
    {
        data.me = data.minecraft->thePlayer;
        if (data.me)
        {
            data.level = data.me->level;
            if (data.level)
            {
                data.gameRenderer = data.minecraft->gameRenderer;
            }
        }
    }

    return data;
}

float MCBetterNameTag::GetPartialTicks(mc::Minecraft *minecraft) const
{
    // Use hook value as primary source
    return minecraft->timer->partialTicks;
}

void MCBetterNameTag::RenderPlayerNameTag(GameData &gameData, mc_boost::shared_ptr<mc::Player> &player, float partialTicks)
{
    // Cast player to entity for unified processing
    mc_boost::shared_ptr<mc::Entity> entity;
    entity.init(static_cast<mc::Entity*>(player.get()), nullptr);
    
    // Use unified entity rendering
    RenderEntityNameTag(gameData, entity, partialTicks);
}


// ===== Unified Rendering Methods Implementation =====

template<typename EntityType>
MCBetterNameTag::RenderContext MCBetterNameTag::CreateRenderContext(GameData& gameData, mc_boost::shared_ptr<EntityType>& entity, float partialTicks)
{
    RenderContext context;
    context.gameData = gameData;
    context.partialTicks = partialTicks;
    context.distance = CalculateDistanceToEntity(entity, partialTicks);
    context.scale = CalculateDistanceScale(context.distance);
    context.alpha = entity->invoke_isSneaking() ? 0.5f : 1.0f;
    
    // Add FOV scaling
    gameData.minecraft->gameRenderer->getFovAndAspect(context.currentFov, context.aspect, gameData.minecraft->timer->partialTicks, true);
    float defaultFov = 70.0f;
    float fovScale = tanf(defaultFov * (M_PI / 180.0f) * 0.5f) / tanf(context.currentFov * (M_PI / 180.0f) * 0.5f);
    context.scale *= fovScale;
    
    return context;
}

template<typename EntityType>
float MCBetterNameTag::CalculateDistanceToEntity(mc_boost::shared_ptr<EntityType>& entity, float partialTicks) const
{
    GameData gameData = GetGameData();
    if (!gameData.IsValid())
        return 0.0f;

    mc::Vec3 *camPos = mc::Camera::getCameraPos(gameData.me.get(), partialTicks);
    if (!camPos)
        return 0.0f;

    // Calculate entity's interpolated position
    mc::Vec3 entityPos(
        entity->prevPos.x + (entity->position.x - entity->prevPos.x) * partialTicks,
        entity->prevPos.y + (entity->position.y - entity->prevPos.y) * partialTicks,
        entity->prevPos.z + (entity->position.z - entity->prevPos.z) * partialTicks);

    mc::Vec3 diff = entityPos - *camPos;
    return sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
}

template<typename EntityType>
mc::Vec3 MCBetterNameTag::CalculateEntityPosition(mc_boost::shared_ptr<EntityType>& entity, float height, float verticalOffset, float partialTicks) const
{
    return mc::Vec3(
        entity->prevPos.x + (entity->position.x - entity->prevPos.x) * partialTicks,
        entity->prevPos.y + (entity->position.y - entity->prevPos.y) * partialTicks + entity->height + height + verticalOffset,
        entity->prevPos.z + (entity->position.z - entity->prevPos.z) * partialTicks);
}

template<typename EntityType>
bool MCBetterNameTag::CheckWallPenetration(const mc::Vec3& worldPos, const GameData& gameData, float partialTicks)
{
    if (config.wallPenetration)
        return true; // Wall penetration enabled, always visible
        
    mc::Vec3 *camPos = mc::Camera::getCameraPos(gameData.me.get(), partialTicks);
    if (!camPos)
        return false;
        
    return HasLineOfSight(*camPos, worldPos);
}

// Template instantiations
template MCBetterNameTag::RenderContext MCBetterNameTag::CreateRenderContext<mc::Player>(GameData&, mc_boost::shared_ptr<mc::Player>&, float);
template MCBetterNameTag::RenderContext MCBetterNameTag::CreateRenderContext<mc::Entity>(GameData&, mc_boost::shared_ptr<mc::Entity>&, float);
template float MCBetterNameTag::CalculateDistanceToEntity<mc::Player>(mc_boost::shared_ptr<mc::Player>&, float) const;
template float MCBetterNameTag::CalculateDistanceToEntity<mc::Entity>(mc_boost::shared_ptr<mc::Entity>&, float) const;
template mc::Vec3 MCBetterNameTag::CalculateEntityPosition<mc::Player>(mc_boost::shared_ptr<mc::Player>&, float, float, float) const;
template mc::Vec3 MCBetterNameTag::CalculateEntityPosition<mc::Entity>(mc_boost::shared_ptr<mc::Entity>&, float, float, float) const;
template bool MCBetterNameTag::CheckWallPenetration<mc::Player>(const mc::Vec3&, const GameData&, float);
template bool MCBetterNameTag::CheckWallPenetration<mc::Entity>(const mc::Vec3&, const GameData&, float);

// Health processing template instantiations
template struct MCBetterNameTag::HealthInfo<mc::Player>;
template struct MCBetterNameTag::HealthInfo<mc::Entity>;
template bool MCBetterNameTag::RenderHPIndicatorIfEnabled<mc::Player>(const RenderContext&, mc_boost::shared_ptr<mc::Player>&, GHVec2&);
template bool MCBetterNameTag::RenderHPIndicatorIfEnabled<mc::Entity>(const RenderContext&, mc_boost::shared_ptr<mc::Entity>&, GHVec2&);
template float MCBetterNameTag::CalculateHPIndicatorHeight<mc::Player>(mc_boost::shared_ptr<mc::Player>&, float) const;
template float MCBetterNameTag::CalculateHPIndicatorHeight<mc::Entity>(mc_boost::shared_ptr<mc::Entity>&, float) const;
template void MCBetterNameTag::RenderHealthIndicator<mc::Player>(const GameData&, mc_boost::shared_ptr<mc::Player>&, GHVec2, float, float);
template void MCBetterNameTag::RenderHealthIndicator<mc::Entity>(const GameData&, mc_boost::shared_ptr<mc::Entity>&, GHVec2, float, float);

// ===== Layout Calculator Implementation =====

MCBetterNameTag::LayoutDimensions MCBetterNameTag::LayoutCalculator::CalculateNameTagLayout(const std::string& text, float scale)
{
    GHVec2 textSize = GHUI::CalcTextSize(text.c_str());
    return LayoutDimensions(textSize, scale, NAMETAG_HORIZONTAL_PADDING, NAMETAG_VERTICAL_PADDING);
}

MCBetterNameTag::LayoutDimensions MCBetterNameTag::LayoutCalculator::CalculateHPLayout(const std::string& healthText, float scale)
{
    GHVec2 textSize = GHUI::CalcTextSize(healthText.c_str());
    return LayoutDimensions(textSize, scale, HP_HORIZONTAL_PADDING, HP_VERTICAL_PADDING);
}

GHVec2 MCBetterNameTag::LayoutCalculator::CalculateIconPosition(const GHVec2& nameTagPos, const LayoutDimensions& nameTagLayout, float iconSize, float scale)
{
    // Left edge of text (including padding)
    float text_left_edge = nameTagPos.x - (nameTagLayout.scaledTextSize.x * 0.5f) - nameTagLayout.scaledPaddingH;
    // Right edge of icon (including padding between icon and text)
    float icon_right_edge_with_padding = text_left_edge - (ICON_PADDING_BETWEEN_TEXT * scale);
    // Left edge of icon
    float icon_left_edge = icon_right_edge_with_padding - iconSize;

    return GHVec2(icon_left_edge, nameTagPos.y);
}

GHVec2 MCBetterNameTag::LayoutCalculator::CalculateHPBarPosition(const GHVec2& hpTextPos, const LayoutDimensions& hpLayout, float scale)
{
    float barY = hpTextPos.y + hpLayout.scaledTextSize.y * 0.5f + 1 * scale;
    return GHVec2(hpTextPos.x, barY);
}

float MCBetterNameTag::LayoutCalculator::CalculateVerticalSpacing(const LayoutDimensions& topLayout, const LayoutDimensions& bottomLayout, float scale)
{
    return (topLayout.totalHeight / 2.0f) + (bottomLayout.totalHeight / 2.0f) + (1.0f * scale); // 1.0f spacing between elements
}

// ===== Unified Helper Methods =====

std::string MCBetterNameTag::GetUnifiedEntityName(mc_boost::shared_ptr<mc::Entity>& entity) const
{
    if (IsPlayer(entity)) {
        mc_boost::shared_ptr<mc::Player> player;
        player.init(static_cast<mc::Player*>(entity.get()), nullptr);
        return GetPlayerName(player);
    } else {
        return GetEntityName(entity);
    }
}

float MCBetterNameTag::CalculateUnifiedHPIndicatorHeight(mc_boost::shared_ptr<mc::Entity>& entity, float scale) const
{
    if (!IsLivingEntity(entity)) return 0.0f;
    
    // Get health info for living entities
    float health = 0.0f;
    if (IsPlayer(entity)) {
        mc::Player* player = static_cast<mc::Player*>(entity.get());
        health = player->getHealth();
    } else {
        mc::LivingEntity* livingEntity = static_cast<mc::LivingEntity*>(entity.get());
        health = livingEntity->getHealth();
    }
    
    std::string healthText = FormatHealthText(health);
    LayoutDimensions hpLayout = LayoutCalculator::CalculateHPLayout(healthText, scale);
    
    float barHeight = 2 * scale;
    return hpLayout.totalHeight + barHeight + 1 * scale; // text + padding + bar + bar_offset
}

void MCBetterNameTag::RenderUnifiedHealthIndicator(const GameData& gameData, mc_boost::shared_ptr<mc::Entity>& entity, GHVec2 screenPos, float scale, float alpha)
{
    if (!IsLivingEntity(entity)) return;
    
    GHDrawList *drawList = GHUI::GetBackgroundDrawList();
    if (!drawList) return;

    // Get health info based on entity type
    float currentHealth = 0.0f;
    float maxHealth = DEFAULT_MAX_HEALTH;
    
    if (IsPlayer(entity)) {
        mc::Player* player = static_cast<mc::Player*>(entity.get());
        currentHealth = player->getHealth();
        maxHealth = player->getMaxHealth();
    } else {
        mc::LivingEntity* livingEntity = static_cast<mc::LivingEntity*>(entity.get());
        currentHealth = livingEntity->getHealth();
        maxHealth = livingEntity->getMaxHealth();
    }
    
    if (maxHealth <= 0) maxHealth = DEFAULT_MAX_HEALTH;
    float healthPercent = std::min(1.0f, std::max(0.0f, currentHealth / maxHealth));
    
    // Format health text
    char buffer[32];
    sprintf(buffer, "%.0f HP", ceil(currentHealth));
    std::string healthText(buffer);
    
    // Calculate health color
    GHU32 healthColor;
    if (healthPercent > 0.6f)
        healthColor = HIGH_HEALTH_COLOR;
    else if (healthPercent > 0.3f)
        healthColor = MID_HEALTH_COLOR;
    else
        healthColor = LOW_HEALTH_COLOR;
    
    LayoutDimensions hpLayout = LayoutCalculator::CalculateHPLayout(healthText, scale);

    DrawTextWithBackground(drawList, screenPos, hpLayout.scaledTextSize, healthText, WHITE_COLOR, HP_BG_COLOR,
                           hpLayout.scaledPaddingH, hpLayout.scaledPaddingV, false, alpha, scale);

    // Calculate and draw health bar
    GHVec2 barPos = LayoutCalculator::CalculateHPBarPosition(screenPos, hpLayout, scale);
    float barWidth = (hpLayout.scaledTextSize.x + hpLayout.scaledPaddingH * 2 - 4 * scale);
    float barHeight = 2 * scale;
    float barRadius = 1.0f * scale;

    GHVec2 barMin(barPos.x - barWidth * 0.5f, barPos.y);
    GHVec2 barMax(barPos.x + barWidth * 0.5f, barPos.y + barHeight);

    // Apply alpha to health bar colors
    GHU32 finalHealthBarBg = ApplyAlpha(HEALTH_BAR_BG, alpha);
    GHU32 finalHealthColor = ApplyAlpha(healthColor, alpha);

    // Background bar
    drawList->AddRectFilled(barMin, barMax, finalHealthBarBg, barRadius);

    // Health bar
    if (healthPercent > 0)
    {
        GHVec2 healthBarMax(barMin.x + barWidth * healthPercent, barMax.y);
        drawList->AddRectFilled(barMin, healthBarMax, finalHealthColor, barRadius);
    }
}

void MCBetterNameTag::RenderUnifiedNameTag(const GameData& gameData, mc_boost::shared_ptr<mc::Entity>& entity, GHVec2 screenPos, float scale, float alpha)
{
    std::string entityName = GetUnifiedEntityName(entity);
    if (entityName.empty()) return;
    
    LayoutDimensions nameTagLayout = LayoutCalculator::CalculateNameTagLayout(entityName, scale);
    
    // Determine color based on entity type
    GHU32 entityColor;
    if (IsPlayer(entity)) {
        // Get team color for players
        mc_boost::shared_ptr<mc::Player> player;
        player.init(static_cast<mc::Player*>(entity.get()), nullptr);
        GHU32 teamColor = GetPlayerTeamColor(player);
        entityColor = (teamColor != WHITE_COLOR && config.showTeamColors) ? teamColor : WHITE_COLOR;
    } else if (IsItemEntity(entity)) {
        entityColor = GH_COL32(255, 255, 255, 255); // White for items
    } else {
        entityColor = GH_COL32(255, 255, 0, 255); // Yellow for other entities
    }
    
    GHDrawList *drawList = GHUI::GetBackgroundDrawList();
    if (!drawList) return;
    
    DrawTextWithBackground(drawList, screenPos, nameTagLayout.scaledTextSize, entityName, 
                          entityColor, BLACK_BG_COLOR, nameTagLayout.scaledPaddingH, nameTagLayout.scaledPaddingV, true, alpha, scale);
}

// ===== Health Processing Implementation =====

template<typename EntityType>
MCBetterNameTag::HealthInfo<EntityType>::HealthInfo(mc_boost::shared_ptr<EntityType>& entity)
{
    // Default implementation for entities that don't have health
    currentHealth = DEFAULT_MAX_HEALTH;
    maxHealth = DEFAULT_MAX_HEALTH;
    healthPercent = 1.0f;
    
    char buffer[32];
    sprintf(buffer, "%.0f HP", ceil(currentHealth));
    healthText = std::string(buffer);
    
    healthColor = HIGH_HEALTH_COLOR;
}

// Template specialization for Player (has health methods)
template<>
MCBetterNameTag::HealthInfo<mc::Player>::HealthInfo(mc_boost::shared_ptr<mc::Player>& player)
{
    currentHealth = player->getHealth();
    maxHealth = player->getMaxHealth();
    if (maxHealth <= 0) maxHealth = DEFAULT_MAX_HEALTH;
    
    healthPercent = std::min(1.0f, std::max(0.0f, currentHealth / maxHealth));
    
    char buffer[32];
    sprintf(buffer, "%.0f HP", ceil(currentHealth));
    healthText = std::string(buffer);
    
    // Calculate health color based on percentage
    if (healthPercent > 0.6f)
        healthColor = HIGH_HEALTH_COLOR;
    else if (healthPercent > 0.3f)
        healthColor = MID_HEALTH_COLOR;
    else
        healthColor = LOW_HEALTH_COLOR;
}

template<typename EntityType>
bool MCBetterNameTag::RenderHPIndicatorIfEnabled(const RenderContext& context, mc_boost::shared_ptr<EntityType>& entity, GHVec2& outNameTagPos)
{
    mc::Vec3 hpIndicatorWorldPos = CalculateEntityPosition(entity, INDICATOR_HEIGHT, INDICATOR_VERTICAL_OFFSET, context.partialTicks);
    
    if (!CheckWallPenetration<EntityType>(hpIndicatorWorldPos, context.gameData, context.partialTicks))
    {
        return false; // Obstruction found
    }

    GHVec2 hpIndicatorScreenPos;
    if (!WorldToScreen(hpIndicatorWorldPos, hpIndicatorScreenPos, context.gameData, context.partialTicks))
        return false;

    // Render HP indicator first
    RenderHealthIndicator(context.gameData, entity, hpIndicatorScreenPos, context.scale, context.alpha);

    // Calculate nametag position based on HP indicator's screen position and height
    float hpIndicatorHeight = CalculateHPIndicatorHeight(entity, context.scale);

    std::string entityName;
    if constexpr (std::is_same_v<EntityType, mc::Player>) {
        entityName = GetPlayerName(entity);
    } else {
        entityName = GetEntityName(entity);
    }
    LayoutDimensions nameTagLayout = LayoutCalculator::CalculateNameTagLayout(entityName, context.scale);
    float nameTagHeight = nameTagLayout.totalHeight;

    outNameTagPos.x = hpIndicatorScreenPos.x;
    outNameTagPos.y = hpIndicatorScreenPos.y - (hpIndicatorHeight / 2.0f) - nameTagLayout.scaledPaddingV - (nameTagHeight / 2.0f);
    
    return true;
}

template<typename EntityType>
float MCBetterNameTag::CalculateHPIndicatorHeight(mc_boost::shared_ptr<EntityType>& entity, float scale) const
{
    HealthInfo<EntityType> healthInfo(entity);
    LayoutDimensions hpLayout = LayoutCalculator::CalculateHPLayout(healthInfo.healthText, scale);
    
    float barHeight = 2 * scale;
    float totalHpHeight = hpLayout.totalHeight + barHeight + 1 * scale; // text + padding + bar + bar_offset
    return totalHpHeight;
}

template<typename EntityType>
void MCBetterNameTag::RenderHealthIndicator(const GameData& gameData, mc_boost::shared_ptr<EntityType>& entity, GHVec2 screenPos, float scale, float alpha)
{
    GHDrawList *drawList = GHUI::GetBackgroundDrawList();
    if (!drawList)
        return;

    HealthInfo<EntityType> healthInfo(entity);
    LayoutDimensions hpLayout = LayoutCalculator::CalculateHPLayout(healthInfo.healthText, scale);

    DrawTextWithBackground(drawList, screenPos, hpLayout.scaledTextSize, healthInfo.healthText, WHITE_COLOR, HP_BG_COLOR,
                           hpLayout.scaledPaddingH, hpLayout.scaledPaddingV, false, alpha, scale);

    // Calculate and draw health bar using LayoutCalculator
    GHVec2 barPos = LayoutCalculator::CalculateHPBarPosition(screenPos, hpLayout, scale);
    float barWidth = (hpLayout.scaledTextSize.x + hpLayout.scaledPaddingH * 2 - 4 * scale);
    float barHeight = 2 * scale;
    float barRadius = 1.0f * scale;

    GHVec2 barMin(barPos.x - barWidth * 0.5f, barPos.y);
    GHVec2 barMax(barPos.x + barWidth * 0.5f, barPos.y + barHeight);

    // Apply alpha to health bar colors
    GHU32 finalHealthBarBg = ApplyAlpha(HEALTH_BAR_BG, alpha);
    GHU32 finalHealthColor = ApplyAlpha(healthInfo.healthColor, alpha);

    // Background bar
    drawList->AddRectFilled(barMin, barMax, finalHealthBarBg, barRadius);

    // Health bar
    if (healthInfo.healthPercent > 0)
    {
        GHVec2 healthBarMax(barMin.x + barWidth * healthInfo.healthPercent, barMax.y);
        drawList->AddRectFilled(barMin, healthBarMax, finalHealthColor, barRadius);
    }
}

// ===== Entity Rendering Sub-methods Implementation =====






// ===== Distance Calculation Functions =====


float MCBetterNameTag::CalculateDistanceScale(float distance) const
{
    // より自然なスケーリング関数

    // 逆比例関数を使用してより自然なスケーリング
    float scale = BASE_DISTANCE / (distance + BASE_DISTANCE * 0.5f);

    // より滑らかなスケーリング曲線
    scale = pow(scale, SCALE_FALLOFF);

    // 最小・最大値でクランプ
    return std::max(MIN_SCALE, std::min(MAX_SCALE, scale));
}

// ===== World to Screen Conversion =====

bool MCBetterNameTag::WorldToScreen(const mc::Vec3 &worldPos, GHVec2 &screenOut, const GameData &gameData, float partialTicks)
{
    if (!gameData.IsValid())
        return false;

    // カメラ位置を正しい方法で取得
    mc::Vec3 *camPos = mc::Camera::getCameraPos(gameData.me.get(), partialTicks);
    if (!camPos)
        return false;

    mc::Vec3 rel = worldPos - *camPos;

    // プレイヤーの角度を補間して取得（GameRendererからではなくプレイヤーから）
    float yawDeg = gameData.me->yaw_old + (gameData.me->yaw - gameData.me->yaw_old) * partialTicks;
    float pitchDeg = gameData.me->pitch_old + (gameData.me->pitch - gameData.me->pitch_old) * partialTicks;

    // 三人称視点の処理（プレイヤーのGetThirdPersonViewメソッドを使用）
    if (gameData.me->GetThirdPersonView(false) == 2)
    {
        yawDeg += 180.0f;
        pitchDeg = -pitchDeg;
    }

    // Convert to radians
    float yaw = -yawDeg * (M_PI / 180.0f);
    float pitch = -pitchDeg * (M_PI / 180.0f);

    float fov, aspect;
    gameData.minecraft->gameRenderer->getFovAndAspect(fov, aspect, gameData.minecraft->timer->partialTicks, true);

    // Calculate camera basis vectors
    float sinYaw = sin(yaw), cosYaw = cos(yaw);
    float sinPitch = sin(pitch), cosPitch = cos(pitch);

    mc::Vec3 camForward(
        cosPitch * sinYaw,
        sinPitch,
        cosPitch * cosYaw);

    mc::Vec3 camRight(
        cosYaw,
        0,
        -sinYaw);

    mc::Vec3 camUp(
        camForward.y * camRight.z - camForward.z * camRight.y,
        camForward.z * camRight.x - camForward.x * camRight.z,
        camForward.x * camRight.y - camForward.y * camRight.x);

    // Project world position to camera space
    float x = rel.dot(camRight);
    float y = rel.dot(camUp);
    float z = rel.dot(camForward);

    // zの最小値を設定（見本のコードと同じように）
    z = std::max(z, 0.01f);

    // Convert to screen space
    float fovRad = fov * (M_PI / 180.0f);
    float halfTanFov = tan(fovRad * 0.5f);

    float ndcX = -x / (z * halfTanFov * aspect);
    float ndcY = y / (z * halfTanFov);

    GHUIIO &io = GHUI::GetIO();

    screenOut.x = (ndcX * 0.5f + 0.5f) * io.DisplaySize.x;
    screenOut.y = (1.0f - (ndcY * 0.5f + 0.5f)) * io.DisplaySize.y;

    return true;
}

mc::Vec3 MCBetterNameTag::CalculateCameraPosition(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &player, float partialTicks) const
{
    return mc::Vec3(
        player->prevPos.x + (player->position.x - player->prevPos.x) * partialTicks,
        player->prevPos.y + (player->position.y - player->prevPos.y) * partialTicks + player->invoke_getEyeHeight(),
        player->prevPos.z + (player->position.z - player->prevPos.z) * partialTicks);
}

MCBetterNameTag::CameraInfo MCBetterNameTag::GetCameraInfo(mc::GameRenderer *gameRenderer, mc::Minecraft *minecraft, float partialTicks) const
{
    CameraInfo info;
    info.yawDeg = gameRenderer->getCameraYRot(partialTicks);
    info.pitchDeg = gameRenderer->getCameraXRot(partialTicks);

    if (gameRenderer->getCameraThirdPerson() == 2)
    {
        info.yawDeg += 180.0f;
        info.pitchDeg = -info.pitchDeg;
    }

    minecraft->gameRenderer->getFovAndAspect(info.fov, info.aspect, minecraft->timer->partialTicks, true);
    return info;
}

MCBetterNameTag::CameraBasis MCBetterNameTag::CalculateCameraBasis(const CameraInfo &camera) const
{
    float yaw = camera.yawDeg * (M_PI / 180.0f);
    float pitch = camera.pitchDeg * (M_PI / 180.0f);

    float sinYaw = sin(yaw), cosYaw = cos(yaw);
    float sinPitch = sin(pitch), cosPitch = cos(pitch);

    CameraBasis basis;
    basis.forward = mc::Vec3(-sinYaw * cosPitch, -sinPitch, cosYaw * cosPitch);
    basis.right = mc::Vec3(cosYaw, 0, sinYaw);
    basis.up = CrossProduct(basis.right, basis.forward);
    basis.up = Normalize(basis.up);

    return basis;
}

mc::Vec3 MCBetterNameTag::CrossProduct(const mc::Vec3 &a, const mc::Vec3 &b) const
{
    return mc::Vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x);
}

mc::Vec3 MCBetterNameTag::Normalize(const mc::Vec3 &v) const
{
    float mag = sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    return (mag > 0.0f) ? mc::Vec3(v.x / mag, v.y / mag, v.z / mag) : mc::Vec3();
}

bool MCBetterNameTag::ProjectToScreen(const mc::Vec3 &rel, const CameraBasis &basis, const CameraInfo &camera, GHVec2 &screenOut) const
{
    float x = rel.dot(basis.right);
    float y = rel.dot(basis.up);
    float z = rel.dot(basis.forward);

    if (z <= MIN_Z_THRESHOLD)
        return false;

    float fovRad = camera.fov * (M_PI / 180.0f);
    float halfTanFov = tan(fovRad * 0.5f);

    float ndcX = x / (z * halfTanFov * camera.aspect);
    float ndcY = y / (z * halfTanFov);

    if (abs(ndcX) > SCREEN_BOUNDS_MARGIN || abs(ndcY) > SCREEN_BOUNDS_MARGIN)
        return false;

    GHUIIO &io = GHUI::GetIO();
    screenOut.x = (ndcX * 0.5f + 0.5f) * io.DisplaySize.x;
    screenOut.y = (0.5f - ndcY * 0.5f) * io.DisplaySize.y;

    return true;
}

// ===== Rendering Functions =====

void MCBetterNameTag::RenderNameTag(GameData &gameData, mc_boost::shared_ptr<mc::Player> &player, GHVec2 screenPos, float scale, float alpha)
{
    GHDrawList *drawList = GHUI::GetBackgroundDrawList();
    if (!drawList)
        return;

    std::string playerName = GetPlayerName(player);
    LayoutDimensions nameTagLayout = LayoutCalculator::CalculateNameTagLayout(playerName, scale);

    uint32_t fontColorArgb;
    
    // Check for team color first
    GHU32 teamColor = GetPlayerTeamColor(player);
    if (teamColor != WHITE_COLOR && config.showTeamColors)
    {
        fontColorArgb = teamColor;
    }
    else if (player->colourIndex == 0)
    {
        fontColorArgb = 0xFFFFFFFF;
    }
    else
    {
        fontColorArgb = mc::PlayerRenderer::getNametagColour(player->colourIndex);

        uint8_t a = (fontColorArgb >> 24) & 0xFF;
        uint8_t r = (fontColorArgb >> 16) & 0xFF;
        uint8_t g = (fontColorArgb >> 8) & 0xFF;
        uint8_t b = fontColorArgb & 0xFF;

        std::swap(r, b);

        fontColorArgb = (a << 24) | (r << 16) | (g << 8) | b;
    }

    // Calculate layout dimensions
    float scaledIconSize = nameTagLayout.scaledTextSize.y; // Icon size matches text height

    // Calculate text position (centered at screenPos.x)
    GHVec2 textScreenPos = screenPos;

    // Calculate icon position using LayoutCalculator
    GHVec2 iconPos = LayoutCalculator::CalculateIconPosition(screenPos, nameTagLayout, scaledIconSize, scale);
    
    // Render the player icon using dedicated function
    if(opend->getToggleModule().count("RoleIcon") && opend->getToggleModule().at("RoleIcon")->IsEnable())
        RenderPlayerIcon(drawList, iconPos, scaledIconSize, player, alpha);

    // Render the text with background
    DrawTextWithBackground(drawList, textScreenPos, nameTagLayout.scaledTextSize, playerName, fontColorArgb, BLACK_BG_COLOR,
                           nameTagLayout.scaledPaddingH, nameTagLayout.scaledPaddingV, true, alpha, scale);
}

// ===== Icon Rendering Functions =====

void MCBetterNameTag::RenderPlayerIcon(GHDrawList* drawList, const GHVec2& iconPos, float iconSize, 
                                      mc_boost::shared_ptr<mc::Player>& player, float alpha) const
{
    if (!drawList)
        return;

    // Calculate icon rectangle
    GHVec2 iconRectMin(iconPos.x, iconPos.y - iconSize * 0.5f);
    GHVec2 iconRectMax(iconPos.x + iconSize, iconPos.y + iconSize * 0.5f);

    // Draw background first
    float scale = iconSize / 16.0f; // Assuming 16 is the base icon size

    // Get the appropriate texture for this player
    GHTextureID textureId = GetPlayerIconTexture(player);
    
    // Draw the icon if texture is available
    if (textureId) 
    {
        DrawIconBackground(drawList, iconRectMin, iconRectMax, alpha, scale);
        GHU32 tintColor = ApplyAlpha(WHITE_COLOR, alpha);
        drawList->AddImage(textureId, iconRectMin, iconRectMax, GHVec2(0, 0), GHVec2(1, 1), tintColor);
    }

}

void MCBetterNameTag::DrawIconBackground(GHDrawList* drawList, const GHVec2& iconRectMin, 
                                        const GHVec2& iconRectMax, float alpha, float scale) const
{
    if (!drawList)
        return;

    float scaledBorderRadius = BORDER_RADIUS * scale;
    GHU32 finalBgColor = ApplyAlpha(BLACK_BG_COLOR, alpha);
    
    drawList->AddRectFilled(iconRectMin, iconRectMax, finalBgColor, scaledBorderRadius);
}

GHTextureID MCBetterNameTag::GetPlayerIconTexture(mc_boost::shared_ptr<mc::Player>& player) const
{
    return nullptr;

    MCRoleManager* roleManager = MCRoleManager::getInstance();
    // プレイヤー名からロールを抽出
    std::string miiName = MCPlayerInfo(player->firstUid.uid).getMiiName();
    std::vector<UserRole> playerRoles = MCRoleManager::extractRoles(miiName);
    
    if(playerRoles.empty()) return nullptr;

    // ロールの優先度順にソート
    roleManager->sortRolesByPriority(playerRoles);
    UserRole role = playerRoles[0];
    
    GHTextureID defaultIcon = opend->getTextureList()[roleManager->getRoleTexture(role)];
    return defaultIcon;
}

void MCBetterNameTag::RenderPlayerIconAdvanced(GHDrawList* drawList, const GHVec2& iconPos, float iconSize, 
                                              mc_boost::shared_ptr<mc::Player>& player, float alpha) const
{
    if (!drawList)
        return;

    GHVec2 iconRectMin(iconPos.x, iconPos.y - iconSize * 0.5f);
    GHVec2 iconRectMax(iconPos.x + iconSize, iconPos.y + iconSize * 0.5f);

    float scale = iconSize / 16.0f;
    
    // 背景描画
    DrawIconBackground(drawList, iconRectMin, iconRectMax, alpha, scale);

    // メインアイコン描画
    GHTextureID mainTexture = GetPlayerIconTexture(player);
    if (mainTexture) 
    {
        GHU32 tintColor = ApplyAlpha(WHITE_COLOR, alpha);
        drawList->AddImage(mainTexture, iconRectMin, iconRectMax, GHVec2(0, 0), GHVec2(1, 1), tintColor);
    }

}

void MCBetterNameTag::RenderHPIndicator(const GameData &gameData, mc_boost::shared_ptr<mc::Player> &player, GHVec2 screenPos, float scale, float alpha)
{
    GHDrawList *drawList = GHUI::GetBackgroundDrawList();
    if (!drawList)
        return;

    float health = player->getHealth();
    float maxHealth = player->getMaxHealth();
    if (maxHealth <= 0)
        maxHealth = DEFAULT_MAX_HEALTH; // Failsafe

    std::string healthText = FormatHealthText(health);
    GHVec2 textSize = GHUI::CalcTextSize(healthText.c_str());

    // Apply scaling
    GHVec2 scaledTextSize(textSize.x * scale, textSize.y * scale);

    float healthPercent = health / maxHealth;
    healthPercent = std::min(1.0f, std::max(0.0f, healthPercent)); // Clamp healthPercent
    GHU32 healthColor = GetHealthColor(healthPercent);

    DrawHealthIndicator(drawList, screenPos, scaledTextSize, healthText, healthColor,
                        healthPercent, alpha, scale);
}


std::string MCBetterNameTag::GetPlayerName(mc_boost::shared_ptr<mc::Player> &player) const
{
    return player->getDisplayName();
}

std::string MCBetterNameTag::FormatHealthText(float health) const
{
    char buffer[32];
    sprintf(buffer, "%.0f HP", ceil(health));
    return std::string(buffer);
}

GHU32 MCBetterNameTag::GetHealthColor(float healthPercent) const
{
    if (healthPercent > 0.6f)
        return HIGH_HEALTH_COLOR;
    if (healthPercent > 0.3f)
        return MID_HEALTH_COLOR;
    return LOW_HEALTH_COLOR;
}


namespace
{
    bool rayIntersectsAABB(const mc::Vec3 &rayOrigin, const mc::Vec3 &rayDir, const mc::AABB &aabb, double maxDistance)
    {
        double tmin = 0.0;
        double tmax = maxDistance;

        double invDirX = 1.0 / rayDir.x;
        double t1 = (aabb.min.x - rayOrigin.x) * invDirX;
        double t2 = (aabb.max.x - rayOrigin.x) * invDirX;

        tmin = std::max(tmin, std::min(t1, t2));
        tmax = std::min(tmax, std::max(t1, t2));

        if (tmax <= tmin)
            return false;

        double invDirY = 1.0 / rayDir.y;
        t1 = (aabb.min.y - rayOrigin.y) * invDirY;
        t2 = (aabb.max.y - rayOrigin.y) * invDirY;

        tmin = std::max(tmin, std::min(t1, t2));
        tmax = std::min(tmax, std::max(t1, t2));

        if (tmax <= tmin)
            return false;

        double invDirZ = 1.0 / rayDir.z;
        t1 = (aabb.min.z - rayOrigin.z) * invDirZ;
        t2 = (aabb.max.z - rayOrigin.z) * invDirZ;

        tmin = std::max(tmin, std::min(t1, t2));
        tmax = std::min(tmax, std::max(t1, t2));

        return tmax > tmin;
    }
}

bool MCBetterNameTag::HasLineOfSight(const mc::Vec3 &start, const mc::Vec3 &end) const
{
    GameData gameData = GetGameData();
    if (!gameData.IsValid())
        return true; // Failsafe

    mc::Vec3 direction = end - start;
    double maxDistance = sqrt(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
    direction = Normalize(direction);

    int x = static_cast<int>(std::floor(start.x));
    int y = static_cast<int>(std::floor(start.y));
    int z = static_cast<int>(std::floor(start.z));

    double invDirX = (direction.x == 0) ? std::numeric_limits<double>::max() : 1.0 / direction.x;
    double invDirY = (direction.y == 0) ? std::numeric_limits<double>::max() : 1.0 / direction.y;
    double invDirZ = (direction.z == 0) ? std::numeric_limits<double>::max() : 1.0 / direction.z;

    int stepX = (direction.x > 0) ? 1 : -1;
    int stepY = (direction.y > 0) ? 1 : -1;
    int stepZ = (direction.z > 0) ? 1 : -1;

    double tMaxX = (direction.x > 0) ? (std::floor(start.x + 1) - start.x) * invDirX : (start.x - std::floor(start.x)) * -invDirX;
    double tMaxY = (direction.y > 0) ? (std::floor(start.y + 1) - start.y) * invDirY : (start.y - std::floor(start.y)) * -invDirY;
    double tMaxZ = (direction.z > 0) ? (std::floor(start.z + 1) - start.z) * invDirZ : (start.z - std::floor(start.z)) * -invDirZ;

    while (true)
    {
        double currentDistance = std::min({tMaxX, tMaxY, tMaxZ});
        if (currentDistance > maxDistance)
        {
            break;
        }

        mc::BlockPos blockPos(x, y, z);
        mc::Block *block = gameData.level->getBlock(blockPos);

        if (block && block->getId() != 0)
        {
            int blockData = gameData.level->getBlockData(x, y, z);
            mc::BlockState *blockState = block->invoke_getBlockState(blockData);
            mc::AABB *aabb = block->invoke_getOutlineAABB(blockState, gameData.level, blockPos);

            if (aabb)
            {
                // Use a small epsilon for the ray-AABB check to avoid self-intersection at the start
                if (rayIntersectsAABB(start, direction, *aabb, maxDistance))
                {
                    return false; // Obstruction found
                }
            }
        }

        if (tMaxX < tMaxY)
        {
            if (tMaxX < tMaxZ)
            {
                x += stepX;
                tMaxX += std::abs(invDirX);
            }
            else
            {
                z += stepZ;
                tMaxZ += std::abs(invDirZ);
            }
        }
        else
        {
            if (tMaxY < tMaxZ)
            {
                y += stepY;
                tMaxY += std::abs(invDirY);
            }
            else
            {
                z += stepZ;
                tMaxZ += std::abs(invDirZ);
            }
        }
    }

    return true; // No obstruction
}

void MCBetterNameTag::DrawTextWithBackground(GHDrawList *drawList, const GHVec2 &screenPos, const GHVec2 &textSize,
                                             const std::string &text, GHU32 textColor, GHU32 bgColor,
                                             float paddingH, float paddingV, bool drawBorder, float alpha, float scale) const
{
    float scaledBorderRadius = BORDER_RADIUS * scale;
    float scaledBorderThickness = 1.0f * scale;

    GHVec2 rectMin(screenPos.x - textSize.x * 0.5f - paddingH, screenPos.y - textSize.y * 0.5f - paddingV);
    GHVec2 rectMax(screenPos.x + textSize.x * 0.5f + paddingH, screenPos.y + textSize.y * 0.5f + paddingV);

    // Apply alpha to colors
    GHU32 finalBgColor = ApplyAlpha(bgColor, alpha);
    GHU32 finalBorderColor = ApplyAlpha(BORDER_COLOR, alpha);
    GHU32 finalTextColor = ApplyAlpha(textColor, alpha);

    drawList->AddRectFilled(rectMin, rectMax, finalBgColor, scaledBorderRadius);

    if (drawBorder)
    {
        drawList->AddRect(rectMin, rectMax, finalBorderColor, scaledBorderRadius, 0, scaledBorderThickness);
    }

    // スケールしたフォントでテキストを描画
    float scaledFontSize = GHUI::GetFontSize() * scale;
    GHVec2 textPos(screenPos.x - textSize.x * 0.5f, screenPos.y - textSize.y * 0.5f);

    drawList->AddText(GHUI::GetFont(), scaledFontSize, textPos, finalTextColor, text.c_str());
}

void MCBetterNameTag::DrawHealthIndicator(GHDrawList *drawList, const GHVec2 &screenPos, const GHVec2 &textSize,
                                          const std::string &healthText, GHU32 healthColor, float healthPercent, float alpha, float scale) const
{
    float scaledPaddingH = HP_HORIZONTAL_PADDING * scale;
    float scaledPaddingV = HP_VERTICAL_PADDING * scale;

    DrawTextWithBackground(drawList, screenPos, textSize, healthText, WHITE_COLOR, HP_BG_COLOR,
                           scaledPaddingH, scaledPaddingV, false, alpha, scale);

    // スケールしたヘルスバーを描画
    float barWidth = (textSize.x + scaledPaddingH * 2 - 4 * scale);
    float barHeight = 2 * scale;
    float barRadius = 1.0f * scale;

    GHVec2 barMin(screenPos.x - barWidth * 0.5f, screenPos.y + textSize.y * 0.5f + 1 * scale);
    GHVec2 barMax(screenPos.x + barWidth * 0.5f, screenPos.y + textSize.y * 0.5f + 1 * scale + barHeight);

    // Apply alpha to health bar colors
    GHU32 finalHealthBarBg = ApplyAlpha(HEALTH_BAR_BG, alpha);
    GHU32 finalHealthColor = ApplyAlpha(healthColor, alpha);

    // 背景バー
    drawList->AddRectFilled(barMin, barMax, finalHealthBarBg, barRadius);

    // ヘルスバー
    if (healthPercent > 0)
    {
        GHVec2 healthBarMax(barMin.x + barWidth * healthPercent, barMax.y);
        drawList->AddRectFilled(barMin, healthBarMax, finalHealthColor, barRadius);
    }
}

// ===== Entity Support Implementation =====

void MCBetterNameTag::RenderAllEntityNameTags()
{
    GameData gameData = GetGameData();
    if (!gameData.IsValid())
        return;

    // Check if rendering is prohibited
    if (operation_prohibited)
    {
        return;
    }

    float partialTicks = GetPartialTicks(gameData.minecraft);

    for (auto &entity : gameData.level->entities)
    {
        // Skip players (they are handled separately)
        if (mc::Entity::instanceof(entity, mc::Player::GetType()))
            continue;
            
        // Skip self
        if (entity.get() == gameData.me.get())
            continue;

        // Check if we should render this entity
        if (!ShouldRenderEntity(entity))
            continue;

        RenderEntityNameTag(gameData, entity, partialTicks);
    }
}

void MCBetterNameTag::RenderEntityNameTag(GameData &gameData, mc_boost::shared_ptr<mc::Entity> &entity, float partialTicks)
{
    // Create unified render context
    RenderContext context;
    context.gameData = gameData;
    context.partialTicks = partialTicks;
    context.distance = CalculateDistanceToEntity(entity, partialTicks);
    context.scale = CalculateDistanceScale(context.distance);
    context.alpha = entity->invoke_isSneaking() ? 0.5f : 1.0f;
    
    // Add FOV scaling
    gameData.minecraft->gameRenderer->getFovAndAspect(context.currentFov, context.aspect, gameData.minecraft->timer->partialTicks, true);
    float defaultFov = 70.0f;
    float fovScale = tanf(defaultFov * (M_PI / 180.0f) * 0.5f) / tanf(context.currentFov * (M_PI / 180.0f) * 0.5f);
    context.scale *= fovScale;
    
    // Player-specific visibility check
    if (IsPlayer(entity) && !config.invisible && gameData.me->isInvisibleTo(static_cast<mc::Player*>(entity.get())))
        return;
    
    // Calculate screen position with HP indicator support for living entities
    GHVec2 nameTagScreenPos;
    bool hasValidPosition = false;
    
    if (config.hpIndicator && IsLivingEntity(entity)) {
        // HP indicator positioning for living entities
        mc::Vec3 hpIndicatorWorldPos = CalculateEntityPosition(entity, INDICATOR_HEIGHT, INDICATOR_VERTICAL_OFFSET, partialTicks);
        
        if (CheckWallPenetration<mc::Entity>(hpIndicatorWorldPos, gameData, partialTicks)) {
            GHVec2 hpIndicatorScreenPos;
            if (WorldToScreen(hpIndicatorWorldPos, hpIndicatorScreenPos, gameData, partialTicks)) {
                // Render HP indicator
                RenderUnifiedHealthIndicator(gameData, entity, hpIndicatorScreenPos, context.scale, context.alpha);
                
                // Calculate name tag position below HP indicator
                float hpIndicatorHeight = CalculateUnifiedHPIndicatorHeight(entity, context.scale);
                std::string entityName = GetUnifiedEntityName(entity);
                LayoutDimensions nameTagLayout = LayoutCalculator::CalculateNameTagLayout(entityName, context.scale);
                
                nameTagScreenPos.x = hpIndicatorScreenPos.x;
                nameTagScreenPos.y = hpIndicatorScreenPos.y - (hpIndicatorHeight / 2.0f) - nameTagLayout.scaledPaddingV - (nameTagLayout.totalHeight / 2.0f);
                hasValidPosition = true;
            }
        }
    } else {
        // Standard name tag positioning
        mc::Vec3 nameTagWorldPos = CalculateEntityPosition(entity, INDICATOR_HEIGHT, INDICATOR_VERTICAL_OFFSET, partialTicks);
        
        if (CheckWallPenetration<mc::Entity>(nameTagWorldPos, gameData, partialTicks)) {
            hasValidPosition = WorldToScreen(nameTagWorldPos, nameTagScreenPos, gameData, partialTicks);
        }
    }
    
    if (!hasValidPosition) return;
    
    // Render unified name tag
    RenderUnifiedNameTag(gameData, entity, nameTagScreenPos, context.scale, context.alpha);
    
    // Entity-specific equipment rendering
    if (IsPlayer(entity) && config.showPlayerEquipment) {
        mc_boost::shared_ptr<mc::Player> player;
        player.init(static_cast<mc::Player*>(entity.get()), nullptr);
        RenderPlayerEquipment(gameData, player, nameTagScreenPos, context.scale, context.alpha);
    } else if (IsMob(entity) && config.showMobEquipment) {
        mc_boost::shared_ptr<mc::Mob> mob;
        mob.init(static_cast<mc::Mob*>(entity.get()), nullptr);
        RenderMobEquipment(gameData, mob, nameTagScreenPos, context.scale, context.alpha);
    }
    
    // Item durability for item entities
    if (IsItemEntity(entity) && config.showItemDurability && HasDurability(entity)) {
        std::string entityName = GetUnifiedEntityName(entity);
        LayoutDimensions nameTagLayout = LayoutCalculator::CalculateNameTagLayout(entityName, context.scale);
        RenderItemDurabilityBar(entity, nameTagScreenPos, nameTagLayout.totalWidth, nameTagLayout.totalHeight, context.scale, context.alpha);
    }
}

// ===== Entity Utility Functions =====


std::string MCBetterNameTag::GetEntityName(mc_boost::shared_ptr<mc::Entity> &entity) const
{
    if(!entity) return "";
    
    // Check if this is an ItemEntity
    if (IsItemEntity(entity))
    {
        mc::ItemEntity *itemEntity = (mc::ItemEntity *)entity.get();
        mc_boost::shared_ptr<mc::ItemInstance> item;
        itemEntity->getItem(item);
        if (item)
        {
            mstd::wstring itemName;
            item->getHoverName(itemName);
            
            // Get item count
            int itemCount = item->getCount();
            
            if (!itemName.empty())
            {
                std::string nameStr = UCS2ToUTF8(itemName.c_str());
                
                // Add item count if more than 1
                if (itemCount > 1)
                {
                    nameStr += " x" + std::to_string(itemCount);
                }
                
                // Add durability information if available and enabled
                if (HasDurability(entity))
                {
                    std::string durabilityText = GetItemDurabilityText(entity);
                    if (!durabilityText.empty())
                    {
                        nameStr += " [" + durabilityText + "]";
                    }
                }
                
                return nameStr;
            }
        }
        return "";
    }
    
    return entity->getDisplayName();
}


bool MCBetterNameTag::IsLivingEntity(mc_boost::shared_ptr<mc::Entity> &entity) const
{
    return mc::Entity::instanceof(entity, mc::LivingEntity::GetType());
}

bool MCBetterNameTag::IsMob(mc_boost::shared_ptr<mc::Entity> &entity) const
{
    // Check if it's a living entity but not a player
    return IsLivingEntity(entity) && !mc::Entity::instanceof(entity, mc::Player::GetType());
}

bool MCBetterNameTag::IsItemEntity(mc_boost::shared_ptr<mc::Entity> &entity) const
{
    return mc::Entity::instanceof(entity, mc::ItemEntity::GetType());
}

bool MCBetterNameTag::IsPlayer(mc_boost::shared_ptr<mc::Entity> &entity) const
{
    return IsLivingEntity(entity) && mc::Entity::instanceof(entity, mc::Player::GetType());
}

bool MCBetterNameTag::ShouldRenderEntity(mc_boost::shared_ptr<mc::Entity> &entity) const
{
    if (IsMob(entity))
        return config.showMobs;
    else if (IsItemEntity(entity))
        return config.showItems;
    else
        return config.showOtherEntities;
}


void MCBetterNameTag::RenderEntityHealthIndicator(const GameData &gameData, mc_boost::shared_ptr<mc::Entity> &entity, GHVec2 screenPos, float scale, float alpha)
{
    if (!IsLivingEntity(entity))
        return;
        
    GHDrawList *drawList = GHUI::GetBackgroundDrawList();
    if (!drawList)
        return;

    // Cast to LivingEntity to get health
    mc::LivingEntity* livingEntity = static_cast<mc::LivingEntity*>(entity.get());
    float health = livingEntity->getHealth();
    float maxHealth = livingEntity->getMaxHealth();
    
    if (maxHealth <= 0)
        maxHealth = DEFAULT_MAX_HEALTH; // Failsafe

    std::string healthText = FormatHealthText(health);
    GHVec2 textSize = GHUI::CalcTextSize(healthText.c_str());

    // Apply scaling
    GHVec2 scaledTextSize(textSize.x * scale, textSize.y * scale);

    float healthPercent = health / maxHealth;
    healthPercent = std::min(1.0f, std::max(0.0f, healthPercent));
    GHU32 healthColor = GetHealthColor(healthPercent);

    DrawHealthIndicator(drawList, screenPos, scaledTextSize, healthText, healthColor,
                        healthPercent, alpha, scale);
}


// ===== Team Color Functions =====

GHU32 MCBetterNameTag::GetPlayerTeamColor(mc_boost::shared_ptr<mc::Player>& player) const
{
    return WHITE_COLOR;

    if (!config.showTeamColors)
        return WHITE_COLOR;
        
    try {
        MCPlayerInfo playerInfo(player->firstUid.uid);
        std::string teamName = opend->mcPlayerTeam.GetJoiningTeam(playerInfo);
        
        if (!teamName.empty()) {
            uint teamColor = opend->mcPlayerTeam.GetTeamColor(teamName);
            
            // Convert from ARGB to RGBA format for GHUI
            uint8_t a = (teamColor >> 24) & 0xFF;
            uint8_t r = (teamColor >> 16) & 0xFF;
            uint8_t g = (teamColor >> 8) & 0xFF;
            uint8_t b = teamColor & 0xFF;
            
            return GH_COL32(r, g, b, a);
        }
    } catch (...) {
        // If team lookup fails, return default color
    }
    
    return WHITE_COLOR;
}

// ===== Equipment Rendering Functions =====

void MCBetterNameTag::RenderPlayerEquipment(const GameData& gameData, mc_boost::shared_ptr<mc::Player>& player, GHVec2 screenPos, float scale, float alpha)
{
    GHDrawList* drawList = GHUI::GetBackgroundDrawList();
    if (!drawList)
        return;

    // Initialize textures if not done yet (same as MCArmorHUD)
    if (!initialized)
    {
        LoadTexture(L"Common/res/TitleUpdate/res/items.png", &m_ghTextureData[0]);
        LoadTexture(L"Common/res/TitleUpdate/res/terrain.png", &m_ghTextureData[1]);
        initialized = true;
    }

    if (!m_ghTextureData[0] || !m_ghTextureData[1])
        return;

    // Calculate equipment position based on whether player has a name tag
    float scaledSpacing = EQUIPMENT_NAMETAG_PADDING * scale;
    GHVec2 equipmentPos;
    
    // Check if player has a name tag (displayName != "")
    std::string playerName = GetPlayerName(player);
    if (!playerName.empty()) {
        // Player has name tag - place equipment above the name tag
        float scaledItemSize = EQUIPMENT_ITEM_SIZE * scale;
        float equipmentVerticalOffset = -(scaledItemSize + scaledSpacing);
        equipmentPos = GHVec2(screenPos.x, screenPos.y + equipmentVerticalOffset);
    } else {
        // Player has no name tag - place equipment at the name tag position
        equipmentPos = screenPos;
    }
    
    DrawPlayerEquipment(drawList, equipmentPos, player, scale, alpha);
}

void MCBetterNameTag::RenderMobEquipment(const GameData& gameData, mc_boost::shared_ptr<mc::Mob>& mob, GHVec2 screenPos, float scale, float alpha)
{
    if (!config.showMobEquipment || !gameData.IsValid() || !mob)
        return;
        
    GHDrawList* drawList = GHUI::GetBackgroundDrawList();
    if (!drawList)
        return;
    
    // Initialize textures if not done yet (same as PlayerEquipment)
    if (!initialized)
    {
        LoadTexture(L"Common/res/TitleUpdate/res/items.png", &m_ghTextureData[0]);
        LoadTexture(L"Common/res/TitleUpdate/res/terrain.png", &m_ghTextureData[1]);
        initialized = true;
    }

    if (!m_ghTextureData[0] || !m_ghTextureData[1])
        return;

    // Calculate equipment position based on whether mob has a name tag (entityName != "")
    float scaledSpacing = EQUIPMENT_NAMETAG_PADDING * scale;
    GHVec2 equipmentPos;
    
    // Convert Entity to Mob again to get entity name
    mc::Entity* entityPtr = static_cast<mc::Entity*>(mob.get());
    mc_boost::shared_ptr<mc::Entity> entity;
    entity.init(entityPtr, nullptr);
    
    std::string entityName = GetEntityName(entity);
    if (!entityName.empty()) {
        // Mob has name tag - place equipment above the name tag
        float scaledItemSize = EQUIPMENT_ITEM_SIZE * scale;
        float equipmentVerticalOffset = -(scaledItemSize + scaledSpacing);
        equipmentPos = GHVec2(screenPos.x, screenPos.y + equipmentVerticalOffset);
    } else {
        // Mob has no name tag - place equipment at the name tag position
        equipmentPos = screenPos;
    }
    
    DrawMobEquipment(drawList, equipmentPos, mob, scale, alpha);
}

void MCBetterNameTag::DrawPlayerEquipment(GHDrawList* drawList, const GHVec2& equipmentPos, 
                                         mc_boost::shared_ptr<mc::Player>& player, float scale, float alpha) const
{
    if (!drawList)
        return;

    // Calculate scaled item size and spacing
    float scaledItemSize = EQUIPMENT_ITEM_SIZE * scale;
    float scaledSpacing = EQUIPMENT_SPACING * scale;
    
    // Get equipment items - armor slots (head, chest, legs, feet) + hands (mainhand, offhand)
    std::vector<mc_boost::shared_ptr<mc::ItemInstance>> equipment;
    
    // Add armor in order: helmet, chestplate, leggings, boots
    equipment.push_back(player->getItemSlot(mc::EquipmentSlot::HEAD));
    equipment.push_back(player->getItemSlot(mc::EquipmentSlot::CHEST));
    equipment.push_back(player->getItemSlot(mc::EquipmentSlot::LEGS));
    equipment.push_back(player->getItemSlot(mc::EquipmentSlot::FEET));
    
    // Add held items: mainhand, offhand
    equipment.push_back(player->getItemSlot(mc::EquipmentSlot::MAINHAND));
    equipment.push_back(player->getItemSlot(mc::EquipmentSlot::OFFHAND));
    
    // Calculate total width needed for all equipment
    int itemCount = 0;
    for (auto& item : equipment) {
        if (item && !item->isEmpty()) {
            itemCount++;
        }
    }
    
    if (itemCount == 0)
        return; // No equipment to display
    
    float totalWidth = (itemCount * scaledItemSize) + ((itemCount - 1) * scaledSpacing);
    float startX = equipmentPos.x - (totalWidth * 0.5f);
    
    // Render each equipment item
    float currentX = startX;
    for (auto& item : equipment) {
        if (item && !item->isEmpty()) {
            GHVec2 itemPos(currentX + scaledItemSize * 0.5f, equipmentPos.y);
            DrawEquipmentItem(drawList, itemPos, item, scaledItemSize, alpha, scale);
            
            DrawDurabilityBar(drawList, itemPos, item, scaledItemSize, alpha);
            
            currentX += scaledItemSize + scaledSpacing;
        }
    }
}

void MCBetterNameTag::DrawMobEquipment(GHDrawList* drawList, const GHVec2& equipmentPos, 
                                      mc_boost::shared_ptr<mc::Mob>& mob, float scale, float alpha) const
{
    if (!drawList || !mob)
        return;

    // Calculate scaled item size and spacing
    float scaledItemSize = EQUIPMENT_ITEM_SIZE * scale;
    float scaledSpacing = EQUIPMENT_SPACING * scale;
    
    // Get equipment items - armor slots (head, chest, legs, feet) + hands (mainhand, offhand)
    std::vector<mc_boost::shared_ptr<mc::ItemInstance>> equipment;
    
    // Add armor in order: helmet, chestplate, leggings, boots
    equipment.push_back(mob->getItemSlot(mc::EquipmentSlot::HEAD));
    equipment.push_back(mob->getItemSlot(mc::EquipmentSlot::CHEST));
    equipment.push_back(mob->getItemSlot(mc::EquipmentSlot::LEGS));
    equipment.push_back(mob->getItemSlot(mc::EquipmentSlot::FEET));
    
    // Add held items: mainhand, offhand
    equipment.push_back(mob->getItemSlot(mc::EquipmentSlot::MAINHAND));
    equipment.push_back(mob->getItemSlot(mc::EquipmentSlot::OFFHAND));
    
    // Calculate total width needed for all equipment
    int itemCount = 0;
    for (auto& item : equipment) {
        if (item && !item->isEmpty()) {
            itemCount++;
        }
    }
    
    if (itemCount == 0)
        return; // No equipment to display
    
    float totalWidth = (itemCount * scaledItemSize) + ((itemCount - 1) * scaledSpacing);
    float startX = equipmentPos.x - (totalWidth * 0.5f);
    
    // Render each equipment item
    float currentX = startX;
    for (auto& item : equipment) {
        if (item && !item->isEmpty()) {
            GHVec2 itemPos(currentX + scaledItemSize * 0.5f, equipmentPos.y);
            DrawEquipmentItem(drawList, itemPos, item, scaledItemSize, alpha, scale);
            
            DrawDurabilityBar(drawList, itemPos, item, scaledItemSize, alpha);
            
            currentX += scaledItemSize + scaledSpacing;
        }
    }
}

bool MCBetterNameTag::GetItemTexture(mc_boost::shared_ptr<mc::ItemInstance>& itemInstance, 
                                    GHTextureID& textureData, GHVec4& uvCoords) const
{
    if (!itemInstance || itemInstance->isEmpty())
        return false;
        
    mc::Item* item = itemInstance->getItem();
    if (!item)
        return false;
    
    // Get the texture sprite using the same method as MCArmorHUD
    mc::TextureAtlasSprite* sprite = item->invoke_getIcon(itemInstance);
    if (!sprite)
        return false;
    
    // Get UV coordinates
    uvCoords.x = sprite->getU0(true);  // u0
    uvCoords.y = sprite->getV0(true);  // v0
    uvCoords.z = sprite->getU1(true);  // u1
    uvCoords.w = sprite->getV1(true);  // v1
    
    // Use same logic as MCArmorHUD to determine texture
    GHTextureData *ghTextureData = m_ghTextureData[item->isItemABlock() ? 1 : 0];

    if (void *textureDataPtr = ghTextureData->getTextureData())
    {
        textureData = (GHTextureID) textureDataPtr;
        return true;
    }
    
    return false;
}

void MCBetterNameTag::DrawEquipmentItem(GHDrawList* drawList, const GHVec2& itemPos, 
                                       mc_boost::shared_ptr<mc::ItemInstance>& itemInstance, 
                                       float itemSize, float alpha, float scale) const
{
    if (!drawList || !itemInstance || itemInstance->isEmpty())
        return;
    
    // Calculate background rectangle (using itemSize)
    GHVec2 backgroundMin(itemPos.x - itemSize * 0.5f, itemPos.y - itemSize * 0.5f);
    GHVec2 backgroundMax(itemPos.x + itemSize * 0.5f, itemPos.y + itemSize * 0.5f);
    
    // Calculate icon rectangle (using EQUIPMENT_ICON_SIZE - smaller than background)
    float scaledIconSize = EQUIPMENT_ICON_SIZE * scale;
    GHVec2 iconMin(itemPos.x - scaledIconSize * 0.5f, itemPos.y - scaledIconSize * 0.5f);
    GHVec2 iconMax(itemPos.x + scaledIconSize * 0.5f, itemPos.y + scaledIconSize * 0.5f);
    
    // Draw background with border (same style as NameTag)
    float scaledBorderRadius = BORDER_RADIUS * scale;
    float scaledBorderThickness = 1.0f * scale;
    
    GHU32 bgColor = ApplyAlpha(GH_COL32(32, 32, 32, 200), alpha);
    GHU32 borderColor = ApplyAlpha(GH_COL32(255, 255, 255, 96), alpha); // Same white border as NameTag
    
    drawList->AddRectFilled(backgroundMin, backgroundMax, bgColor, scaledBorderRadius);
    drawList->AddRect(backgroundMin, backgroundMax, borderColor, scaledBorderRadius, 0, scaledBorderThickness);
    
    // Get texture information
    GHTextureID textureId;
    GHVec4 uvCoords;
    
    if (GetItemTexture(itemInstance, textureId, uvCoords)) {
        // Draw the actual item texture (same method as MCArmorHUD)
        GHU32 tintColor = ApplyAlpha(WHITE_COLOR, alpha);
        GHVec2 uv0(uvCoords.x, uvCoords.y);
        GHVec2 uv1(uvCoords.z, uvCoords.w);
        
        drawList->AddImage(textureId, iconMin, iconMax, uv0, uv1, tintColor);
        
        // Draw item count if > 1
        int itemCount = itemInstance->getCount();
        if (itemCount > 1) {
            std::string countText = std::to_string(itemCount);
            GHVec2 textSize = GHUI::CalcTextSize(countText.c_str());
            // Apply scaling to both text size and font size (same approach as HPIndicator and NameTag)
            GHVec2 scaledTextSize(textSize.x * scale, textSize.y * scale);
            float scaledFontSize = GHUI::GetFontSize() * 0.6f * scale; // Smaller font for count with proper scaling
            
            // Calculate scaled position relative to icon bounds
            GHVec2 textPos(iconMax.x - scaledTextSize.x * 0.6f, iconMax.y - scaledTextSize.y * 0.6f);
            GHU32 textColor = ApplyAlpha(WHITE_COLOR, alpha);
            
            // Add text shadow for better readability (shadow offset also scaled)
            GHVec2 shadowPos(textPos.x + 1 * scale, textPos.y + 1 * scale);
            GHU32 shadowColor = ApplyAlpha(GH_COL32(0, 0, 0, 255), alpha);
            drawList->AddText(GHUI::GetFont(), scaledFontSize, shadowPos, shadowColor, countText.c_str());
            drawList->AddText(GHUI::GetFont(), scaledFontSize, textPos, textColor, countText.c_str());
        }
    } else {
        // Fallback: draw a simple colored rectangle if texture loading fails
        mc::Item* item = itemInstance->getItem();
        GHU32 itemColor;
        
        // Simple color coding based on item type
        if (item->IsArmor()) {
            itemColor = ApplyAlpha(GH_COL32(100, 150, 200, 255), alpha); // Blue for armor
        } else {
            itemColor = ApplyAlpha(GH_COL32(150, 150, 150, 255), alpha); // Gray for other items
        }
        
        // Draw fallback item representation
        GHVec2 innerMin(iconMin.x + 2, iconMin.y + 2);
        GHVec2 innerMax(iconMax.x - 2, iconMax.y - 2);
        drawList->AddRectFilled(innerMin, innerMax, itemColor, 1.0f);
        
        // Draw item count if > 1
        int itemCount = itemInstance->getCount();
        if (itemCount > 1) {
            std::string countText = std::to_string(itemCount);
            GHVec2 textSize = GHUI::CalcTextSize(countText.c_str());
            // Apply scaling to both text size and font size (same approach as HPIndicator and NameTag)
            GHVec2 scaledTextSize(textSize.x * scale, textSize.y * scale);
            float scaledFontSize = GHUI::GetFontSize() * 0.6f * scale; // Smaller font for count with proper scaling
            
            // Calculate scaled position relative to icon bounds
            GHVec2 textPos(iconMax.x - scaledTextSize.x * 0.6f, iconMax.y - scaledTextSize.y * 0.6f);
            GHU32 textColor = ApplyAlpha(WHITE_COLOR, alpha);
            
            drawList->AddText(GHUI::GetFont(), scaledFontSize, textPos, textColor, countText.c_str());
        }
    }
}

bool MCBetterNameTag::LoadTexture(const mstd::wstring &path, GHTextureData **ghTextureData) const
{
    mc::File file(path);
    if (!file.exists())
        return false;
    
    mc::Renderer *renderer = mc::Renderer::instance;
    if (!renderer)
        return false;
    
    mc::FileInputStream in(file);
    int size = in.filesize();
    unsigned char *buffer = reinterpret_cast<unsigned char*>(renderer->MemoryAllocMEM2(size + 1, 64));
    for (int i = 0; i < size; i++)
        buffer[i] = in.read();
    in.close();

    if (buffer)
    {
        *ghTextureData = opend->getGHFW().createTextureData(buffer, size);
        renderer->MemoryFreeMEM2(buffer);
        return true;
    }
    return false;
}

bool MCBetterNameTag::FreeTexture(GHTextureData **ghTextureData) const
{
    if (*ghTextureData)
    {
        delete *ghTextureData;
        *ghTextureData = nullptr;
        return true;
    }
    return false;
}

void MCBetterNameTag::DrawDurabilityBar(GHDrawList* drawList, const GHVec2& itemPos, 
                                       mc_boost::shared_ptr<mc::ItemInstance>& itemInstance, 
                                       float itemSize, float alpha) const
{
    if (!drawList || !itemInstance || itemInstance->isEmpty())
        return;
    
    // Check if item has durability using ItemInstance methods
    if (!itemInstance->isDamageableItem() || !itemInstance->isDamaged())
        return;
    
    // Get durability information using ItemInstance methods
    int maxDurability = itemInstance->getMaxDamage();
    int currentDamage = itemInstance->getAuxValue();
    
    if (maxDurability <= 0)
        return; // Item doesn't have durability
    
    // Calculate durability percentage
    int currentDurability = maxDurability - currentDamage;
    float durabilityPercent = (float)currentDurability / (float)maxDurability;
    
    // Calculate bar dimensions
    float barWidth = itemSize * DURABILITY_BAR_WIDTH_RATIO;
    float barHeight = DURABILITY_BAR_HEIGHT;
    
    // Calculate bar position (overlapping with item, Minecraft style)
    float barX = itemPos.x - barWidth * 0.5f;
    float barY = itemPos.y + itemSize * 0.5f - barHeight - DURABILITY_BAR_OFFSET;
    
    GHVec2 barMin(barX, barY);
    GHVec2 barMax(barX + barWidth, barY + barHeight);
    
    // Draw background
    GHU32 bgColor = ApplyAlpha(GH_COL32(0, 0, 0, 200), alpha);
    drawList->AddRectFilled(barMin, barMax, bgColor);
    
    // Draw durability bar with color based on durability level
    if (durabilityPercent > 0.0f) {
        GHU32 durabilityColor;
        
        if (durabilityPercent > 0.6f) {
            durabilityColor = ApplyAlpha(GH_COL32(0, 255, 0, 255), alpha); // Green
        } else if (durabilityPercent > 0.3f) {
            durabilityColor = ApplyAlpha(GH_COL32(255, 255, 0, 255), alpha); // Yellow
        } else {
            durabilityColor = ApplyAlpha(GH_COL32(255, 0, 0, 255), alpha); // Red
        }
        
        // Draw filled portion
        float filledWidth = barWidth * durabilityPercent;
        GHVec2 filledMax(barX + filledWidth, barY + barHeight);
        drawList->AddRectFilled(barMin, filledMax, durabilityColor);
    }
    
    // Draw border
    GHU32 borderColor = ApplyAlpha(GH_COL32(255, 255, 255, 100), alpha);
    drawList->AddRect(barMin, barMax, borderColor);
}

std::string MCBetterNameTag::GetPlayerTeamName(mc_boost::shared_ptr<mc::Player>& player) const
{
    return "";

    if (!config.showTeamColors)
        return "";
        
    try {
        MCPlayerInfo playerInfo(player->firstUid.uid);
        return opend->mcPlayerTeam.GetJoiningTeam(playerInfo);
    } catch (...) {
        return "";
    }
}

// ===== Item Durability Functions =====

bool MCBetterNameTag::HasDurability(mc_boost::shared_ptr<mc::Entity>& entity) const
{
    if (!config.showItemDurability || !IsItemEntity(entity))
        return false;
        
    mc::ItemEntity* itemEntity = static_cast<mc::ItemEntity*>(entity.get());
    mc_boost::shared_ptr<mc::ItemInstance> item;
    itemEntity->getItem(item);
    
    if (!item)
        return false;
        
    return item->isDamageableItem() && item->isDamaged();
}

std::string MCBetterNameTag::GetItemDurabilityText(mc_boost::shared_ptr<mc::Entity>& entity) const
{
    if (!HasDurability(entity))
        return "";
        
    mc::ItemEntity* itemEntity = static_cast<mc::ItemEntity*>(entity.get());
    mc_boost::shared_ptr<mc::ItemInstance> item;
    itemEntity->getItem(item);
    
    if (!item)
        return "";
        
    int currentDurability = item->getAuxValue();
    int maxDurability = item->getMaxDamage();
    
    // Calculate remaining durability
    int remainingDurability = maxDurability - currentDurability;
    
    char buffer[64];
    sprintf(buffer, "%d/%d", remainingDurability, maxDurability);
    return std::string(buffer);
}

GHU32 MCBetterNameTag::GetDurabilityColor(float durabilityPercent) const
{
    if (durabilityPercent > 0.6f)
        return GH_COL32(0, 255, 0, 255);    // Green for good condition
    else if (durabilityPercent > 0.3f)
        return GH_COL32(255, 255, 0, 255);  // Yellow for medium condition
    else
        return GH_COL32(255, 0, 0, 255);    // Red for low durability
}

void MCBetterNameTag::RenderItemDurabilityBar(mc_boost::shared_ptr<mc::Entity>& entity, GHVec2 nameTagPos, float nameTagWidth, float nameTagHeight, float scale, float alpha)
{
    if (!HasDurability(entity))
        return;
        
    mc::ItemEntity* itemEntity = static_cast<mc::ItemEntity*>(entity.get());
    mc_boost::shared_ptr<mc::ItemInstance> item;
    itemEntity->getItem(item);
    
    if (!item)
        return;
        
    int currentDurability = item->getAuxValue();
    int maxDurability = item->getMaxDamage();
    
    // Calculate durability percentage (remaining durability)
    float durabilityPercent = 1.0f - (float)currentDurability / (float)maxDurability;
    durabilityPercent = std::min(1.0f, std::max(0.0f, durabilityPercent));
    
    // Bar dimensions based on name tag width (slightly narrower to account for rounded corners)
    float barWidth = nameTagWidth - (4.0f * scale);  // Slightly narrower than the name tag to fit within rounded corners
    float barHeight = 3.0f * scale; // Thin bar
    float borderThickness = 0.5f * scale;
    
    // Position the durability bar directly below the name tag
    GHVec2 barPos = nameTagPos;
    
    barPos.y += nameTagHeight * 0.5f; // Position right below the name tag
    barPos.x -= barWidth * 0.5f; // Center horizontally
    
    auto drawList = GHUI::GetBackgroundDrawList();
    
    // Apply alpha to colors
    GHU32 backgroundColor = GH_COL32(0, 0, 0, (uint8_t)(180 * alpha));
    GHU32 borderColor = GH_COL32(128, 128, 128, (uint8_t)(200 * alpha));
    GHU32 durabilityColor = GetDurabilityColor(durabilityPercent);
    
    // Apply alpha to durability color
    uint8_t r = (durabilityColor >> 0) & 0xFF;
    uint8_t g = (durabilityColor >> 8) & 0xFF;
    uint8_t b = (durabilityColor >> 16) & 0xFF;
    durabilityColor = GH_COL32(r, g, b, (uint8_t)(255 * alpha));
    
    // Draw background
    drawList->AddRectFilled(
        GHVec2(barPos.x - borderThickness, barPos.y - borderThickness),
        GHVec2(barPos.x + barWidth + borderThickness, barPos.y + barHeight + borderThickness),
        backgroundColor
    );
    
    // Draw border
    drawList->AddRect(
        GHVec2(barPos.x - borderThickness, barPos.y - borderThickness),
        GHVec2(barPos.x + barWidth + borderThickness, barPos.y + barHeight + borderThickness),
        borderColor,
        0.0f,
        0,
        borderThickness
    );
    
    // Draw durability bar (filled portion)
    float filledWidth = barWidth * durabilityPercent;
    if (filledWidth > 0.0f)
    {
        drawList->AddRectFilled(
            barPos,
            GHVec2(barPos.x + filledWidth, barPos.y + barHeight),
            durabilityColor
        );
    }
}

#endif // MICRO_DIAMOND_ENABLED
