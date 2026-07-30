#pragma once
#include <array>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCHDItems : public OpenDToggleModule
{
private:
    enum eResolution
    {
        eResolution_32,
        eResolution_64,
        eResolution_128
    };

    struct TextureMetrics
    {
        int gridSize;
        float onePixel;
        float itemsWidth, itemsHeight;
        float glintWidth, glintHeight;
        float itemsUScale, itemsVScale;
        float itemsUOffset, itemsVOffset;
        float glintUScale, glintVScale;
        float glintUOffset, glintVOffset;
        float minZOffset;

        TextureMetrics(int resolution, bool adjustThickness)
        {
            this->gridSize = resolution;
            this->onePixel = 1.0f / this->gridSize;

            this->itemsWidth  = this->gridSize * 16.0f;
            this->itemsHeight = this->gridSize * 17.0f;
            this->glintWidth  = this->gridSize * 1.0f;
            this->glintHeight = this->gridSize * 1.0f;

            this->itemsUScale   = 1.0f / this->itemsWidth;
            this->itemsVScale   = 1.0f / this->itemsHeight;
            this->itemsUOffset  = 1.0f / (this->itemsWidth  * 2);
            this->itemsVOffset  = 1.0f / (this->itemsHeight * 2);

            this->glintUScale   = 1.0f / this->glintWidth;
            this->glintVScale   = 1.0f / this->glintHeight;
            this->glintUOffset  = 1.0f / (this->glintWidth  * 2);
            this->glintVOffset  = 1.0f / (this->glintHeight * 2);

            this->minZOffset = adjustThickness ? (this->gridSize / 16.0f) : 1.0f;
        }
    };

    struct ListID
    {
        int32_t customList = -1;
        int32_t defaultList = -1;
        int32_t &currentList;

        ListID(int32_t &list);

        void NewList();
        void EndList();
        void ReleaseList();
        void Apply(bool enabled);
    };

    ListID itemList, glintList;

    eResolution resolution = eResolution_32;
    bool adjustThickness = true;
    bool enableGlint = true;
    
    int GetGridSize() const;

    void ReleaseList();
    void UpdateList();
    void ApplyList(bool enabled);

    void RenderItemBoxes();
    void RenderGlintBoxes();

public:
    MCHDItems(OpenD *opend);

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;

    void Main() override;
};
