#pragma once

#include <opend/grape_hyacinth/devices/GHClientDevice.h>

#include "input/DefaultInputDevice.h"
#include "process/RenderProcess.h"
#include "resource/ResourceDataDevice.h"
#include "resource/TextureDataDevice.h"
#include "system/ClientExitSystemCall.h"
#include "system/FileSystem.h"
#include "system/StorageSaveSystem.h"

class OpenD_Device : public GHClientDevice
{
    ClientExitSystemCall clientExitSystemCall;
    FileSystem fileSystem;
    DefaultInputDevice defaultInputDevice;
    RenderProcess renderProcess;
    ResourceDataDevice resourceDataDevice;
    StorageSaveSystem storageSaveDevice;
    TextureDataDevice textureDataDevice;

public:
    OpenD_Device();
    GHClientExitDevice *getGHClientExitDevice() override;
    GHFileSystemDevice *getGHFileSystemDevice() override;
    GHInputDevice *getGHInputDevice() override;
    GHProcRenderDevice *getGHProcRenderDevice() override;
    GHResourceDataDevice *getGHResourceDataDevice() override;
    GHStorageSaveDevice *getGHStorageSaveDevice() override;
    GHTextureDataDevice *getGHTextureDataDevice() override;
};