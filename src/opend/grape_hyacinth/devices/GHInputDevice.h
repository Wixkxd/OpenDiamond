#pragma once

#include "../devices/GHDevice.h"

class GHInputDevice : public GHDevice
{
public:
    virtual unsigned int getPress() = 0;
    virtual float getTouchPosX() = 0;
    virtual float getTouchPosY() = 0;
};