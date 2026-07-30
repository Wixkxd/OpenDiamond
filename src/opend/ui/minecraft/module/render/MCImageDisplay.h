#pragma once

#include <filesystem>
#include <vector>
#include <string>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDOverlayModule.h"
#include "../../../texture/OpenDTextureList.h"

class OpenD;

class MCImageDisplay : public OpenDOverlayModule
{
private:
    // UI設定
    float backgroundColor[4] = {0.0f, 0.0f, 0.0f, 0.8f};
    float rounding{5.0f};
    float scale{1.0f};
    
    // 画像データ
    OpenDTextureList textureList;
    std::vector<std::string> fileNames;
    int selectedImageIndex = -1;
    int imageCount = 0;
    
    // 表示設定
    GHTextureID currentTextureId = nullptr;
    int imageWidth = 0;
    int imageHeight = 0;
    GHVec2 displayPosition = {10.0f, 10.0f};
    bool showImage = false;

    inline int FindImageIndexByFileName(const std::string &fileName)
    {
        for (int i = 0; i < imageCount; i++)
            if (fileNames[i] == fileName)
                return i;
        return -1;
    }

    inline void SaveImageConfig()
    {
        InsertConfig(("background_color"), (int)uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
        InsertConfig(("rounding"), rounding);
        InsertConfig(("scale"), scale);
        InsertConfig(("display_position_x"), displayPosition.x);
        InsertConfig(("display_position_y"), displayPosition.y);
        InsertConfig(("show_image"), showImage);
        InsertConfig(("selected_image_index"), selectedImageIndex);
        InsertConfig(("selected_image_name"), selectedImageIndex >= 0 && selectedImageIndex < imageCount ? fileNames[selectedImageIndex] : std::string());
    }

public:
    inline MCImageDisplay(OpenD *opend)
        : OpenDOverlayModule(opend, ("ImageDisplay"), OPEN_D_MESSAGE_RENDER_IMAGE_DISPLAY, OPEN_D_TEXTURE_NULL),
          textureList(opend)
    {
        LoadImages();
    }

    inline void LoadImages()
    {
        currentTextureId = nullptr;
        showImage = false;
        imageWidth = 0;
        imageHeight = 0;
        textureList.clear();
        fileNames.clear();
        selectedImageIndex = -1;
        imageCount = 0;

        try
        {
            std::filesystem::directory_iterator dirIter(
                "OpenDiamond/images",
                std::filesystem::directory_options::skip_permission_denied);
            for (const auto &entry : dirIter)
            {
                if (!entry.is_regular_file())
                    continue;

                std::string extension = entry.path().extension().string();
                if (extension != ".png" && extension != ".jpg" && extension != ".jpeg" &&
                    extension != ".PNG" && extension != ".JPG" && extension != ".JPEG")
                    continue;

                std::string path = entry.path().string();
                textureList += {path.c_str(), imageCount};
                fileNames.emplace_back(entry.path().filename().string());
                imageCount++;
            }
        }
        catch (const std::filesystem::filesystem_error &e)
        {
            DEBUG_FUNCTION_LINE("MCImageDisplay: Error loading images from directory: %s", e.what());
        }

        DEBUG_FUNCTION_LINE("MCImageDisplay: Loaded %d images", imageCount);
    }

    inline bool RestoreSavedImage()
    {
        int restoredIndex = FindImageIndexByFileName(GetConfig(("selected_image_name"), std::string()));
        if (restoredIndex == -1)
            restoredIndex = GetConfig(("selected_image_index"), -1);
        if (restoredIndex >= 0 && restoredIndex < imageCount)
        {
            SelectImage(restoredIndex, false);
            return true;
        }

        selectedImageIndex = -1;
        currentTextureId = nullptr;
        showImage = false;
        return false;
    }

    inline void SelectImage(int index, bool saveConfig = true)
    {
        if (index < 0 || index >= imageCount) return;
        
        selectedImageIndex = index;
        auto tex = textureList.getData(index);
        if (tex)
        {
            imageWidth = tex->getWidth();
            imageHeight = tex->getHeight();
            currentTextureId = textureList.get(index);
            showImage = true;
            if (saveConfig)
                SaveImageConfig();
            DEBUG_FUNCTION_LINE("MCImageDisplay: Selected image %s (%dx%d)", 
                              fileNames[index].c_str(), imageWidth, imageHeight);
        }
    }

    inline void Main() override
    {
        if (!IsEnable()) 
        {
            showImage = false;
            return;
        }
        
        if (showImage && currentTextureId)
        {
            float scaledWidth = float(imageWidth) * scale;
            float scaledHeight = float(imageHeight) * scale;
            
            Overlay(("ImageDisplay"),
                [this, scaledWidth, scaledHeight]() {
                    GHUI::Image(currentTextureId, GHVec2{scaledWidth, scaledHeight});
                },
                GHVec2{scaledWidth, scaledHeight},
                GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3]),
                displayPosition, rounding);
        }
    }

    inline void ModuleConfigMenu() override
    {
        OpenDOverlayModule::ModuleConfigMenu();
        
        GHUI::TextUnformatted("Image Display Configuration");
        GHUI::Separator();
        
        if (GHUI::Button("Reload Images"))
        {
            LoadImages();
            RestoreSavedImage();
        }
        
        if (imageCount == 0)
        {
            GHUI::TextColored({1.0f, 0.5f, 0.5f, 1.0f}, "No images found in OpenDiamond/images/");
            GHUI::TextUnformatted("Supported formats: PNG, JPG, JPEG");
            return;
        }
        
        // 画像選択
        std::string previewText = selectedImageIndex >= 0 ? fileNames[selectedImageIndex] : "Select Image";
        if (GHUI::BeginCombo("Image", previewText.c_str()))
        {
            for (int i = 0; i < imageCount; i++)
            {
                bool isSelected = (selectedImageIndex == i);
                if (GHUI::Selectable(fileNames[i].c_str(), isSelected))
                {
                    SelectImage(i);
                }
                if (isSelected)
                    GHUI::SetItemDefaultFocus();
            }
            GHUI::EndCombo();
        }
        
        // プレビュー表示
        if (selectedImageIndex >= 0 && currentTextureId)
        {
            float previewScale = std::min(300.0f / imageWidth, 200.0f / imageHeight);
            previewScale = std::min(previewScale, 1.0f);
            
            GHUI::Image(currentTextureId, GHVec2{float(imageWidth) * previewScale, float(imageHeight) * previewScale});
            GHUI::Text("Size: %dx%d", imageWidth, imageHeight);
        }
        
        GHUI::Separator();
        
        // 表示設定
        GHUI::Checkbox("Show Image", &showImage);
        GHUI::SliderFloat("Scale", &scale, 0.1f, 3.0f);
        GHUI::SliderFloat2("Position", &displayPosition.x, 0.0f, 1000.0f);
        GHUI::ColorEdit4("Background Color", backgroundColor);
        GHUI::SliderFloat("Rounding", &rounding, 0.0f, 20.0f);
        
        // 設定保存
        SaveImageConfig();
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDOverlayModule::SyncConfig(config);
        LoadImages();
        
        auto iBackgroundColor = GetConfig(("background_color"), (int)uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
        GHVec4 v4backgroundColor = GHColor(iBackgroundColor);
        backgroundColor[0] = v4backgroundColor.x; backgroundColor[1] = v4backgroundColor.y;
        backgroundColor[2] = v4backgroundColor.z; backgroundColor[3] = v4backgroundColor.w;
        
        rounding = GetConfig(("rounding"), rounding);
        scale = GetConfig(("scale"), scale);
        displayPosition.x = GetConfig(("display_position_x"), displayPosition.x);
        displayPosition.y = GetConfig(("display_position_y"), displayPosition.y);
        bool savedShowImage = GetConfig(("show_image"), showImage);
        
        RestoreSavedImage();
        showImage = savedShowImage && currentTextureId;
    }
};
