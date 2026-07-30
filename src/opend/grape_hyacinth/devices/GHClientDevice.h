#pragma once

#include <vector>

#include "GHDevice.h"

class GHClientDevice
{
    std::vector<GHDevice *> ghDevices;

protected:
    void addDevice(GHDevice *ghDevice);

public:
    virtual ~GHClientDevice() = default;
    virtual class GHClientExitDevice *getGHClientExitDevice() = 0;
    virtual class GHFileSystemDevice *getGHFileSystemDevice() = 0;
    virtual class GHInputDevice *getGHInputDevice() = 0;
    virtual class GHProcRenderDevice *getGHProcRenderDevice() = 0;
    virtual class GHResourceDataDevice *getGHResourceDataDevice() = 0;
    virtual class GHStorageSaveDevice *getGHStorageSaveDevice() = 0;
    virtual class GHTextureDataDevice *getGHTextureDataDevice() = 0;

    void initDevice();
    void deinitDevice();
};