#pragma once

#include <mutex>
#include <string>
#include <tuple>
#include <vector>

#include <coreinit/cache.h>

#include <opend/grape_hyacinth/devices/GHResourceDataDevice.h>
#include <utils/CThread.h>

#include "ResourceData.h"

class ResourceDataDevice : public GHResourceDataDevice
{
    std::vector<std::pair<GHResourceData *, CThread *>> workers;
    std::mutex workersMutex;

    static void openAsyncThreadFunc(CThread *cThread, void *arg);

public:
    bool empty(GHResourceData *ghResourceData) override;
    void *getBuffer(GHResourceData *ghResourceData) override;
    std::string getPath(GHResourceData *ghResourceData) override;
    unsigned int getSize(GHResourceData *ghResourceData) override;
    void init(GHResourceData *ghResourceData) override;
    bool isLoading(GHResourceData *ghResourceData) override;
    void deinit(GHResourceData *ghResourceData) override;
    void open(GHResourceData *ghResourceData, const char *path) override;
    void openAsync(GHResourceData *ghResourceData, const char *path, std::function<void(GHResourceData *)> callbackFunc) override;
    void close(GHResourceData *ghResourceData) override;

    void initDevice() override;
    void deinitDevice() override;
};
