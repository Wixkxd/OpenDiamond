#pragma once

#include <functional>
#include <gx2/enum.h>
#include <gx2/sampler.h>
#include <gx2/texture.h>

#include <opend/grape_hyacinth/devices/GHTextureDataDevice.h>

#include "TextureData.h"

class TextureDataDevice : public GHTextureDataDevice
{
    void releaseData(TextureData *textureData);

public:
    bool empty(GHTextureData *ghTextureData) override;
    void convertJpg(GHTextureData *ghTextureData, std::vector<char> &jpgBuffer, int quality) override;
    void convertPng(GHTextureData *ghTextureData, std::vector<char> &pngBuffer) override;
    unsigned int getWidth(GHTextureData *ghTextureData) override;
    unsigned int getHeight(GHTextureData *ghTextureData) override;
    unsigned int getPitch(GHTextureData *ghTextureData) override;
    unsigned int getFormat(GHTextureData *ghTextureData) override;
    unsigned int getImageSize(GHTextureData *ghTextureData) override;
    void *getImage(GHTextureData *ghTextureData) override;
    unsigned int getAlignment(GHTextureData *ghTextureData) override;
    void init(GHTextureData *ghTextureData, void *image, unsigned int imageSize, unsigned int format, unsigned int clampMode) override;
    void init(GHTextureData *ghTextureData, void *surface) override;
    void init(GHTextureData *ghTextureData, void *image, unsigned int imageSize) override;
    void init(GHTextureData *ghTextureData, void *rgbaUnormRawImage, unsigned int width, unsigned int height) override;
    void deinit(GHTextureData *ghTextureData) override;

    void initDevice() override;
    void deinitDevice() override;
};