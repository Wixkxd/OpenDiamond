#pragma once

#include <map>
#include <mutex>
#include <vector>
#include <atomic>

#include <OpenDiamondConfig.h>
#include <utils/kernel.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/BufferedImage.hpp>
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/world/level/dimension/TheEndDimension.hpp>
#include <libs/mc/world/level/dimension/DimensionType.hpp>
#include <libs/mc/rendering/Renderer.hpp>
#include <libs/mc/rendering/Tesselator.hpp>

#include "MCTimeChanger.h"
#include "MCWeatherChanger.h"

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"
#include "../../MCFileReader.h" // 新しいライブラリをインクルード

class OpenD;

class MCCustomSky : public OpenDToggleModule, public MCHookEvent
{
    enum class SkyType
    {
        Day,
        Night,
        Dusk,
        Rain,
        End,
        Count
    };

    struct CustomSky
    {
        std::string path;
        mc::BufferedImage* images[6]{};
        int texIds[6]{};
        bool empty{ true };
        std::atomic_bool loadingRequested{ false };
        std::atomic_bool loadedImage{ false };
        
        CustomSky() {
            for (int i = 0; i < 6; i++) {
                images[i] = nullptr;
                texIds[i] = 0;
            }
        }
        
        ~CustomSky() {
            // MCCustomSky のデストラクタから cleanupImages を呼び出すので、ここでは何もしない
        }
        
        void cleanupImages(MCCustomSky* parent) {
            std::lock_guard<std::mutex> lock(parent->texturesToDeleteMtx);
            for (int i = 0; i < 6; i++) {
                if (images[i]) {
                    mc::BufferedImage::Dtor(images[i], true);
                    images[i] = nullptr;
                }
                if (texIds[i] != 0) {
                    parent->texturesToDelete.push_back(texIds[i]);
                }
                texIds[i] = 0;
            }
        }
    };

    bool initialized = false;
    bool hasStartedLoading = false;
    std::map<SkyType, CustomSky> customSkys;
    std::mutex mtx;
    std::vector<int> texturesToDelete;
    std::mutex texturesToDeleteMtx;

    float rotate = 0.0f;
    float rotateSpeed = 0.01f;
    bool rotateClockwise = false;

    int vertexList[6][4][5]{
        {   // 北
            {0, 0, 0, 1, 1},
            {1, 0, 0, 0, 1},
            {1, 1, 0, 0, 0},
            {0, 1, 0, 1, 0}
        },{ // 西
            {0, 0, 0, 0, 1},
            {0, 1, 0, 0, 0},
            {0, 1, 1, 1, 0},
            {0, 0, 1, 1, 1}
        },{ // 南
            {0, 0, 1, 0, 1},
            {1, 0, 1, 1, 1},
            {1, 1, 1, 1, 0},
            {0, 1, 1, 0, 0}
        },{ // 東
            {1, 0, 0, 1, 1},
            {1, 1, 0, 1, 0},
            {1, 1, 1, 0, 0},
            {1, 0, 1, 0, 1}
        },{ // 上
            {0, 1, 0, 1, 1},
            {1, 1, 0, 0, 1},
            {1, 1, 1, 0, 0},
            {0, 1, 1, 1, 0}
        },{ // 下
            {0, 0, 0, 1, 0},
            {1, 0, 0, 0, 0},
            {1, 0, 1, 0, 1},
            {0, 0, 1, 1, 1}
        }
    };

public:
    inline MCCustomSky(OpenD* opend)
        : OpenDToggleModule(opend, ("CustomSky"), OPEN_D_MESSAGE_RENDER_CUSTOM_SKY, OPEN_D_TEXTURE_NULL)
    {
        customSkys[SkyType::Day].path = "OpenDiamond/custom_sky/day.png";
        customSkys[SkyType::Night].path = "OpenDiamond/custom_sky/night.png";
        customSkys[SkyType::Dusk].path = "OpenDiamond/custom_sky/dusk.png";
        customSkys[SkyType::Rain].path = "OpenDiamond/custom_sky/rain.png";
        customSkys[SkyType::End].path = "OpenDiamond/custom_sky/end.png";
    }

