#pragma once

#include <string>

#include "../devices/GHDevice.h"

class GHSaveDataBase;

class GHStorageSaveDevice : public GHDevice
{
public:
    virtual void setData(GHSaveDataBase *ghSaveData, void *&saveData, void *data, size_t size) = 0;
    virtual void save(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *data, size_t size) = 0;
    virtual void saveAsync(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *data, size_t size) = 0;
    virtual void init(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *&saveData, void *initData, size_t size, bool &isEmpty) = 0;
    virtual void initAsync(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *&saveData, void *initData, size_t size, bool &sEmpty) = 0;
    virtual void deinit(GHSaveDataBase *ghSaveData, void *data, bool &isEmpty) = 0;
};