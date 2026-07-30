#include "GHResourceData.h"

#include "../GHFW.h"

GHTextureData::GHTextureData(GHTextureDataDevice *device, void *image, unsigned int imageSize, unsigned int format, unsigned int clampMode)
{
    this->device = device;
    init(image, imageSize, format, clampMode);
}

GHTextureData::GHTextureData(GHTextureDataDevice *device, void *surface)
{
    this->device = device;
    init(surface);
}

GHTextureData::GHTextureData(GHTextureDataDevice *device, void *image, unsigned int imageSize)
{
    this->device = device;
    init(image, imageSize);
}

GHTextureData::GHTextureData(GHTextureDataDevice *device, void *rgbaUnormRawImage, unsigned int width, unsigned int height)
{
    this->device = device;
    init(rgbaUnormRawImage, width, height);
}

GHTextureData::~GHTextureData()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::~GHTextureData could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return;
    }
    device->deinit(this);
}

void GHTextureData::convertJpg(std::vector<char> &jpgBuffer, int quality)
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::convertJpg could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return;
    }
    device->convertJpg(this, jpgBuffer, quality);
}

void GHTextureData::convertPng(std::vector<char> &pngBuffer)
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::convertPng could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return;
    }
    device->convertPng(this, pngBuffer);
}

bool GHTextureData::empty()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::empty could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return true;
    }
    return device->empty(this);
}

unsigned int GHTextureData::getWidth()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::getWidth could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return 0;
    }
    return device->getWidth(this);
}

unsigned int GHTextureData::getHeight()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::getHeight could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return 0;
    }
    return device->getHeight(this);
}

unsigned int GHTextureData::getPitch()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::getPitch could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return 0;
    }
    return device->getPitch(this);
}

unsigned int GHTextureData::getFormat()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::getFormat could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return 0;
    }
    return device->getFormat(this);
}

unsigned int GHTextureData::getImageSize()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::getImageSize could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return 0;
    }
    return device->getImageSize(this);
}

void *GHTextureData::getImage()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::getImage could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return nullptr;
    }
    return device->getImage(this);
}

unsigned int GHTextureData::getAlignment()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::getAlignment could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return 0;
    }
    return device->getAlignment(this);
}

void *GHTextureData::getTextureData()
{
    return textureData;
}

void GHTextureData::setTextureData(void *textureData)
{
    this->textureData = textureData;
}

void GHTextureData::init(void *image, unsigned int imageSize, unsigned int format, unsigned int clampMode)
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::init could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return;
    }
    device->init(this, image, imageSize, format, clampMode);
}

void GHTextureData::init(void *surface)
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::init could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return;
    }
    device->init(this, surface);
}

void GHTextureData::init(void *image, unsigned int imageSize)
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::init could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return;
    }
    device->init(this, image, imageSize);
}

void GHTextureData::init(void *rgbaUnormRawImage, unsigned int width, unsigned int height)
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHTextureData::init could not be initialized because nullptr was returned from the GHFW::getGHTextureDataDevice function.");
        return;
    }
    device->init(this, rgbaUnormRawImage, width, height);
}
