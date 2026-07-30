#pragma once

#include <string>
#include <vector>

#include "opend/grape_hyacinth/devices/GHFileSystemDevice.h"

class FileSystem : public GHFileSystemDevice
{
public:
    std::vector<std::string> directory_iterator(const char *path) override;

    void initDevice() override;
    void deinitDevice() override;
};