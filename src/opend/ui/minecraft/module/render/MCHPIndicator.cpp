#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCHPIndicator.h"
#include "../../MCRoleManager.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/EntityRenderDispatcher.hpp>
#include <libs/mc/rendering/Tesselator.hpp>
#include <libs/mc/rendering/GameRenderer.hpp>
#include <libs/mc/rendering/PlayerRenderer.hpp>
#include <libs/mc/rendering/Textures.hpp>
#include <libs/mc/rendering/Font.hpp>
#include <libs/mc/util/swprintf.hpp>

void MCHPIndicator::Main()
{
    // MCRoleManager is disabled.
}

void MCHPIndicator::LevelRenderer_renderEntities_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> *entity, mc::Culler *culler, float partialTicks)
{
    LevelRenderer_renderEntities_Hook_partialTicks = partialTicks;
}

void MCHPIndicator::GameRenderer_renderNameTagInWorld_Hook_GetArg(mc::Font *font, mstd::wstring const &name, float arg3, float arg4, float arg5, int arg6, float arg7, float arg8, bool arg9, bool arg10, int arg11, float arg12)
{
    renderName = UCS2ToUTF8(name.c_str());
}

bool MCHPIndicator::GameRenderer_renderNameTagInWorld_Hook_SkipReal()
{
    if (!IsEnable())
        return false;

    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return false;
    
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return false;

    mc::Level *level = me->level;
    if (!level)
        return false;

    for (auto player : level->players)
        if (renderName == player->getDisplayName())
            return true;
    return false;
}

void MCHPIndicator::RenderNameTag(float yaw, float pitch, float partialTicks, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, mc_boost::shared_ptr<mc::Player> &player, mc::Minecraft *minecraft, mc::GameRenderer *gameRenderer, bool isThirdPerson, mc::BufferBuilder *builder, mc::Font *font){
    mc::GlStateManager::pushMatrix();
    mc::GlStateManager::depthFunc(3);
    if (!player->invoke_isSneaking())
        mc::GlStateManager::disableDepthTest();
    mc::GlStateManager::disableCull();
    mc::GlStateManager::disableLighting();
    mc::GlStateManager::disableFog();
    mc::GlStateManager::disableTexture();
    mc::GlStateManager::enableBlend();
    mc::GlStateManager::blendFunc(MC_GL_SRC_ALPHA, MC_GL_ONE_MINUS_SRC_ALPHA);
    mc::GlStateManager::depthMask(0);
    
    unsigned int fontColorArgb;
    {
        if (player->colourIndex == 0)
            fontColorArgb = 0xFFFFFFFF;
        else
            fontColorArgb = mc::PlayerRenderer::getNametagColour(player->colourIndex);

        float alphaFloat = player->invoke_isSneaking() ? 0.5f : 1.0f;
        unsigned char newAlpha = alphaFloat * 255.0f;
        fontColorArgb = (fontColorArgb & 0x00FFFFFF) | (newAlpha << 24);
    }

    wchar_t *playerNameWstr = (wchar_t *) player->nnidWchar;

    mc::GlStateManager::color4f(0.0f, 0.0f, 0.0f, player->invoke_isSneaking() ? 0.25f : 0.5f);

    mc::Vec3 me_pos(
        (me->position.x - me->prevPos.x) * partialTicks + me->prevPos.x,
        (me->position.y - me->prevPos.y) * partialTicks + me->prevPos.y,
        (me->position.z - me->prevPos.z) * partialTicks + me->prevPos.z
    );

    mc::Vec3 name_tag_pos(
        (player->position.x - player->prevPos.x) * partialTicks + player->prevPos.x,
        (player->position.y - player->prevPos.y) * partialTicks + player->prevPos.y + player->height + 0.5f,
        (player->position.z - player->prevPos.z) * partialTicks + player->prevPos.z
    );

    // プレイヤーの位置に移動
    mc::GlStateManager::translatef(
        -me_pos.x + name_tag_pos.x,
        -me_pos.y + name_tag_pos.y,
        -me_pos.z + name_tag_pos.z
    );

    mc::GlStateManager::translatef(0.0f, 0.25f, 0.0f);

    // プレイヤーの向いてる方向に合わせる
    mc::GlStateManager::rotatef(-yaw, 0.0f, 1.0f, 0.0f);
    mc::GlStateManager::rotatef(pitch, 1.0f, 0.0f, 0.0f);

    if (isThirdPerson)
        mc::GlStateManager::scalef(-1.0f, 1.0f, 1.0f);

    // フォントのサイズ
    float fontScale = 0.03f;

    float fontWidth = font->width(playerNameWstr) * fontScale / 2.0f;

    float squareSize = fontWidth + 2.0f * fontScale;

    mc::GlStateManager::pushMatrix();
    mc::GlStateManager::scalef(1.0f, 0.15f, 1.0f); // 長方形のスケール
    mc::GlStateManager::translatef(0.0f, -0.2f, 0.0f);

    // 長方形を描画
    builder->begin(mc::BufferBuilder::DrawMode::QUADS);
    builder->vertex(-squareSize, -1.0f, 0.0f);
    builder->vertex(squareSize, -1.0f, 0.0f);
    builder->vertex(squareSize, 1.0f, 0.0f);
    builder->vertex(-squareSize, 1.0f, 0.0f);
    builder->end();

    mc::GlStateManager::popMatrix();

    mc::GlStateManager::scalef(-fontScale, -fontScale, fontScale);

    // Y 座標を 0.09 上に移動
    font->draw(playerNameWstr, -fontWidth / fontScale, -0.09f / fontScale, fontColorArgb, false, true);

    mc::GlStateManager::depthMask(1);
    mc::GlStateManager::enableCull();
    mc::GlStateManager::enableTexture();
    mc::GlStateManager::enableFog();
    mc::GlStateManager::enableLighting();
    if (!player->invoke_isSneaking())
        mc::GlStateManager::enableDepthTest();
    mc::GlStateManager::popMatrix();
};

