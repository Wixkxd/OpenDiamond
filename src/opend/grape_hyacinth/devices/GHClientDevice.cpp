#include "GHClientDevice.h"

void GHClientDevice::addDevice(GHDevice *ghDevice)
{
    for (auto i : ghDevices)
    {
        if (ghDevice == i)
            return;
    }
    ghDevices.emplace_back(ghDevice);
}

void GHClientDevice::initDevice()
{
    for (auto i : ghDevices)
    {
        i->initDevice();
    }
}

void GHClientDevice::deinitDevice()
{
    for (auto i : ghDevices)
    {
        i->deinitDevice();
    }
}