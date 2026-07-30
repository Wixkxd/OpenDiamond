#pragma once

#include <opend/ui/OpenD.h>
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/BufferedImage.hpp>
#include <libs/mc/rendering/Tesselator.hpp>
#include <libs/mc/rendering/Textures.hpp>

#include "model_parser.h"

#include <vector>

#include "../../../../interfaces/module/OpenDToggleModule.h"
#include "../../../MCHookEvent.h"

class OpenD;

class MCCosmetics : public OpenDToggleModule, MCHookEvent
{
private:
    std::vector<Config> cosmetics;
    int currentCosmetic = -1;
    int prevSelection;

    int32_t texture = -1;
    GHResourceData *textureResourceData = nullptr;

    // TODO: 描画はModelRendererみたいなクラスを作ってそっちにまとめる
    // TODO: てかまずこのヘッダをソースファイルに分割する
    Model currentModel;
    Animation currentAnimation;
    const Animation::AnimationData *currentAnimationData = nullptr;
    float animationTime = 0.0f;
    int currentAnimationIndex = -1;
    int prevAnimationSelection;
    
public:
    MCCosmetics(OpenD *opend)
        : OpenDToggleModule(opend, ("Cosmetics"), OPEN_D_MESSAGE_RENDER_COSMETICS, OPEN_D_TEXTURE_NULL)
    {
    }

    void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();

        if (GHUI::Button("Update"))
            LoadConfigs();
        
        std::vector<const char*> cosmeticLabels;
        for (const Config &config : cosmetics)
            cosmeticLabels.push_back(config.title.c_str());