void MCHPIndicator::RenderHPIndicator(float yaw, float pitch, float partialTicks, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, mc_boost::shared_ptr<mc::Player> &player, mc::Minecraft *minecraft, mc::GameRenderer *gameRenderer, bool isThirdPerson, mc::BufferBuilder *builder, mc::Font *font){
    mc::GlStateManager::pushMatrix();
    mc::GlStateManager::depthFunc(3);
    if (!player->invoke_isSneaking())
        mc::GlStateManager::disableDepthTest();
    mc::GlStateManager::disableCull();
    mc::GlStateManager::disableLighting();
    mc::GlStateManager::disableFog();
    mc::GlStateManager::disableTexture();
    mc::GlStateManager::enableBlend();
    mc::GlStateManager::blendFunc(MC_GL_SRC_ALPHA, MC_GL_ONE_MINUS_SRC_ALPHA);
    mc::GlStateManager::depthMask(0);
    
    unsigned int fontColorArgb;
    {
        fontColorArgb = 0xFFFFFFFF;

        float alphaFloat = player->invoke_isSneaking() ? 0.5f : 1.0f;
        unsigned char newAlpha = alphaFloat * 255.0f;
        fontColorArgb = (fontColorArgb & 0x00FFFFFF) | (newAlpha << 24);
    }

    wchar_t healthWstr[16];
    mc::swprintf(healthWstr, 16, L"HP: %.0f", ceil(player->getHealth()));

    mc::GlStateManager::color4f(0.0f, 0.0f, 0.0f, player->invoke_isSneaking() ? 0.25f : 0.5f);

    mc::Vec3 me_pos(
        (me->position.x - me->prevPos.x) * partialTicks + me->prevPos.x,
        (me->position.y - me->prevPos.y) * partialTicks + me->prevPos.y,
        (me->position.z - me->prevPos.z) * partialTicks + me->prevPos.z
    );

    mc::Vec3 name_tag_pos(
        (player->position.x - player->prevPos.x) * partialTicks + player->prevPos.x,
        (player->position.y - player->prevPos.y) * partialTicks + player->prevPos.y + player->height + 0.5f,
        (player->position.z - player->prevPos.z) * partialTicks + player->prevPos.z
    );

    // プレイヤーの位置に移動
    mc::GlStateManager::translatef(
        -me_pos.x + name_tag_pos.x,
        -me_pos.y + name_tag_pos.y,
        -me_pos.z + name_tag_pos.z
    );

    mc::GlStateManager::translatef(0.0f, -0.05f, 0.0f);

    // プレイヤーの向いてる方向に合わせる
    mc::GlStateManager::rotatef(-yaw, 0.0f, 1.0f, 0.0f);
    mc::GlStateManager::rotatef(pitch, 1.0f, 0.0f, 0.0f);

    if (isThirdPerson)
        mc::GlStateManager::scalef(-1.0f, 1.0f, 1.0f);

    // フォントのサイズ
    float fontScale = 0.03f;

    float fontWidth = font->width(healthWstr) * fontScale / 2.0f;

    float squareSize = fontWidth + 2.0f * fontScale;

    mc::GlStateManager::pushMatrix();
    mc::GlStateManager::scalef(1.0f, 0.15f, 1.0f); // 長方形のスケール
    mc::GlStateManager::translatef(0.0f, -0.2f, 0.0f);

    // 長方形を描画
    builder->begin(mc::BufferBuilder::DrawMode::QUADS);
    builder->vertex(-squareSize, -1.0f, 0.0f);
    builder->vertex(squareSize, -1.0f, 0.0f);
    builder->vertex(squareSize, 1.0f, 0.0f);
    builder->vertex(-squareSize, 1.0f, 0.0f);
    builder->end();

    mc::GlStateManager::popMatrix();

    mc::GlStateManager::scalef(-fontScale, -fontScale, fontScale);

    // Y 座標を 0.09 上に移動
    font->draw(healthWstr, -fontWidth / fontScale, -0.09f / fontScale, fontColorArgb, false, true);

    mc::GlStateManager::depthMask(1);
    mc::GlStateManager::enableCull();
    mc::GlStateManager::enableTexture();
    mc::GlStateManager::enableFog();
    mc::GlStateManager::enableLighting();
    if (!player->invoke_isSneaking())
        mc::GlStateManager::enableDepthTest();
    mc::GlStateManager::popMatrix();
};

