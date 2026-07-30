#pragma once

#include <functional>

#include "../datas/GHResourceData.h"
#include "../devices/GHDevice.h"

class GHResourceDataDevice : public GHDevice
{
public:
    virtual bool empty(GHResourceData *ghResourceData) = 0;
    virtual void *getBuffer(GHResourceData *ghResourceData) = 0;
    virtual std::string getPath(GHResourceData *ghResourceData) = 0;
    virtual unsigned int getSize(GHResourceData *ghResourceData) = 0;
    virtual void init(GHResourceData *ghResourceData) = 0;
    virtual bool isLoading(GHResourceData *ghResourceData) = 0;
    virtual void deinit(GHResourceData *ghResourceData) = 0;
    virtual void open(GHResourceData *ghResourceData, const char *path) = 0;
    virtual void openAsync(GHResourceData *ghResourceData, const char *path, std::function<void(GHResourceData *)> callbackFunc) = 0;
    virtual void close(GHResourceData *ghResourceData) = 0;
};