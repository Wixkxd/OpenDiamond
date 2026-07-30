#pragma once

#include <string>
#include <vector>

#include "../devices/GHDevice.h"

class GHFileSystemDevice : public GHDevice
{
public:
    virtual std::vector<std::string> directory_iterator(const char *path) = 0;
};