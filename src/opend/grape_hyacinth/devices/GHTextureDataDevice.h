#pragma once

#include <functional>

#include "../datas/GHTextureData.h"
#include "../devices/GHDevice.h"

class GHTextureDataDevice : public GHDevice
{
public:
    virtual bool empty(GHTextureData *ghTextureData) = 0;
    virtual void convertJpg(GHTextureData *ghTextureData, std::vector<char> &jpgBuffer, int quality) = 0;
    virtual void convertPng(GHTextureData *ghTextureData, std::vector<char> &pngBuffer) = 0;
    virtual unsigned int getWidth(GHTextureData *ghTextureData) = 0;
    virtual unsigned int getHeight(GHTextureData *ghTextureData) = 0;
    virtual unsigned int getPitch(GHTextureData *ghTextureData) = 0;
    virtual unsigned int getFormat(GHTextureData *ghTextureData) = 0;
    virtual unsigned int getImageSize(GHTextureData *ghTextureData) = 0;
    virtual void *getImage(GHTextureData *ghTextureData) = 0;
    virtual unsigned int getAlignment(GHTextureData *ghTextureData) = 0;
    virtual void init(GHTextureData *ghTextureData, void *image, unsigned int imageSize, unsigned int format, unsigned int clampMode) = 0;
    virtual void init(GHTextureData *ghTextureData, void *surface) = 0;
    virtual void init(GHTextureData *ghTextureData, void *image, unsigned int imageSize) = 0;
    virtual void init(GHTextureData *ghTextureData, void *rgbaUnormRawImage, unsigned int width, unsigned int height) = 0;
    virtual void deinit(GHTextureData *ghTextureData) = 0;
};