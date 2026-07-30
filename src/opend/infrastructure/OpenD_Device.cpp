#include "OpenD_Device.h"

OpenD_Device::OpenD_Device()
{
    addDevice(&clientExitSystemCall);
    addDevice(&fileSystem);
    addDevice(&defaultInputDevice);
    addDevice(&renderProcess);
    addDevice(&resourceDataDevice);
    addDevice(&storageSaveDevice);
    addDevice(&textureDataDevice);
}

GHClientExitDevice *OpenD_Device::getGHClientExitDevice()
{
    return &clientExitSystemCall;
}

GHFileSystemDevice *OpenD_Device::getGHFileSystemDevice()
{
    return &fileSystem;
}

GHInputDevice *OpenD_Device::getGHInputDevice()
{
    return &defaultInputDevice;
}

GHProcRenderDevice *OpenD_Device::getGHProcRenderDevice()
{
    return &renderProcess;
}

GHResourceDataDevice *OpenD_Device::getGHResourceDataDevice()
{
    return &resourceDataDevice;
}

GHStorageSaveDevice *OpenD_Device::getGHStorageSaveDevice()
{
    return &storageSaveDevice;
}

GHTextureDataDevice *OpenD_Device::getGHTextureDataDevice()
{
    return &textureDataDevice;
}