void MCHPIndicator::RenderRoleIcons(float yaw, float pitch, float partialTicks, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, mc_boost::shared_ptr<mc::Player> &player, mc::Minecraft *minecraft, mc::GameRenderer *gameRenderer, bool isThirdPerson, mc::BufferBuilder *builder, mc::Font *font){
    return;

    mc::GlStateManager::pushMatrix();
    mc::GlStateManager::depthFunc(3);
    if (!player->invoke_isSneaking())
        mc::GlStateManager::disableDepthTest();
    mc::GlStateManager::disableCull();
    mc::GlStateManager::disableLighting();
    mc::GlStateManager::disableFog();
    mc::GlStateManager::enableBlend();
    mc::GlStateManager::blendFunc(MC_GL_SRC_ALPHA, MC_GL_ONE_MINUS_SRC_ALPHA);
    mc::GlStateManager::depthMask(0);

    wchar_t *playerNameWstr = (wchar_t *) player->nnidWchar;
    mc::Vec3 me_pos(
        (me->position.x - me->prevPos.x) * partialTicks + me->prevPos.x,
        (me->position.y - me->prevPos.y) * partialTicks + me->prevPos.y,
        (me->position.z - me->prevPos.z) * partialTicks + me->prevPos.z
    );
    mc::Vec3 name_tag_pos(
        (player->position.x - player->prevPos.x) * partialTicks + player->prevPos.x,
        (player->position.y - player->prevPos.y) * partialTicks + player->prevPos.y + player->height + 0.5f,
        (player->position.z - player->prevPos.z) * partialTicks + player->prevPos.z
    );
    
    // プレイヤーの位置に移動
    mc::GlStateManager::translatef(
        -me_pos.x + name_tag_pos.x,
        -me_pos.y + name_tag_pos.y,
        -me_pos.z + name_tag_pos.z
    );
    
    mc::GlStateManager::translatef(0.0f, 0.25f, 0.0f);

    // プレイヤーの向いてる方向に合わせる
    mc::GlStateManager::rotatef(-yaw, 0.0f, 1.0f, 0.0f);
    mc::GlStateManager::rotatef(pitch, 1.0f, 0.0f, 0.0f);

    if (isThirdPerson)
        mc::GlStateManager::scalef(-1.0f, 1.0f, 1.0f);

    // RenderNameTagと同じ計算で名前タグの幅を求める
    float fontScale = 0.03f;
    float fontWidth = font->width(playerNameWstr) * fontScale / 2.0f;
    float squareSize = fontWidth + 2.0f * fontScale;

    // アイコンと名前タグの距離を調整する定数
    const float ICON_DISTANCE_FROM_NAMETAG = 0.2f;

    // RenderNameTagと完全に同じ変換を適用
    mc::GlStateManager::pushMatrix();
    mc::GlStateManager::scalef(1.0f, 0.15f, 1.0f); // 長方形のスケール
    mc::GlStateManager::translatef(0.0f, -0.2f, 0.0f);

    // MCRoleManagerからプレイヤーのロールを取得
    MCRoleManager* roleManager = MCRoleManager::getInstance();
    
    // プレイヤー名からロールを抽出
    std::string miiName = MCPlayerInfo(player->firstUid.uid).getMiiName();
    std::vector<UserRole> playerRoles = MCRoleManager::extractRoles(miiName);
    
    // ロールが存在しない場合は描画をスキップ
    if (playerRoles.empty()) {
        mc::GlStateManager::popMatrix();
        mc::GlStateManager::depthMask(1);
        mc::GlStateManager::enableCull();
        mc::GlStateManager::enableTexture();
        mc::GlStateManager::enableFog();
        mc::GlStateManager::enableLighting();
        if (!player->invoke_isSneaking())
            mc::GlStateManager::enableDepthTest();
        mc::GlStateManager::popMatrix();
        return;
    }
    
    // ロールの優先度順にソート
    roleManager->sortRolesByPriority(playerRoles);

    float iconStartX = squareSize + ICON_DISTANCE_FROM_NAMETAG;
    //float iconSpacing = 0.4f; // アイコン間の間隔
    
    // 最初のロールのみを描画
    UserRole role = playerRoles[0];
    
    float iconX = iconStartX;
    float iconY = 0.0f;
    
    // 正方形のサイズ（Y方向のスケール0.15を考慮）
    float sideX = 1.0f * 0.15f;
    float sideY = 1.0f;

    // 1. 背景の正方形を描画
    mc::GlStateManager::disableTexture();
    mc::GlStateManager::color4f(0.0f, 0.0f, 0.0f, player->invoke_isSneaking() ? 0.25f : 0.5f);
    
    builder->begin(mc::BufferBuilder::DrawMode::QUADS);
    builder->vertex(iconX - sideX, iconY - sideY, 0.0f);
    builder->vertex(iconX + sideX, iconY - sideY, 0.0f);
    builder->vertex(iconX + sideX, iconY + sideY, 0.0f);
    builder->vertex(iconX - sideX, iconY + sideY, 0.0f);
    builder->end();

    // 2. ロールアイコンを描画
    int textureId;
    bool hasTexture = roleManager->getRoleIconTexture(role, textureId);
    
    if (hasTexture) {
        mc::GlStateManager::enableTexture();
        mc::GlStateManager::color4f(1.0f, 1.0f, 1.0f, player->invoke_isSneaking() ? 0.5f : 1.0f);
        
        mc::Textures* textures = mc::Minecraft::GetInstance()->textures;
        textures->bind(textureId);

        float logoSideX = sideX * 0.8f;
        float logoSideY = sideY * 0.8f;

        builder->begin(mc::BufferBuilder::DrawMode::QUADS);
        // UV座標を左右反転（U座標を1.0fと0.0fを入れ替え）
        builder->vertexUV(iconX - logoSideX, iconY - logoSideY, 0.0f, 1.0f, 1.0f); // 左下（U=1.0f）
        builder->vertexUV(iconX + logoSideX, iconY - logoSideY, 0.0f, 0.0f, 1.0f); // 右下（U=0.0f）
        builder->vertexUV(iconX + logoSideX, iconY + logoSideY, 0.0f, 0.0f, 0.0f); // 右上（U=0.0f）
        builder->vertexUV(iconX - logoSideX, iconY + logoSideY, 0.0f, 1.0f, 0.0f); // 左上（U=1.0f）
        builder->end();
    } else {
        // アイコンが読み込まれていない場合は非同期読み込みを試行
        roleManager->loadRoleIconAsync(role);
        
        // デバッグ用: ロゴが読み込まれていない場合は白い正方形を描画
        mc::GlStateManager::disableTexture();
        mc::GlStateManager::color4f(1.0f, 1.0f, 1.0f, 0.8f);
        
        float debugSideX = sideX * 0.6f;
        float debugSideY = sideY * 0.6f;
        
        builder->begin(mc::BufferBuilder::DrawMode::QUADS);
        builder->vertex(iconX - debugSideX, iconY - debugSideY, 0.0f);
        builder->vertex(iconX + debugSideX, iconY - debugSideY, 0.0f);
        builder->vertex(iconX + debugSideX, iconY + debugSideY, 0.0f);
        builder->vertex(iconX - debugSideX, iconY + debugSideY, 0.0f);
        builder->end();
    }

    mc::GlStateManager::popMatrix();

    mc::GlStateManager::depthMask(1);
    mc::GlStateManager::enableCull();
    mc::GlStateManager::enableTexture();
    mc::GlStateManager::enableFog();
    mc::GlStateManager::enableLighting();
    if (!player->invoke_isSneaking())
        mc::GlStateManager::enableDepthTest();
    mc::GlStateManager::popMatrix();
};

