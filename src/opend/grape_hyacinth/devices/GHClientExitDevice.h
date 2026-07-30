#pragma once

#include "../devices/GHDevice.h"

class GHClientExitDevice : public GHDevice
{
public:
    virtual void clientExit() = 0;
};