        if (!cosmeticLabels.empty())
        {
            if (currentCosmetic < 0 || currentCosmetic >= (int) cosmeticLabels.size())
                currentCosmetic = 0;

            prevSelection = currentCosmetic;

            if (GHUI::BeginCombo("Select Cosmetic", cosmeticLabels[currentCosmetic]))
            {
                for (int i = 0; i < (int)cosmeticLabels.size(); ++i)
                {
                    bool isSelected = (currentCosmetic == i);
                    if (GHUI::Selectable(cosmeticLabels[i], isSelected))
                        currentCosmetic = i;

                    if (isSelected)
                        GHUI::SetItemDefaultFocus();
                }
                GHUI::EndCombo();
            }

            if (prevSelection != currentCosmetic)
                ApplyCosmetic(cosmetics[currentCosmetic]);
            
            if (!currentAnimation.animations.empty())
            {
                std::vector<const char*> animationLabels;
                std::vector<const Animation::AnimationData*> animationDatas;

                animationLabels.push_back("None");
                animationDatas.push_back(nullptr);

                for (auto const &[key, val] : currentAnimation.animations)
                {
                    animationLabels.push_back(key.c_str());
                    animationDatas.push_back(&val);
                }

                if (currentAnimationIndex < 0 || currentAnimationIndex >= (int) animationLabels.size())
                    currentAnimationIndex = 0;

                prevAnimationSelection = currentAnimationIndex;

                if (GHUI::BeginCombo("Select Animation", animationLabels[currentAnimationIndex]))
                {
                    for (int i = 0; i < (int)animationLabels.size(); ++i)
                    {
                        bool isSelected = (currentAnimationIndex == i);
                        if (GHUI::Selectable(animationLabels[i], isSelected))
                            currentAnimationIndex = i;

                        if (isSelected)
                            GHUI::SetItemDefaultFocus();
                    }
                    GHUI::EndCombo();
                }

                if (prevAnimationSelection != currentAnimationIndex)
                {
                    currentAnimationData = animationDatas[currentAnimationIndex];
                    animationTime = 0.0f;
                }
            }
        }
    }

    void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);

        // TODO: 選択中のモデル+アニメーションを保存
    }
    
    void LoadConfigs()
    {
        cosmetics.clear();
        std::filesystem::path cosmeticsPath = "OpenDiamond/cosmetics";
        for (const auto &entry : std::filesystem::directory_iterator(cosmeticsPath))
        {
            if (!entry.is_directory())
                continue;

            std::filesystem::path configPath = entry.path() / "config.json";
            if (!std::filesystem::exists(configPath))
                continue;
            
            try
            {
                Config config = ModelParser::LoadConfigFile(configPath.string().c_str(), &opend->getGHFW());
                cosmetics.push_back(config);
            }
            catch (const stb::json::exception &e)
            {
                DEBUG_FUNCTION_LINE("%s", e.what());
            }
            catch (const std::exception &e)
            {
                DEBUG_FUNCTION_LINE("%s", e.what());
            }
        }

        if (!cosmetics.empty())
            currentCosmetic = 0;
        else
            currentCosmetic = -1;
    }

    void ApplyCosmetic(const Config &config)
    {
        if (texture != -1)
        {
            mc::Minecraft::GetInstance()->textures->releaseTexture(texture);
            texture = -1;
        }
        
        textureResourceData = opend->getGHFW().createResourceData(config.texturePath.c_str());

        currentModel = ModelParser::LoadModelFile(config.geometryPath.string().c_str(), &opend->getGHFW());

        if (std::filesystem::exists(config.animationPath))
        {
            try
            {
                currentAnimation = ModelParser::LoadAnimationFile(config.animationPath.string().c_str(), &opend->getGHFW());
            }
            catch (const stb::json::exception &e)
            {
                DEBUG_FUNCTION_LINE("%s", e.what());
            }
            catch (const std::exception &e)
            {
                DEBUG_FUNCTION_LINE("%s", e.what());
            }
        }
        else
        {
            currentAnimation = Animation();
        }
        
        currentAnimationIndex = -1;
        currentAnimationData = nullptr;
    }

    void RenderCosmetic(const Config &config)
    {
        if (!IsEnable() || texture == -1)
            return;

        if (currentModel.geometry.empty())
            return;

        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;

        const auto &geo = currentModel.geometry[0];
        const float texWidth  = geo.description.textureWidth;
        const float texHeight = geo.description.textureHeight;

        std::unordered_map<std::string, std::vector<const Model::Geometry::Bone*>> boneChildren;
        for (const auto &bone : geo.bones)
        {
            if (!bone.parent.empty())
                boneChildren[bone.parent].push_back(&bone);
        }
        
        mc::GlStateManager::disableLighting();
        mc::GlStateManager::disableTexture();

        mc::GlStateManager::pushMatrix();
        mc::GlStateManager::bindTexture(texture);
        
        mc::GlStateManager::scalef(-1.0f, 1.0f, 1.0f);
        
        mc::GlStateManager::scalef(config.scale.x, config.scale.y, config.scale.z);

        mc::GlStateManager::translatef(
            geo.description.visibleBoundsOffset.x,
            geo.description.visibleBoundsOffset.y,
            geo.description.visibleBoundsOffset.z
        );

        mc::GlStateManager::scalef((1.0f / 16.0f), -(1.0f / 16.0f), (1.0f / 16.0f));

        mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

        for (const auto &bone : geo.bones)
        {
            if (bone.parent.empty())
                RenderBone(builder, bone, boneChildren, texWidth, texHeight);
        }

        mc::GlStateManager::popMatrix();

        mc::GlStateManager::enableLighting();
        mc::GlStateManager::enableTexture();
    }

    const Animation::Bone *GetAnimationBone(const std::string &name)
    {
        if (!currentAnimationData)
            return nullptr;

        auto it = currentAnimationData->bones.find(name);
        if (it != currentAnimationData->bones.end())
            return &it->second;
        
        return nullptr;
    }

    float GetAnimatedValue(
        const std::map<float, Animation::Bone::Keyframe> &timeline, 
        float defaultValue,
        int axisIndex = 0)
    {
        if (timeline.empty())
            return defaultValue;

        auto it = timeline.upper_bound(animationTime);
        
        if (it == timeline.begin())
        {
            const auto &keyframe = it->second;
            return GetKeyframeValue(keyframe, axisIndex);
        }
        
        auto prev = std::prev(it);
        
        if (it == timeline.end())
        {
            const auto &keyframe = prev->second;
            return GetKeyframeValue(keyframe, axisIndex);
        }

        float t0 = prev->first;
        float t1 = it->first;
        float t = (animationTime - t0) / (t1 - t0);
        
        const auto &keyframe0 = prev->second;
        const auto &keyframe1 = it->second;
        
        float v0 = GetKeyframeValue(keyframe0, axisIndex);
        float v1 = GetKeyframeValue(keyframe1, axisIndex);
        
        if (keyframe1.lerpMode == "constant")
        {
            return v0;
        }
        else if (keyframe1.lerpMode == "catmullrom")
        {
            float vPrev = (prev != timeline.begin()) ? GetKeyframeValue(std::prev(prev)->second, axisIndex) : v0;
            auto nextIt = std::next(it);
            float vNext = (nextIt != timeline.end()) ? GetKeyframeValue(nextIt->second, axisIndex) : v1;
            float t2 = t*t;
            float t3 = t2*t;
            return 0.5f * ((2*v0) + (-vPrev + v1)*t + (2*vPrev - 5*v0 + 4*v1 - vNext)*t2 + (-vPrev + 3*v0 - 3*v1 + vNext)*t3);
        }
        else if (keyframe1.lerpMode == "quadratic")
        {
            return v0 + (v1 - v0) * (t*t);
        }
        else // linear
        {
            return v0 + (v1 - v0) * t;
        }
    }

    float GetKeyframeValue(const Animation::Bone::Keyframe &keyframe, int axisIndex)
    {
        switch(axisIndex)
        {
            case 0: return keyframe.post.x;
            case 1: return keyframe.post.y;
            case 2: return keyframe.post.z;
            default: return 0.0f;
        }
    }

    void RenderBone(mc::BufferBuilder *builder,
        const Model::Geometry::Bone &bone,
        const std::unordered_map<std::string, std::vector<const Model::Geometry::Bone*>> &boneChildren,
        const float texWidth, const float texHeight)
    {
        mc::GlStateManager::pushMatrix();
        
        const Animation::Bone *animBone = GetAnimationBone(bone.name);

        Vec3f rotation = bone.rotation;
        Vec3f position = Vec3f(0, 0, 0);
        Vec3f scale = Vec3f(1, 1, 1);

        if (animBone)
        {
            if (!animBone->rotation.empty())
            {
                rotation.x = -GetAnimatedValue(animBone->rotation, bone.rotation.x, 0);
                rotation.y = GetAnimatedValue(animBone->rotation, bone.rotation.y, 1);
                rotation.z = -GetAnimatedValue(animBone->rotation, bone.rotation.z, 2);
            }

            if (!animBone->position.empty())
            {
                position.x = GetAnimatedValue(animBone->position, 0.0f, 0);
                position.y = GetAnimatedValue(animBone->position, 0.0f, 1);
                position.z = GetAnimatedValue(animBone->position, 0.0f, 2);
            }

            if (!animBone->scale.empty())
            {
                scale.x = GetAnimatedValue(animBone->scale, 1.0f, 0);
                scale.y = GetAnimatedValue(animBone->scale, 1.0f, 1);
                scale.z = GetAnimatedValue(animBone->scale, 1.0f, 2);
            }
        }

        mc::GlStateManager::translatef(bone.pivot.x, bone.pivot.y, bone.pivot.z);
        mc::GlStateManager::translatef(position.x, position.y, position.z);
        mc::GlStateManager::rotatef(rotation.z, 0, 0, 1);
        mc::GlStateManager::rotatef(rotation.y, 0, 1, 0);
        mc::GlStateManager::rotatef(rotation.x, 1, 0, 0);
        mc::GlStateManager::scalef(scale.x, scale.y, scale.z);
        mc::GlStateManager::translatef(-bone.pivot.x, -bone.pivot.y, -bone.pivot.z);

        // TODO: このfor文はディスプレイリストを使って高速化できる
        for (const auto &cube : bone.cubes)
        {
            mc::GlStateManager::pushMatrix();
            
            mc::GlStateManager::translatef(cube.pivot.x, cube.pivot.y, cube.pivot.z);
            mc::GlStateManager::rotatef(-cube.rotation.z, 0, 0, 1);
            mc::GlStateManager::rotatef(cube.rotation.y, 0, 1, 0);
            mc::GlStateManager::rotatef(-cube.rotation.x, 1, 0, 0);
            mc::GlStateManager::translatef(-cube.pivot.x, -cube.pivot.y, -cube.pivot.z);

            CenterBox3D(builder,
                cube.origin.x, cube.origin.y, cube.origin.z,
                cube.size.x, cube.size.y, cube.size.z,
                cube.uv.u, cube.uv.v, cube.mirror,
                texWidth, texHeight);
            
            mc::GlStateManager::popMatrix();
        }

        auto it = boneChildren.find(bone.name);
        if (it != boneChildren.end())
        {
            for (const auto *child : it->second)
                RenderBone(builder, *child, boneChildren, texWidth, texHeight);
        }
        
        mc::GlStateManager::popMatrix();
    }

    void Main() override
    {
        if (!IsEnable())
            return;
        
        if (currentAnimationData)
        {
            float deltaTime = 1.0f / 60.0f; // TODO: ちゃんとfps取得するようにする
            animationTime += deltaTime;
            
            if (animationTime > currentAnimationData->animationLength)
            {
                if (currentAnimationData->loop)
                    animationTime = fmodf(animationTime, currentAnimationData->animationLength);
                else
                    animationTime = currentAnimationData->animationLength;
            }
        }

        if (texture != -1)
            return;
        
        if (!textureResourceData || textureResourceData->isLoading())
            return;
        
        mc::BufferedImage *bufferedImage = mc::BufferedImage::Ctor(
            nullptr, 
            (unsigned char *) textureResourceData->getBuffer(), 
            textureResourceData->getSize()
        );
        texture = mc::GlStateManager::genTexture();
        mc::Minecraft::GetInstance()->textures->loadTexture(bufferedImage, texture);
    }

    // TODO: いぬぽのコードそのままなのでリメイクする
    void CenterBox3D(mc::BufferBuilder *builder,
        float x, float y, float z,
        float sX, float sY, float sZ,
        float u, float v, bool mirror,
        float textureWidth, float textureHeight)
    {
        const float px = 1.0f / textureWidth;
        const float py = 1.0f / textureHeight;

        float u_top = u + sZ;
        float v_top = v;

        float u_bottom = u + sZ + sX;
        float v_bottom = v;

        float u_west = u;
        float v_west = v + sZ;

        float u_north = u + sZ;
        float v_north = v + sZ;

        float u_east = u + sZ + sX;
        float v_east = v + sZ;

        float u_south = u + sZ + sX + sZ;
        float v_south = v + sZ;

        // === TOP === (上面：sX × sZ)
        {
            float u1 = u_top * px;
            float v1 = v_top * py;
            float u2 = (u_top + sX) * px;
            float v2 = (v_top + sZ) * py;

            builder->begin(MC_GL_QUADS);
            if (mirror) {
                builder->vertexUV(x, y + sY, z + sZ, u2, v1); // 左奥
                builder->vertexUV(x + sX, y + sY, z + sZ, u1, v1); // 右奥
                builder->vertexUV(x + sX, y + sY, z, u1, v2); // 右前
                builder->vertexUV(x, y + sY, z, u2, v2); // 左前
            }
            else {
                builder->vertexUV(x, y + sY, z + sZ, u1, v1);
                builder->vertexUV(x + sX, y + sY, z + sZ, u2, v1);
                builder->vertexUV(x + sX, y + sY, z, u2, v2);
                builder->vertexUV(x, y + sY, z, u1, v2);
            }
            builder->end();
        }

        // === BOTTOM === (底面：sX × sZ)
        {
            float u1 = u_bottom * px;
            float v1 = v_bottom * py;
            float u2 = (u_bottom + sX) * px;
            float v2 = (v_bottom + sZ) * py;

            builder->begin(MC_GL_QUADS);
            if (mirror) {
                builder->vertexUV(x, y, z + sZ, u2, v1);
                builder->vertexUV(x + sX, y, z + sZ, u1, v1);
                builder->vertexUV(x + sX, y, z, u1, v2);
                builder->vertexUV(x, y, z, u2, v2);
            }
            else {
                builder->vertexUV(x, y, z + sZ, u1, v1);
                builder->vertexUV(x + sX, y, z + sZ, u2, v1);
                builder->vertexUV(x + sX, y, z, u2, v2);
                builder->vertexUV(x, y, z, u1, v2);
            }
            builder->end();
        }

        // === LEFT === (左面：sZ × sY)
        {
            float u1 = u_west * px;
            float v1 = v_west * py;
            float u2 = (u_west + sZ) * px;
            float v2 = (v_west + sY) * py;

            builder->begin(MC_GL_QUADS);
            builder->vertexUV(x, y + sY, z + sZ, u1, v1);
            builder->vertexUV(x, y + sY, z, u2, v1);
            builder->vertexUV(x, y, z, u2, v2);
            builder->vertexUV(x, y, z + sZ, u1, v2);
            builder->end();
        }

        // === FRONT === (前面：sX × sY)
        {
            float u1 = u_north * px;
            float v1 = v_north * py;
            float u2 = (u_north + sX) * px;
            float v2 = (v_north + sY) * py;

            builder->begin(MC_GL_QUADS);
            if (mirror) {
                builder->vertexUV(x, y + sY, z, u2, v1);
                builder->vertexUV(x + sX, y + sY, z, u1, v1);
                builder->vertexUV(x + sX, y, z, u1, v2);
                builder->vertexUV(x, y, z, u2, v2);
            }
            else {
                builder->vertexUV(x, y + sY, z, u1, v1);
                builder->vertexUV(x + sX, y + sY, z, u2, v1);
                builder->vertexUV(x + sX, y, z, u2, v2);
                builder->vertexUV(x, y, z, u1, v2);
            }
            builder->end();
        }

        // === RIGHT === (右面：sZ × sY)
        {
            float u1 = u_east * px;
            float v1 = v_east * py;
            float u2 = (u_east + sZ) * px;
            float v2 = (v_east + sY) * py;

            builder->begin(MC_GL_QUADS);
            builder->vertexUV(x + sX, y + sY, z, u1, v1);
            builder->vertexUV(x + sX, y + sY, z + sZ, u2, v1);
            builder->vertexUV(x + sX, y, z + sZ, u2, v2);
            builder->vertexUV(x + sX, y, z, u1, v2);
            builder->end();
        }

        // === BACK === (背面：sX × sY)
        {
            float u1 = u_south * px;
            float v1 = v_south * py;
            float u2 = (u_south + sX) * px;
            float v2 = (v_south + sY) * py;

            builder->begin(MC_GL_QUADS);
            if (mirror) {
                builder->vertexUV(x + sX, y + sY, z + sZ, u2, v1);
                builder->vertexUV(x, y + sY, z + sZ, u1, v1);
                builder->vertexUV(x, y, z + sZ, u1, v2);
                builder->vertexUV(x + sX, y, z + sZ, u2, v2);
            }
            else {
                builder->vertexUV(x + sX, y + sY, z + sZ, u1, v1);
                builder->vertexUV(x, y + sY, z + sZ, u2, v1);
                builder->vertexUV(x, y, z + sZ, u2, v2);
                builder->vertexUV(x + sX, y, z + sZ, u1, v2);
            }
            builder->end();
        }
    }

    void onPostRenderBody_Hook_Call() override
    {
        if (currentCosmetic == -1)
            return;
        
        // register mc_boost::shared_ptr<mc::Entity> *entity asm("r28");
        
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        // mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        // if (!me)
        //     return;
        
        // if (entity->get() != me.get())
        //     return;
        
        int activeTexture = mc::GlStateManager::sActiveTexture;
        int originalTexture = mc::GlStateManager::TEXTURES[activeTexture]->texture;
        RenderCosmetic(cosmetics[currentCosmetic]);
        minecraft->textures->bind(originalTexture);
    }
};
