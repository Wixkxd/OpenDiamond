#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <libs/mc/rendering/GameRenderer.hpp>
#include <libs/mc/rendering/Font.hpp>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"
#include "../../MCRoleManager.h"
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/util/swprintf.hpp>
#include <libs/mc/rendering/EntityRenderDispatcher.hpp>


class OpenD;

class MCRoleIcon : public OpenDToggleModule, public MCHookEvent
{
private:
    float LevelRenderer_renderEntities_Hook_partialTicks;

public:
    inline MCRoleIcon(OpenD *opend)
        : OpenDToggleModule(opend, ("RoleIcon"), OPEN_D_MESSAGE_RENDER_ROLE_ICON, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        // MCRoleManager is disabled.
    }

    void LevelRenderer_renderEntities_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> *entity, mc::Culler *culler, float partialTicks) override {
        LevelRenderer_renderEntities_Hook_partialTicks = partialTicks;
    }

    void LevelRenderer_renderEntities_Hook_EndCall() override {
        return;

        if (!IsEnable()) return;
        if((opend->getToggleModule().count("BetterNameTag") && opend->getToggleModule().at("BetterNameTag")->IsEnable())||
           (opend->getToggleModule().count("HPIndicator") && opend->getToggleModule().at("HPIndicator")->IsEnable())) return;

        const float &partialTicks = LevelRenderer_renderEntities_Hook_partialTicks;
        
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft) return;
        
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me) return;

        mc::Level *level = me->level;
        if (!level) return;

        mc::GameRenderer *gameRenderer = minecraft->gameRenderer;

        bool isFirstPerson = gameRenderer->getCameraThirdPerson() == 0;
        bool isThirdPerson = gameRenderer->getCameraThirdPerson() == 2;

        float yaw = gameRenderer->getCameraYRot(partialTicks);
        float pitch = gameRenderer->getCameraXRot(partialTicks);

        for (mc_boost::shared_ptr<mc::Player> &player : level->players)
        {
            if (isFirstPerson && me.get() == player.get()) continue;
            if (!opend->getToggleModule().at("NameTag")->IsEnable() && 
                me.get() == player.get()) continue;
            if (me->isInvisibleTo(player)) continue;
                

            mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();
            mc::Font *font = minecraft->font;
            
            RenderRoleIcons(yaw, pitch, partialTicks, me, player, minecraft, gameRenderer, isThirdPerson, builder, font);
        }
    }

    inline void RenderRoleIcons(float yaw, float pitch, float partialTicks, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, mc_boost::shared_ptr<mc::Player> &player, mc::Minecraft *minecraft, mc::GameRenderer *gameRenderer, bool isThirdPerson, mc::BufferBuilder *builder, mc::Font *font) {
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
        float playerHeight = player->height;
        if(!player->invoke_isSneaking()) playerHeight += 0.185f;
        else playerHeight -= 0.2f;
        mc::Vec3 name_tag_pos(
            (player->position.x - player->prevPos.x) * partialTicks + player->prevPos.x,
            (player->position.y - player->prevPos.y) * partialTicks + player->prevPos.y + playerHeight,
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
        const float ICON_DISTANCE_FROM_NAMETAG = 0.05;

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
    }
};
