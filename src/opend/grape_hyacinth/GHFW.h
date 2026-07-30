#pragma once

#include <functional>
#include <string>

#include <utils/logger.h>

#include "GHClientBase.h"
#include "datas/GHResourceData.h"
#include "datas/GHTextureData.h"
#include "devices/GHClientDevice.h"
#include "devices/GHClientExitDevice.h"
#include "devices/GHFileSystemDevice.h"
#include "devices/GHInputDevice.h"
#include "devices/GHProcRenderDevice.h"
#include "devices/GHResourceDataDevice.h"
#include "devices/GHStorageSaveDevice.h"
#include "devices/GHTextureDataDevice.h"

class GHFW
{
    GHClientBase *clientBase = nullptr;
    GHClientDevice *clientDevice = nullptr;

public:
    GHFW(GHClientDevice *clientDevice);
    ~GHFW();
    void clientExit();
    void registerProcRenderFunc(std::function<void()> renderFunc);
    void unregisterProcRenderFunc(std::function<void()> renderFunc);
    GHFileSystemDevice *getFileSystemDevice();
    GHResourceDataDevice *getGHResourceDataDevice();
    GHStorageSaveDevice *getGHStorageSaveDevice();
    GHResourceData *createResourceData(const char *path, std::function<void(GHResourceData *)> callbackFunc);
    GHResourceData *createResourceData(const char *path);
    GHTextureDataDevice *getGHTextureDataDevice();
    GHTextureData *createTextureData(void *image, unsigned int imageSize, unsigned int format, unsigned int clampMode);
    GHTextureData *createTextureData(void *surface);
    GHTextureData *createTextureData(void *image, unsigned int imageSize);
    GHTextureData *createTextureData(void *rgbaUnormRawImage, unsigned int width, unsigned int height);
    unsigned int getPress();
    void loadClient(GHClientBase *clientBase);
    void loadDevice(GHClientDevice *clientDevice);
    void uiInit();
    void update();
    void draw();
};