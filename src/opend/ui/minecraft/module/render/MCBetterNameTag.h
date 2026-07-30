#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <libs/mc/entity/Mob.hpp>
#include <utils/kernel.hpp>
#include <string>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"
#include "../../MCPlayerInfo.h"

class OpenD;
class GHTextureData;

class MCBetterNameTag : public OpenDToggleModule, public MCHookEvent
{
private:
    // ===== Configuration Structure =====
    struct RenderConfig {
        bool hpIndicator = false;
        bool wallPenetration = false;
        bool invisible = false;
        bool showEntities = false;
        bool showMobs = true;
        bool showItems = true;
        bool showOtherEntities = false;
        bool showItemDurability = true;
        bool showTeamColors = true;
        bool showPlayerEquipment = true;
        bool showMobEquipment = true;
        bool showEquipmentDurability = true;
    };

    // ===== Member Variables =====
    float g_partialTicksFromHook = 0.0f;
    RenderConfig config;
    std::string renderName;
    
    // Texture data for equipment rendering (same as MCArmorHUD)
    mutable bool initialized;
    mutable GHTextureData *m_ghTextureData[2];

    // ===== Internal Data Structures =====
    struct GameData {
        mc::Minecraft* minecraft = nullptr;
        mutable mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me;
        mc::Level* level = nullptr;
        mc::GameRenderer* gameRenderer = nullptr;
        
        bool IsValid() const {
            return minecraft && me && level && gameRenderer;
        }
    };
    
    struct CameraInfo {
        float yawDeg = 0.0f;
        float pitchDeg = 0.0f;
        float fov = 70.0f;
        float aspect = 1.0f;
    };
    
    struct CameraBasis {
        mc::Vec3 forward;
        mc::Vec3 right;
        mc::Vec3 up;
    };
    
    struct RenderContext {
        mutable GameData gameData;
        float partialTicks;
        float distance;
        float scale;
        float alpha;
        float currentFov;
        float aspect;
    };
    
    struct LayoutDimensions {
        GHVec2 textSize;
        GHVec2 scaledTextSize;
        float scaledPaddingH;
        float scaledPaddingV;
        float totalWidth;
        float totalHeight;
        
        LayoutDimensions(const GHVec2& textSize, float scale, float paddingH, float paddingV)
            : textSize(textSize)
            , scaledTextSize(textSize.x * scale, textSize.y * scale)
            , scaledPaddingH(paddingH * scale)
            , scaledPaddingV(paddingV * scale)
            , totalWidth(scaledTextSize.x + 2 * scaledPaddingH)
            , totalHeight(scaledTextSize.y + 2 * scaledPaddingV)
        {}
    };
    
    struct LayoutCalculator {
        static LayoutDimensions CalculateNameTagLayout(const std::string& text, float scale);
        static LayoutDimensions CalculateHPLayout(const std::string& healthText, float scale);
        static GHVec2 CalculateIconPosition(const GHVec2& nameTagPos, const LayoutDimensions& nameTagLayout, float iconSize, float scale);
        static GHVec2 CalculateHPBarPosition(const GHVec2& hpTextPos, const LayoutDimensions& hpLayout, float scale);
        static float CalculateVerticalSpacing(const LayoutDimensions& topLayout, const LayoutDimensions& bottomLayout, float scale);
    };

public:
    inline MCBetterNameTag(OpenD *opend)
        : OpenDToggleModule(opend, ("BetterNameTag"), OPEN_D_MESSAGE_RENDER_BETTER_NAME_TAG, OPEN_D_TEXTURE_NULL),
          initialized(false)
    {
        m_ghTextureData[0] = nullptr;
        m_ghTextureData[1] = nullptr;
    }
    
    ~MCBetterNameTag()
    {
        FreeTexture(&m_ghTextureData[0]);
        FreeTexture(&m_ghTextureData[1]);
    }

    // ===== Override Methods =====
    void Main() override;
    void SyncConfig(toml::table &config) override;
    void ModuleConfigMenu() override;

private:
    // ===== Configuration Management =====
    void InitializeDefaultConfig();
    void LoadConfigFromTable(toml::table &configTable);
    void SaveConfigToTable();
    void ApplyEditionRestrictions();
    bool IsConfigValid() const;
    void GameRenderer_renderNameTagInWorld_Hook_GetArg(mc::Font *font, mstd::wstring const &name, float arg3, float arg4, float arg5, int arg6, float arg7, float arg8, bool arg9, bool arg10, int arg11, float arg12) override;
    bool GameRenderer_renderNameTagInWorld_Hook_SkipReal() override;

private:
    // ===== Core Rendering Logic =====
    void RenderAllPlayerNameTags();
    void RenderAllEntityNameTags();
    void RenderPlayerNameTag(GameData& gameData, mc_boost::shared_ptr<mc::Player>& player, float partialTicks);
    void RenderEntityNameTag(GameData& gameData, mc_boost::shared_ptr<mc::Entity>& entity, float partialTicks);
    
