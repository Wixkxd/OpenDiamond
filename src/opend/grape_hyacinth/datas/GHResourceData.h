#pragma once

#include <functional>
#include <string>

class GHFW;
class GHResourceDataDevice;

class GHResourceData
{
    void *resourceData = nullptr;
    GHResourceDataDevice *device = nullptr;

    void init(const char *path, std::function<void(GHResourceData *)> callbackFunc);
    void init(const char *path);

public:
    GHResourceData(GHResourceDataDevice *device, const char *path, std::function<void(GHResourceData *)> callbackFunc);
    GHResourceData(GHResourceDataDevice *device, const char *path);
    ~GHResourceData();
    bool empty();
    void *getBuffer();
    std::string getPath();
    void *getResourceData();
    unsigned int getSize();
    bool isLoading();
    void setResourceData(void *resourceData);
};