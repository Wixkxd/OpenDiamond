#include "GHFW.h"

GHFW::GHFW(GHClientDevice *clientDevice)
{
    if (clientDevice)
    {
        if (this->clientDevice)
        {
            this->clientDevice->deinitDevice();
        }
        this->clientDevice = clientDevice;
        this->clientDevice->initDevice();
    }
}

GHFW::~GHFW()
{
    if (clientBase)
        delete clientBase;
    if (clientDevice)
        delete clientDevice;
}

void GHFW::clientExit()
{
    if (!clientDevice)
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::clientExit function exited because GHFW::loadDevice was not executed.");
        return;
    }
    if (!clientDevice->getGHClientExitDevice())
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::clientExit function terminated because GHClientExitDevice does not exist.");
        return;
    }
    clientDevice->getGHClientExitDevice()->clientExit();
}

void GHFW::registerProcRenderFunc(std::function<void()> renderFunc)
{
    if (!clientDevice)
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::registerProcRenderFunc function exited because GHFW::loadDevice was not executed.");
        return;
    }
    if (!clientDevice->getGHProcRenderDevice())
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::registerProcRenderFunc function terminated because GHProcRenderDevice does not exist.");
        return;
    }
    clientDevice->getGHProcRenderDevice()->registerProcRenderFunc(renderFunc);
}

void GHFW::unregisterProcRenderFunc(std::function<void()> renderFunc)
{
    if (!clientDevice)
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::unregisterProcRenderFunc function exited because GHFW::loadDevice was not executed.");
        return;
    }
    if (!clientDevice->getGHProcRenderDevice())
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::unregisterProcRenderFunc function terminated because GHProcRenderDevice does not exist.");
        return;
    }
    clientDevice->getGHProcRenderDevice()->unregisterProcRenderFunc(renderFunc);
}

GHFileSystemDevice *GHFW::getFileSystemDevice()
{
    if (!clientDevice)
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::getGHFileSystemDevice function exited because GHFW::loadDevice was not executed.");
        return nullptr;
    }
    if (!clientDevice->getGHFileSystemDevice())
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::getGHFileSystemDevice function terminated because GHFileSystemDevice does not exist.");
        return nullptr;
    }
    return clientDevice->getGHFileSystemDevice();
}

GHResourceDataDevice *GHFW::getGHResourceDataDevice()
{
    if (!clientDevice)
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::getGHResourceDataDevice function exited because GHFW::loadDevice was not executed.");
        return nullptr;
    }
    if (!clientDevice->getGHResourceDataDevice())
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::getGHResourceDataDevice function terminated because GHResourceDataDevice does not exist.");
        return nullptr;
    }
    return clientDevice->getGHResourceDataDevice();
}

GHStorageSaveDevice *GHFW::getGHStorageSaveDevice()
{
    if (!clientDevice)
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::getGHStorageSaveDevice function exited because GHFW::loadDevice was not executed.");
        return nullptr;
    }
    if (!clientDevice->getGHStorageSaveDevice())
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::getGHStorageSaveDevice function terminated because GHStorageSaveDevice does not exist.");
        return nullptr;
    }
    return clientDevice->getGHStorageSaveDevice();
}

GHResourceData *GHFW::createResourceData(const char *path, std::function<void(GHResourceData *)> callbackFunc)
{
    if (!getGHResourceDataDevice())
        return nullptr;
    GHResourceData *ghResourceData = new GHResourceData(getGHResourceDataDevice(), path, callbackFunc);
    return ghResourceData;
}

GHResourceData *GHFW::createResourceData(const char *path)
{
    if (!getGHResourceDataDevice())
        return nullptr;
    GHResourceData *ghResourceData = new GHResourceData(getGHResourceDataDevice(), path);
    return ghResourceData;
}

GHTextureDataDevice *GHFW::getGHTextureDataDevice()
{
    if (!clientDevice)
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::getGHTextureDataDevice function exited because GHFW::loadDevice was not executed.");
        return nullptr;
    }
    if (!clientDevice->getGHTextureDataDevice())
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::getGHTextureDataDevice function terminated because GHTextureDataDevice does not exist.");
        return nullptr;
    }
    return clientDevice->getGHTextureDataDevice();
}

GHTextureData *GHFW::createTextureData(void *image, unsigned int imageSize, unsigned int format, unsigned int clampMode)
{
    if (!getGHTextureDataDevice())
        return nullptr;
    GHTextureData *ghTextureData = new GHTextureData(getGHTextureDataDevice(), image, imageSize, format, clampMode);
    if (ghTextureData->empty())
    {
        delete ghTextureData;
        ghTextureData = nullptr;
    }
    return ghTextureData;
}

GHTextureData *GHFW::createTextureData(void *surface)
{
    if (!getGHTextureDataDevice())
        return nullptr;
    GHTextureData *ghTextureData = new GHTextureData(getGHTextureDataDevice(), surface);
    if (ghTextureData->empty())
    {
        delete ghTextureData;
        ghTextureData = nullptr;
    }
    return ghTextureData;
}

GHTextureData *GHFW::createTextureData(void *image, unsigned int imageSize)
{
    if (!getGHTextureDataDevice())
        return nullptr;
    GHTextureData *ghTextureData = new GHTextureData(getGHTextureDataDevice(), image, imageSize);
    if (ghTextureData->empty())
    {
        delete ghTextureData;
        ghTextureData = nullptr;
    }
    return ghTextureData;
}

GHTextureData *GHFW::createTextureData(void *rgbaUnormRawImage, unsigned int width, unsigned int height)
{
    if (!getGHTextureDataDevice())
        return nullptr;
    GHTextureData *ghTextureData = new GHTextureData(getGHTextureDataDevice(), rgbaUnormRawImage, width, height);
    if (ghTextureData->empty())
    {
        delete ghTextureData;
        ghTextureData = nullptr;
    }
    return ghTextureData;
}

unsigned int GHFW::getPress()
{
    if (!clientDevice)
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::getPress function exited because GHFW::loadDevice was not executed.");
        return 0;
    }
    if (!clientDevice->getGHInputDevice())
    {
        DEBUG_FUNCTION_LINE("[Error] GHFW::getPress function terminated because getGHInputDevice does not exist.");
        return 0;
    }
    return clientDevice->getGHInputDevice()->getPress();
}

void GHFW::loadClient(GHClientBase *clientBase)
{
    this->clientBase = clientBase;
}

void GHFW::loadDevice(GHClientDevice *clientDevice)
{
    if (!clientDevice)
        return;
    if (this->clientDevice)
    {
        this->clientDevice->deinitDevice();
    }
    this->clientDevice = clientDevice;
    this->clientDevice->initDevice();
}

void GHFW::uiInit()
{
    clientBase->uiInit();
}

void GHFW::update()
{
    clientBase->update();
}

void GHFW::draw()
{
    clientBase->draw();
}