#pragma once

#include "opend/grape_hyacinth/devices/GHClientExitDevice.h"

class ClientExitSystemCall : public GHClientExitDevice
{
public:
    void clientExit() override;

    void initDevice() override;
    void deinitDevice() override;
};