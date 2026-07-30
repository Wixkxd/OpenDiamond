/*#include "StorageSaveSystem.h"

#include <cstring>

#include <wups.h>

#include <utils/logger.h>

void StorageSaveSystem::setData(GHSaveDataBase *ghSaveData, void *&saveData, void *data, size_t size){
    if(saveData && !ghSaveData->empty()) free(saveData);
    saveData = malloc(size);
    if(!saveData) return;
    memcpy(saveData, data, size);
}

void StorageSaveSystem::save(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *data, size_t size)
{
    DEBUG_FUNCTION_LINE("StorageSaveSystem::save");
    wups_storage_item_t *parentItem = nullptr;
    if (parent && WUPS_GetSubItem(nullptr, parent->getId().c_str(), &parentItem) != WUPS_STORAGE_ERROR_SUCCESS);
    else
    {
        WUPSStorageError storageRes;
        storageRes = WUPS_StoreBinary(parentItem, ghSaveData->getId().c_str(), data, size);
        if (storageRes != WUPS_STORAGE_ERROR_SUCCESS)
        {
            DEBUG_FUNCTION_LINE("Failed to store binary %s (%d)", WUPS_GetStorageStatusStr(storageRes), storageRes);
            DEBUG_FUNCTION_LINE("%x, %x, %x", (int)ghSaveData->getId().c_str(), data, size);
        }
    }
    DEBUG_FUNCTION_LINE("StorageSaveSystem::save end");
}

void StorageSaveSystem::saveAsync(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *data, size_t size)
{

}

void StorageSaveSystem::init(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *&saveData, void *initData, size_t size, bool &isEmpty)
{
    DEBUG_FUNCTION_LINE("StorageSaveSystem::init");
    WUPSStorageError storageRes;
    saveData = malloc(size);
    if(!saveData) return;
    memset(saveData, 0, size);
    wups_storage_item_t *parentItem = nullptr;
    if (parent && WUPS_GetSubItem(nullptr, parent->getId().c_str(), &parentItem) != WUPS_STORAGE_ERROR_SUCCESS);
    else if ((storageRes = WUPS_GetBinary(parentItem, ghSaveData->getId().c_str(), saveData, size)) == WUPS_STORAGE_ERROR_NOT_FOUND)
    {
        memcpy(saveData, initData, size);
        isEmpty = true;
    }
    else if (storageRes != WUPS_STORAGE_ERROR_SUCCESS)
    {
        DEBUG_FUNCTION_LINE("Failed to get binary %s (%d)", WUPS_GetStorageStatusStr(storageRes), storageRes);
    }
    else isEmpty = false;
    DEBUG_FUNCTION_LINE("StorageSaveSystem::init end");
}

void StorageSaveSystem::initAsync(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *&saveData, void *initData, size_t size, bool &isEmpty)
{

}

void StorageSaveSystem::deinit(GHSaveDataBase *ghSaveData, void *data, bool &isEmpty)
{
    if(data && !isEmpty) free(data);
    isEmpty = true;
}

void StorageSaveSystem::initDevice(){

}

void StorageSaveSystem::deinitDevice(){

}
*/

#include "StorageSaveSystem.h"

#include <cstring>

//#include <wups.h>

#include <utils/logger.h>

void StorageSaveSystem::setData(GHSaveDataBase *ghSaveData, void *&saveData, void *data, size_t size)
{
    if (saveData && !ghSaveData->empty())
        free(saveData);
    saveData = malloc(size);
    if (!saveData)
        return;
    memcpy(saveData, data, size);
}

void StorageSaveSystem::save(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *data, size_t size)
{
    DEBUG_FUNCTION_LINE("StorageSaveSystem::save");
    //WUPSStorageError storageRes;
    //storageRes = WUPSStorageAPI_StoreBinary(nullptr, ghSaveData->getId().c_str(), data, size);
    //if (storageRes != WUPS_STORAGE_ERROR_SUCCESS)
    //{
    //    DEBUG_FUNCTION_LINE("Failed to store binary %s (%d)", WUPSStorageAPI_GetStatusStr(storageRes), storageRes);
    //    DEBUG_FUNCTION_LINE("%x, %x, %x", (int)ghSaveData->getId().c_str(), data, size);
    //}
    DEBUG_FUNCTION_LINE("StorageSaveSystem::save end");
}

void StorageSaveSystem::saveAsync(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *data, size_t size)
{
}

void StorageSaveSystem::init(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *&saveData, void *initData, size_t size, bool &isEmpty)
{
    DEBUG_FUNCTION_LINE("StorageSaveSystem::init");
    //WUPSStorageError storageRes;
    //saveData = malloc(size);
    //if(!saveData) return;
    //memset(saveData, 0, size);
    //if ((storageRes = WUPSStorageAPI_GetBinary(nullptr, ghSaveData->getId().c_str(), saveData, size, nullptr)) == WUPS_STORAGE_ERROR_NOT_FOUND)
    //{
    //    memcpy(saveData, initData, size);
    //    isEmpty = true;
    //}
    //else if (storageRes != WUPS_STORAGE_ERROR_SUCCESS) {
    //    DEBUG_FUNCTION_LINE("Failed to get binary %s (%d)", WUPSStorageAPI_GetStatusStr(storageRes), storageRes);
    //}
    //else isEmpty = false;
    DEBUG_FUNCTION_LINE("StorageSaveSystem::init end");
}

void StorageSaveSystem::initAsync(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *&saveData, void *initData, size_t size, bool &isEmpty)
{
}

void StorageSaveSystem::deinit(GHSaveDataBase *ghSaveData, void *data, bool &isEmpty)
{
    if (data && !isEmpty)
        free(data);
    isEmpty = true;
}

void StorageSaveSystem::initDevice()
{
}

void StorageSaveSystem::deinitDevice()
{
}