    // ===== Health Processing Structure =====
    template<typename EntityType>
    struct HealthInfo {
        float currentHealth;
        float maxHealth;
        float healthPercent;
        std::string healthText;
        GHU32 healthColor;
        
        HealthInfo(mc_boost::shared_ptr<EntityType>& entity);
    };
    
    // ===== Unified Rendering Methods =====
    template<typename EntityType>
    RenderContext CreateRenderContext(GameData& gameData, mc_boost::shared_ptr<EntityType>& entity, float partialTicks);
    template<typename EntityType>
    float CalculateDistanceToEntity(mc_boost::shared_ptr<EntityType>& entity, float partialTicks) const;
    template<typename EntityType>
    mc::Vec3 CalculateEntityPosition(mc_boost::shared_ptr<EntityType>& entity, float height, float verticalOffset, float partialTicks) const;
    template<typename EntityType>
    bool CheckWallPenetration(const mc::Vec3& worldPos, const GameData& gameData, float partialTicks);
    
    // ===== Runtime-Based Unified Methods =====
    std::string GetUnifiedEntityName(mc_boost::shared_ptr<mc::Entity>& entity) const;
    float CalculateUnifiedHPIndicatorHeight(mc_boost::shared_ptr<mc::Entity>& entity, float scale) const;
    void RenderUnifiedHealthIndicator(const GameData& gameData, mc_boost::shared_ptr<mc::Entity>& entity, GHVec2 screenPos, float scale, float alpha);
    void RenderUnifiedNameTag(const GameData& gameData, mc_boost::shared_ptr<mc::Entity>& entity, GHVec2 screenPos, float scale, float alpha);
    
    // ===== Legacy Template HP Processing (to be removed) =====
    template<typename EntityType>
    bool RenderHPIndicatorIfEnabled(const RenderContext& context, mc_boost::shared_ptr<EntityType>& entity, GHVec2& outNameTagPos);
    template<typename EntityType>
    float CalculateHPIndicatorHeight(mc_boost::shared_ptr<EntityType>& entity, float scale) const;
    template<typename EntityType>
    void RenderHealthIndicator(const GameData& gameData, mc_boost::shared_ptr<EntityType>& entity, GHVec2 screenPos, float scale, float alpha);
    
    
    // ===== Game Data Access =====
    GameData GetGameData() const;
    float GetPartialTicks(mc::Minecraft* minecraft) const;
    
    // ===== World to Screen Conversion =====
    bool WorldToScreen(const mc::Vec3 &worldPos, GHVec2 &screenOut, const GameData& gameData, float partialTicks);
    mc::Vec3 CalculateCameraPosition(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer>& player, float partialTicks) const;
    CameraInfo GetCameraInfo(mc::GameRenderer* gameRenderer, mc::Minecraft* minecraft, float partialTicks) const;
    CameraBasis CalculateCameraBasis(const CameraInfo& camera) const;
    bool ProjectToScreen(const mc::Vec3& rel, const CameraBasis& basis, const CameraInfo& camera, GHVec2& screenOut) const;
    
    // ===== Vector Math Utilities =====
    mc::Vec3 CrossProduct(const mc::Vec3& a, const mc::Vec3& b) const;
    mc::Vec3 Normalize(const mc::Vec3& v) const;
    float CalculateDistanceScale(float distance) const;
    
    // ===== Individual Rendering Functions =====
    void RenderNameTag(GameData& gameData, mc_boost::shared_ptr<mc::Player>& player, GHVec2 screenPos, float scale, float alpha);
    void RenderHPIndicator(const GameData& gameData, mc_boost::shared_ptr<mc::Player>& player, GHVec2 screenPos, float scale, float alpha);
    void RenderPlayerEquipment(const GameData& gameData, mc_boost::shared_ptr<mc::Player>& player, GHVec2 screenPos, float scale, float alpha);
    void RenderMobEquipment(const GameData& gameData, mc_boost::shared_ptr<mc::Mob>& mob, GHVec2 screenPos, float scale, float alpha);
    
