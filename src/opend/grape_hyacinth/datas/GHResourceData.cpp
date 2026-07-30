#include "GHResourceData.h"

#include "../GHFW.h"

GHResourceData::GHResourceData(GHResourceDataDevice *device, const char *path, std::function<void(GHResourceData *)> callbackFunc)
{
    this->device = device;
    init(path, callbackFunc);
}

GHResourceData::GHResourceData(GHResourceDataDevice *device, const char *path)
{
    this->device = device;
    init(path);
}

GHResourceData::~GHResourceData()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHResourceData could not be freed because GHResourceData::device was nullptr.");
        return;
    }
    device->deinit(this);
}

bool GHResourceData::empty()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHResourceData::empty could not return a result because GHResourceData::device was nullptr.");
        return true;
    }
    return device->empty(this);
}

void *GHResourceData::getBuffer()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHResourceData::getBuffer could not return a result because GHResourceData::device was nullptr.");
        return nullptr;
    }
    return device->getBuffer(this);
}

std::string GHResourceData::getPath()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHResourceData::getPath could not return a result because GHResourceData::device was nullptr.");
        return std::string();
    }
    return device->getPath(this);
}

void *GHResourceData::getResourceData()
{
    return this->resourceData;
}

unsigned int GHResourceData::getSize()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHResourceData::getSize could not return a result because GHResourceData::device was nullptr.");
        return true;
    }
    return device->getSize(this);
}

bool GHResourceData::isLoading()
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHResourceData::isLoading could not return a result because GHResourceData::device was nullptr.");
        return true;
    }
    return device->isLoading(this);
}

void GHResourceData::setResourceData(void *resourceData)
{
    this->resourceData = resourceData;
}

void GHResourceData::init(const char *path, std::function<void(GHResourceData *)> callbackFunc)
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHResourceData::init could not be initialized because GHResourceData::device was nullptr.");
        return;
    }
    device->init(this);
    device->openAsync(this, path, callbackFunc);
}

void GHResourceData::init(const char *path)
{
    if (!device)
    {
        DEBUG_FUNCTION_LINE("[Error] GHResourceData::init could not be initialized because GHResourceData::device was nullptr.");
        return;
    }
    device->init(this);
    device->open(this, path);
}