#pragma once

#include <string>
#include <tuple>
#include <utility>

#include "GHSaveData.h"

class GHStorageSaveDevice;

class GHSaveDataFactory
{
    GHStorageSaveDevice *storageSaveDevice;

protected:
    GHSaveDataFactory(GHStorageSaveDevice *storageSaveDevice);
    ~GHSaveDataFactory();

    template<typename T>
    GHSaveData<T> csave(const char *id, const T &data)
    {
        return GHSaveData<T>(storageSaveDevice, id, data);
    }

    template<typename T>
    GHSaveData<T> csave(const char *id, const T &data, GHSaveDataBase *parent)
    {
        return GHSaveData<T>(storageSaveDevice, id, data, parent);
    }

    GHSaveDataBinary csave(const char *id, void *data, size_t size);
    GHSaveDataBinary csave(const char *id, void *data, size_t size, GHSaveDataBase *parent);

    template<typename T>
    GHSaveDataString<T> csave_str(const char *id, const T *data, size_t size)
    {
        return GHSaveDataString<T>(storageSaveDevice, id, {data, size});
    }

    template<typename T>
    GHSaveDataString<T> csave_str(const char *id, const T *data, size_t size, GHSaveDataBase *parent)
    {
        return GHSaveDataString<T>(storageSaveDevice, id, {data, size}, parent);
    }
};