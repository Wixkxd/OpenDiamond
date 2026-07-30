#include "ResourceDataDevice.h"

#include <utils/logger.h>

bool ResourceDataDevice::empty(GHResourceData *ghResourceData)
{
    if (!ghResourceData)
        return true;
    if (!ResourceData::ghResourceDataToResourceData(ghResourceData))
        return true;
    return ResourceData::ghResourceDataToResourceData(ghResourceData)->isEmpty;
}

void *ResourceDataDevice::getBuffer(GHResourceData *ghResourceData)
{
    if (!ghResourceData)
        return nullptr;
    if (!ResourceData::ghResourceDataToResourceData(ghResourceData))
        return nullptr;
    if (ResourceData::ghResourceDataToResourceData(ghResourceData)->isEmpty)
        return nullptr;
    return (void *) ResourceData::ghResourceDataToResourceData(ghResourceData)->resourceBuf.data();
}

std::string ResourceDataDevice::getPath(GHResourceData *ghResourceData)
{
    if (!ghResourceData)
        return std::string();
    if (!ResourceData::ghResourceDataToResourceData(ghResourceData))
        return std::string();
    return ResourceData::ghResourceDataToResourceData(ghResourceData)->path;
}

unsigned int ResourceDataDevice::getSize(GHResourceData *ghResourceData)
{
    if (!ghResourceData)
        return 0;
    if (!ResourceData::ghResourceDataToResourceData(ghResourceData))
        return 0;
    return ResourceData::ghResourceDataToResourceData(ghResourceData)->resourceBuf.size();
}

void ResourceDataDevice::init(GHResourceData *ghResourceData)
{
    if (!ghResourceData)
        return;
    ghResourceData->setResourceData((void *) (new ResourceData));
}

bool ResourceDataDevice::isLoading(GHResourceData *ghResourceData)
{
    if (!ghResourceData)
        return false;
    if (!ResourceData::ghResourceDataToResourceData(ghResourceData))
        return false;
    return ResourceData::ghResourceDataToResourceData(ghResourceData)->isLoading;
}

void ResourceDataDevice::deinit(GHResourceData *ghResourceData)
{
    if (!ghResourceData)
        return;
    ResourceData *resourceData = ResourceData::ghResourceDataToResourceData(ghResourceData);
    if (!resourceData)
        return;
    ResourceDataDevice::close(ghResourceData);
    delete resourceData;
    ghResourceData->setResourceData(nullptr);
}

void ResourceDataDevice::open(GHResourceData *ghResourceData, const char *path)
{
    if (!ghResourceData)
        return;
    ResourceData *resourceData = ResourceData::ghResourceDataToResourceData(ghResourceData);
    if (!resourceData || !path)
        return;
    std::ifstream resourceFile;
    resourceFile.open(path, std::ifstream::binary);
    if (!resourceFile.is_open())
    {
        return;
    }
    resourceData->isLoading = true;
    // ファイルの終端までデータを読み取り
    resourceFile.seekg(0, std::ios::end);
    std::streampos fileSize = resourceFile.tellg();
    resourceFile.seekg(0, std::ios::beg);
    // resourceDataのバッファをresizeしてファイルからデータを読み込む
    resourceData->resourceBuf.resize((int) (fileSize) + 1);
    resourceData->resourceBuf[resourceData->resourceBuf.size() - 1] = 0;
    resourceFile.read(resourceData->resourceBuf.data(), fileSize);
    resourceFile.close();
    // フラグを適切に設定
    resourceData->isLoading = false;
    resourceData->isEmpty = false;
}

void ResourceDataDevice::openAsyncThreadFunc(CThread *cThread, void *arg)
{
    auto args = (std::tuple<ResourceData *, const char *, std::function<void(GHResourceData *)>, GHResourceData *> *) (arg);
    ResourceData *resourceData = std::get<0>(*args);
    const char *path = std::get<1>(*args);
    std::function<void(GHResourceData *)> callbackFunc = std::get<2>(*args);
    GHResourceData *ghResourceData = std::get<3>(*args);
    DEBUG_FUNCTION_LINE("Start OpenAsync Worker");
    std::ifstream resourceFile(path, std::ifstream::binary);
    if (!resourceFile.is_open() || resourceFile.fail())
    {
        resourceFile.close();
        // フラグを適切に設定
        resourceData->isLoading = false;
        resourceData->isEmpty = true;
        // コールバック
        callbackFunc(ghResourceData);
        // 解放
        delete args;
        DEBUG_FUNCTION_LINE("End OpenAsync Worker");
        return;
    }
    resourceData->isLoading = true;
    // ファイルの終端までデータを読み取り
    resourceFile.seekg(0, std::ios::end);
    std::streampos fileSize = resourceFile.tellg();
    resourceFile.seekg(0, std::ios::beg);
    // resourceDataのバッファをresizeしてファイルからデータを読み込む
    resourceData->resourceBuf.resize(fileSize);
    resourceFile.read(resourceData->resourceBuf.data(), fileSize);
    resourceFile.close();
    // フラグを適切に設定
    resourceData->isLoading = false;
    resourceData->isEmpty = false;
    // コールバック
    callbackFunc(ghResourceData);
    // 解放
    delete args;
    DEBUG_FUNCTION_LINE("End OpenAsync Worker");
}

void ResourceDataDevice::openAsync(GHResourceData *ghResourceData, const char *path, std::function<void(GHResourceData *)> callbackFunc)
{
    DEBUG_FUNCTION_LINE("Start OpenAsync");
    if (!ghResourceData)
        return;
    ResourceData *resourceData = ResourceData::ghResourceDataToResourceData(ghResourceData);
    if (!resourceData || !path)
        return;

    auto argsData = new std::tuple<ResourceData *, const char *, std::function<void(GHResourceData *)>, GHResourceData *>;
    if (!argsData)
        return;
    *argsData = std::make_tuple(resourceData, path, callbackFunc, ghResourceData);

    auto args = (void *) (argsData);

    auto cThread = CThread::create(openAsyncThreadFunc, args, CThread::eAttributeNone, 31);
    OSMemoryBarrier();
    cThread->resumeThread();

    std::lock_guard<std::mutex> lock(workersMutex);
    workers.emplace_back(ghResourceData, cThread);

    DEBUG_FUNCTION_LINE("End OpenAsync");
}

void ResourceDataDevice::close(GHResourceData *ghResourceData)
{
    if (!ghResourceData)
        return;
    ResourceData *resourceData = ResourceData::ghResourceDataToResourceData(ghResourceData);
    if (!resourceData)
        return;

    std::lock_guard<std::mutex> lock(workersMutex);
    for (auto itr = workers.begin(); itr != workers.end(); itr++)
    {
        if (itr->first != ghResourceData)
            continue;
        delete itr->second;
        OSMemoryBarrier();
        workers.erase(itr);
        break;
    }
    resourceData->init();
}

void ResourceDataDevice::initDevice()
{
}

void ResourceDataDevice::deinitDevice()
{
    std::lock_guard<std::mutex> lock(workersMutex);
    for (auto &worker : workers)
    {
        delete worker.second;
        OSMemoryBarrier();
        delete ResourceData::ghResourceDataToResourceData(worker.first);
    }
    workers.clear();
}
