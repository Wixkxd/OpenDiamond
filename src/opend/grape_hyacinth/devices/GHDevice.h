#pragma once

class GHDevice
{
public:
    virtual void initDevice() = 0;
    virtual void deinitDevice() = 0;
};