#pragma once

#include <map>
#include <thread>
#include <mutex>
#include <fstream>
#include <vector>

#include <OpenDiamondConfig.h>
#include <utils/kernel.hpp>
#include <libs/mc/rendering/BufferedImage.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <utils/CThread.h>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"
#include "../../MCRoleManager.h"

class OpenD;

namespace mc
{

class BufferBuilder;
class Culler;
class Font;
class GameRenderer;
class Minecraft;
class MultiplayerLocalPlayer;
class Player;

} // namespace mc

class MCHPIndicator : public OpenDToggleModule, public MCHookEvent
{
private:
    float LevelRenderer_renderEntities_Hook_partialTicks;
    std::string renderName;
    mc_boost::shared_ptr<mc::Entity> *LevelRenderer_renderEntities_Hook_entity = nullptr;

public:
    inline MCHPIndicator(OpenD *opend)
        : OpenDToggleModule(opend, ("HPIndicator"), OPEN_D_MESSAGE_RENDER_HP_INDICATOR, OPEN_D_TEXTURE_NULL)
    {
    }

    // メインループ処理
    void Main() override;
    
    // フック関連メソッド
    void LevelRenderer_renderEntities_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> *entity, mc::Culler *culler, float partialTicks) override;
    void LevelRenderer_renderEntities_Hook_EndCall() override;
    void GameRenderer_renderNameTagInWorld_Hook_GetArg(mc::Font *font, mstd::wstring const &name, float arg3, float arg4, float arg5, int arg6, float arg7, float arg8, bool arg9, bool arg10, int arg11, float arg12) override;
    bool GameRenderer_renderNameTagInWorld_Hook_SkipReal() override;

    // レンダリングメソッド
    void RenderNameTag(float yaw, float pitch, float partialTicks, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, mc_boost::shared_ptr<mc::Player> &player, mc::Minecraft *minecraft, mc::GameRenderer *gameRenderer, bool isThirdPerson, mc::BufferBuilder *builder, mc::Font *font);
    void RenderHPIndicator(float yaw, float pitch, float partialTicks, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, mc_boost::shared_ptr<mc::Player> &player, mc::Minecraft *minecraft, mc::GameRenderer *gameRenderer, bool isThirdPerson, mc::BufferBuilder *builder, mc::Font *font);
    void RenderRoleIcons(float yaw, float pitch, float partialTicks, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, mc_boost::shared_ptr<mc::Player> &player, mc::Minecraft *minecraft, mc::GameRenderer *gameRenderer, bool isThirdPerson, mc::BufferBuilder *builder, mc::Font *font);
};