void MCHPIndicator::LevelRenderer_renderEntities_Hook_EndCall()
{
    if (!IsEnable())
        return;

    const float &partialTicks = LevelRenderer_renderEntities_Hook_partialTicks;
    
    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return;
    
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;

    mc::Level *level = me->level;
    if (!level)
        return;

    mc::GameRenderer *gameRenderer = minecraft->gameRenderer;

    bool isFirstPerson = gameRenderer->getCameraThirdPerson() == 0;
    bool isThirdPerson = gameRenderer->getCameraThirdPerson() == 2;

    float yaw = gameRenderer->getCameraYRot(partialTicks);
    float pitch = gameRenderer->getCameraXRot(partialTicks);

    for (mc_boost::shared_ptr<mc::Player> &player : level->players)
    {
        // 一人称の場合自分はスキップ
        if (isFirstPerson && me.get() == player.get())
            continue;

        mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();
        mc::Font *font = minecraft->font;
        
        {
            RenderNameTag(yaw, pitch, partialTicks, me, player, minecraft, gameRenderer, isThirdPerson, builder, font);
        }

        {
            RenderHPIndicator(yaw, pitch, partialTicks, me, player, minecraft, gameRenderer, isThirdPerson, builder, font);
        }

        {
            if(opend->getToggleModule().count("RoleIcon") && opend->getToggleModule().at("RoleIcon")->IsEnable())
                RenderRoleIcons(yaw, pitch, partialTicks, me, player, minecraft, gameRenderer, isThirdPerson, builder, font);
            
        }
    }
}

#endif // MICRO_DIAMOND_ENABLED