    // ===== Icon Rendering Functions =====
    void RenderPlayerIcon(GHDrawList* drawList, const GHVec2& iconPos, float iconSize, 
                         mc_boost::shared_ptr<mc::Player>& player, float alpha) const;
    
    GHTextureID GetPlayerIconTexture(mc_boost::shared_ptr<mc::Player>& player) const;
    
    void DrawIconBackground(GHDrawList* drawList, const GHVec2& iconRectMin, 
                           const GHVec2& iconRectMax, float alpha, float scale) const;
    
    void RenderPlayerIconAdvanced(GHDrawList* drawList, const GHVec2& iconPos, float iconSize, 
                                  mc_boost::shared_ptr<mc::Player>& player, float alpha) const;
    
    
    // ===== Rendering Utilities =====
    std::string GetPlayerName(mc_boost::shared_ptr<mc::Player>& player) const;
    std::string GetEntityName(mc_boost::shared_ptr<mc::Entity>& entity) const;
    std::string FormatHealthText(float health) const;
    GHU32 GetHealthColor(float healthPercent) const;
    bool HasLineOfSight(const mc::Vec3& start, const mc::Vec3& end) const;
    
    // ===== Entity Type Checking =====
    bool IsLivingEntity(mc_boost::shared_ptr<mc::Entity>& entity) const;
    bool IsMob(mc_boost::shared_ptr<mc::Entity>& entity) const;
    bool IsItemEntity(mc_boost::shared_ptr<mc::Entity>& entity) const;
    bool ShouldRenderEntity(mc_boost::shared_ptr<mc::Entity>& entity) const;
    bool IsPlayer(mc_boost::shared_ptr<mc::Entity>& entity) const;
    
    // ===== Entity Distance and Rendering =====
    void RenderEntityHealthIndicator(const GameData& gameData, mc_boost::shared_ptr<mc::Entity>& entity, GHVec2 screenPos, float scale, float alpha);
    
    // ===== Item Durability Functions =====
    bool HasDurability(mc_boost::shared_ptr<mc::Entity>& entity) const;
    std::string GetItemDurabilityText(mc_boost::shared_ptr<mc::Entity>& entity) const;
    GHU32 GetDurabilityColor(float durabilityPercent) const;
    void RenderItemDurabilityBar(mc_boost::shared_ptr<mc::Entity>& entity, GHVec2 nameTagPos, float nameTagWidth, float nameTagHeight, float scale, float alpha);
    
    // ===== Team Color Functions =====
    GHU32 GetPlayerTeamColor(mc_boost::shared_ptr<mc::Player>& player) const;
    std::string GetPlayerTeamName(mc_boost::shared_ptr<mc::Player>& player) const;
    
    // ===== Equipment Rendering Functions =====
    void DrawPlayerEquipment(GHDrawList* drawList, const GHVec2& equipmentPos, 
                            mc_boost::shared_ptr<mc::Player>& player, float scale, float alpha) const;
    void DrawMobEquipment(GHDrawList* drawList, const GHVec2& equipmentPos, 
                         mc_boost::shared_ptr<mc::Mob>& mob, float scale, float alpha) const;
    
    bool GetItemTexture(mc_boost::shared_ptr<mc::ItemInstance>& itemInstance, 
                        GHTextureID& textureData, GHVec4& uvCoords) const;
    
    bool LoadTexture(const mstd::wstring &path, GHTextureData **ghTextureData) const;
    
    bool FreeTexture(GHTextureData **ghTextureData) const;
    
    void DrawEquipmentItem(GHDrawList* drawList, const GHVec2& itemPos, 
                          mc_boost::shared_ptr<mc::ItemInstance>& itemInstance, 
                          float itemSize, float alpha, float scale) const;
    
    void DrawDurabilityBar(GHDrawList* drawList, const GHVec2& itemPos, 
                          mc_boost::shared_ptr<mc::ItemInstance>& itemInstance, 
                          float itemSize, float alpha) const;

    // ===== Drawing Utilities =====
    void DrawTextWithBackground(GHDrawList* drawList, const GHVec2& screenPos, const GHVec2& textSize, 
        const std::string& text, GHU32 textColor, GHU32 bgColor, 
        float paddingH, float paddingV, bool drawBorder, float alpha, float scale = 1.0f) const;

    void DrawHealthIndicator(GHDrawList* drawList, const GHVec2& screenPos, const GHVec2& textSize, 
        const std::string& healthText, GHU32 healthColor, float healthPercent, float alpha, float scale = 1.0f) const;
    
    // ===== Configuration Constants Access =====
};