    inline ~MCCustomSky() {
        for (auto& pair : customSkys) {
            pair.second.cleanupImages(this);
        }
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_CUSTOM_SKY_WARNING]);

        if (GHUI::Button(("Reload All Images"))) {
            ReloadAllCustomSkys();
        }

        GHUI::SliderFloat(("Rotation Speed"), &rotateSpeed, 0.0f, 1.0f, "%.2f");
        GHUI::Checkbox(("Rotate Clockwise"), &rotateClockwise);
        InsertConfig(("rotateSpeed"), rotateSpeed);
        InsertConfig(("rotateClockwise"), rotateClockwise);
    }

    inline void SyncConfig(toml::table& config) override
    {
        OpenDToggleModule::SyncConfig(config);
        rotateSpeed = GetConfig("rotateSpeed", rotateSpeed);
        rotateClockwise = GetConfig("rotateClockwise", rotateClockwise);
    }

    inline void ReloadAllCustomSkys()
    {
        std::lock_guard<std::mutex> lock(mtx);
        for (auto& pair : customSkys) {
            pair.second.cleanupImages(this);
            pair.second.empty = true;
            pair.second.loadingRequested = false;
            pair.second.loadedImage = false;
        }
        hasStartedLoading = false;
    }

    inline void ChangeCustomSky(SkyType skyType, const std::string& filepath)
    {
        std::lock_guard<std::mutex> lock(mtx);

        auto& customSky = customSkys[skyType];

        if (customSky.path == filepath) return;

        // 古いリソースをクリーンアップ
        customSky.cleanupImages(this);
        customSky.path = filepath;
        customSky.empty = true;
        customSky.loadingRequested = false;
        customSky.loadedImage = false;
    }

    /**
     * @brief 非同期でカスタムスカイを読み込み
     */
    inline void LoadCustomSkyAsync(SkyType skyType)
    {
        std::lock_guard<std::mutex> lock(mtx);
        auto& customSky = customSkys[skyType];
        
        // 既に読み込み済み、または読み込み中の場合はスキップ
        if (!customSky.empty || customSky.loadingRequested) {
            return;
        }
        
        customSky.loadingRequested = true;
        std::string skyPath = customSky.path;
        
        // MCFileReaderを使用した非同期読み込み
        MCFileReader::getInstance()->loadFileAsync(
            skyPath,
            // 成功時のコールバック
            [this, skyType](const std::string& filepath, MCFileReader::FileData&& data) {
                this->onSkyLoadSuccess(skyType, std::move(data));
            },
            // エラー時のコールバック
            [this, skyType](const std::string& filepath, const std::string& error) {
                this->onSkyLoadError(skyType, filepath, error);
            }
        );
    }

    /**
     * @brief スカイ読み込み成功時の処理
     */
    inline void onSkyLoadSuccess(SkyType skyType, MCFileReader::FileData&& data)
    {
        // BufferedImageを作成
        mc::BufferedImage* bufferedImage = mc::BufferedImage::Ctor(nullptr, 
            data.as<unsigned char>(), data.size);
        
        if (!bufferedImage) {
            onSkyLoadError(skyType, "", "Failed to create BufferedImage");
            return;
        }
        
        // 画像を6分割するための座標定義
        int width = bufferedImage->getWidth() / 3;
        int height = bufferedImage->getHeight() / 2;
        int splitList[6][4] = {
            { width,     height, width, height }, // 北
            { width * 2, height, width, height }, // 西
            { width * 2, 0,      width, height }, // 南
            { 0,         height, width, height }, // 東
            { width,     0,      width, height }, // 上
            { 0,         0,      width, height }  // 下
        };
        
        // 6つのサブ画像を作成
        mc::BufferedImage* subImages[6];
        bool allSubImagesCreated = true;
        
        for(int i = 0; i < 6; i++) {
            subImages[i] = bufferedImage->getSubimage(
                splitList[i][0], splitList[i][1], 
                splitList[i][2], splitList[i][3]);
            
            if (!subImages[i]) {
                allSubImagesCreated = false;
                // 既に作成されたサブ画像をクリーンアップ
                for (int j = 0; j < i; j++) {
                    if (subImages[j]) {
                        mc::BufferedImage::Dtor(subImages[j], true);
                    }
                }
                break;
            }
        }
        
        // メタデータを更新
        std::lock_guard<std::mutex> lock(mtx);
        auto& customSky = customSkys[skyType];
        
        if (allSubImagesCreated) {
            // 古い画像をクリーンアップ
            customSky.cleanupImages(this);
            
            // 新しい画像を設定
            for (int i = 0; i < 6; ++i) {
                customSky.images[i] = subImages[i];
            }
            customSky.loadedImage = true;
            // empty は LevelRenderer_renderSky_Hook_BeginCall でテクスチャ生成時に false になる
        } else {
            customSky.loadingRequested = false;
        }
        
        // 元の BufferedImage をクリーンアップ
        mc::BufferedImage::Dtor(bufferedImage, true);
        
        // data は自動的に解放される
    }

    /**
     * @brief スカイ読み込みエラー時の処理
     */
    inline void onSkyLoadError(SkyType skyType, const std::string& filepath, const std::string& error)
    {
        // エラーログ出力（必要に応じて実装）
        // std::cout << "Failed to load custom sky: " << filepath << " - " << error << std::endl;
        
        std::lock_guard<std::mutex> lock(mtx);
        auto& customSky = customSkys[skyType];
        customSky.loadingRequested = false;
        customSky.loadedImage = false;
    }

    /**
     * @brief 全てのカスタムスカイの読み込みを開始
     */
    inline void LoadAllCustomSkys()
    {
        LoadCustomSkyAsync(SkyType::Day);
        LoadCustomSkyAsync(SkyType::Night);
        LoadCustomSkyAsync(SkyType::Dusk);
        LoadCustomSkyAsync(SkyType::Rain);
        LoadCustomSkyAsync(SkyType::End);
    }

    inline void Main() override
    {
        if (IsEnable() && !hasStartedLoading) {
            LoadAllCustomSkys();
            hasStartedLoading = true;
        }
    }

    inline void LevelRenderer_renderSky_Hook_BeginCall() override
    {
        {
            std::lock_guard<std::mutex> lock(texturesToDeleteMtx);
            if (!texturesToDelete.empty()) {
                mc::Minecraft* minecraft = mc::Minecraft::GetInstance();
                if (minecraft && minecraft->textures) {
                    for (int texId : texturesToDelete) {
                        minecraft->textures->releaseTexture(texId);
                    }
                }
                texturesToDelete.clear();
            }
        }

        if (!IsEnable()) return;

        mc::Minecraft* minecraft = mc::Minecraft::GetInstance();
        if (!minecraft) return;

        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me) return;

        mc::Level* level = me->level;
        if (!level) return;
        
        mc::Dimension *dimension = level->getDimension();
        if (!dimension) return;

        mc::GlStateManager::disableCull();
        mc::GlStateManager::disableLighting();
        mc::GlStateManager::disableDepthTest();
        mc::GlStateManager::disableTexture();

        mc::GlStateManager::pushMatrix();

        mc::BufferBuilder* builder = mc::Tesselator::getInstance()->getBuilder();
        mc::Textures* textures = mc::Minecraft::GetInstance()->textures;

        mc::GlStateManager::translatef(-200.0f, -200.0f, -200.0f);
        mc::GlStateManager::scalef(400.0f, 400.0f, 400.0f);

        // Animation
        mc::GlStateManager::translatef(0.5f, 0.5f, 0.5f);
        mc::GlStateManager::rotatef(rotate, 0.0f, 1.0f, 0.0f);
        mc::GlStateManager::translatef(-0.5f, -0.5f, -0.5f);

        bool isRaining = level->isRaining();
        float timeOfDay = level->getTimeOfDay(1.0f);
        
        if (opend->getToggleModule().count("TimeChanger"))
        {
            auto timeChangerModule = static_cast<MCTimeChanger*>(opend->getToggleModule().at("TimeChanger"));
            if (timeChangerModule->IsEnable())
                timeOfDay = timeChangerModule->Level_getTimeOfDay(level, 1.0f);
        }
        if (opend->getToggleModule().count("WeatherChanger"))
        {
            auto weatherChangerModule = static_cast<MCWeatherChanger*>(opend->getToggleModule().at("WeatherChanger"));
            if (weatherChangerModule->IsEnable())
            {
                float rainLevel = weatherChangerModule->Level_getRainLevel(level, 1.0f);
                float thunderLevel = weatherChangerModule->Level_getThunderLevel(level, 1.0f);
                isRaining = rainLevel != 0.0f || thunderLevel != 0.0f;
            }
        }

        SkyType skyType = SkyType::Day;

        if (dimension->invoke_getType() == mc::DimensionType::getById(1)) {
            skyType = SkyType::End;
        } else if (isRaining) {
            skyType = SkyType::Rain;
        } else if ((timeOfDay >= 0.2f && timeOfDay < 0.3f) || (timeOfDay >= 0.74f && timeOfDay < 0.78f)) {
            skyType = SkyType::Dusk; // 夕方
        } else if ((timeOfDay >= 0.30f && timeOfDay < 0.74f)) {
            skyType = SkyType::Night; // 夜
        } else {
            skyType = SkyType::Day; // 朝〜昼
        }

        float rotationIncrement = (rotateClockwise ? rotateSpeed : -rotateSpeed) * 0.1f;
        rotate += rotationIncrement;
        if (rotate > 360.0f) rotate -= 360.0f;
        if (rotate < 0.0f) rotate += 360.0f;

        int textureIndex = 0;

        for (auto vertex : vertexList) {
            std::lock_guard<std::mutex> lock(mtx);
            
            auto& customSky = customSkys[skyType];
            
            // 画像が読み込まれているがテクスチャが未生成の場合、テクスチャを生成
            if (customSky.loadedImage && customSky.empty) {
                bool allTexturesCreated = true;
                
                for (int i = 0; i < 6; i++) {
                    if (customSky.images[i]) {
                        int textureId = mc::GlStateManager::genTexture();
                        customSky.texIds[i] = textureId;
                        
                        mc::Minecraft::GetInstance()->textures->loadTexture(
                            customSky.images[i],
                            textureId
                        );
                        
                        // BufferedImageは不要になったので解放
                        mc::BufferedImage::Dtor(customSky.images[i], true);
                        customSky.images[i] = nullptr;
                    } else {
                        allTexturesCreated = false;
                    }
                }
                
                if (allTexturesCreated) {
                    customSky.empty = false;
                }
                customSky.loadedImage = false;
            }

            // レンダリング処理
            builder->begin(mc::BufferBuilder::DrawMode::QUADS_STRIP);

            if (!customSky.empty && customSky.texIds[textureIndex] != 0) {
                textures->bind(customSky.texIds[textureIndex]);
            }
            
            builder->vertexUV(vertex[0][0], vertex[0][1], vertex[0][2], vertex[0][3], vertex[0][4]);
            builder->vertexUV(vertex[1][0], vertex[1][1], vertex[1][2], vertex[1][3], vertex[1][4]);
            builder->vertexUV(vertex[2][0], vertex[2][1], vertex[2][2], vertex[2][3], vertex[2][4]);
            builder->vertexUV(vertex[3][0], vertex[3][1], vertex[3][2], vertex[3][3], vertex[3][4]);
            builder->end();
            textureIndex++;
        }

        mc::GlStateManager::popMatrix();

        mc::GlStateManager::enableTexture();
        mc::GlStateManager::enableDepthTest();
        mc::GlStateManager::enableLighting();
        mc::GlStateManager::enableCull();
    }

    inline bool LevelRenderer_renderSky_Hook_SkipReal() override
    {
        return IsEnable();
    }
};
