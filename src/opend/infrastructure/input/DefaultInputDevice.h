#pragma once

#include <opend/grape_hyacinth/devices/GHInputDevice.h>

class DefaultInputDevice : public GHInputDevice
{
public:
    unsigned int getPress() override;
    float getTouchPosX() override;
    float getTouchPosY() override;

    void initDevice() override;
    void deinitDevice() override;
};