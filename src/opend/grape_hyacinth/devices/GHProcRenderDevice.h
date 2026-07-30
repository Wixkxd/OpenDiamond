#pragma once

#include <functional>

#include "../devices/GHDevice.h"

class GHProcRenderDevice : public GHDevice
{
public:
    virtual void registerProcRenderFunc(std::function<void()> renderFunc) = 0;
    virtual void unregisterProcRenderFunc(std::function<void()> renderFunc) = 0;
};