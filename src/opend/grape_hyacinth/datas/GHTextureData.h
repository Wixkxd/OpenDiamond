#pragma once

class GHFW;
class GHTextureDataDevice;

class GHTextureData
{
    void *textureData = nullptr;
    GHTextureDataDevice *device = nullptr;

    void init(void *image, unsigned int imageSize, unsigned int format, unsigned int clampMode);
    void init(void *surface);
    void init(void *image, unsigned int imageSize);
    void init(void *rgbaUnormRawImage, unsigned int width, unsigned int height);

public:
    GHTextureData(GHTextureDataDevice *device, void *image, unsigned int imageSize, unsigned int format, unsigned int clampMode);
    GHTextureData(GHTextureDataDevice *device, void *surface);
    GHTextureData(GHTextureDataDevice *device, void *image, unsigned int imageSize);
    GHTextureData(GHTextureDataDevice *device, void *rgbaUnormRawImage, unsigned int width, unsigned int height);
    ~GHTextureData();
    void convertJpg(std::vector<char> &jpgBuffer, int quality = 50);
    void convertPng(std::vector<char> &pngBuffer);
    bool empty();
    unsigned int getWidth();
    unsigned int getHeight();
    unsigned int getPitch();
    unsigned int getFormat();
    unsigned int getImageSize();
    void *getImage();
    unsigned int getAlignment();
    void *getTextureData();
    void setTextureData(void *textureData);
};