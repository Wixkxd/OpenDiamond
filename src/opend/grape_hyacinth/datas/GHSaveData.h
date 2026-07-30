#pragma once

#include <string>
#include <utility>

#include "../devices/GHStorageSaveDevice.h"

class GHSaveDataBase
{
    void *saveData;
    size_t saveDataSize;
    size_t maxSize;
    std::string id;
    bool isEmpty;
    GHSaveDataBase *parent;
    GHStorageSaveDevice *storageSaveDevice;

public:
    GHSaveDataBase(GHStorageSaveDevice *storageSaveDevice, std::string id, void *initData, size_t maxSize, GHSaveDataBase *parent = nullptr);
    GHSaveDataBase() = default;
    GHSaveDataBase(const GHSaveDataBase &other);
    GHSaveDataBase &operator=(const GHSaveDataBase &other);
    ~GHSaveDataBase();

    bool empty();
    const std::string &getId();
    void *getData();
    void setData(void *data, size_t size);
    void save();
    void saveAsync();
};

template<typename T>
class GHSaveData : public GHSaveDataBase
{
public:
    GHSaveData(GHStorageSaveDevice *storageSaveDevice, std::string id, T data, GHSaveDataBase *parent = nullptr)
        : GHSaveDataBase(storageSaveDevice, id, (void *) &data, sizeof(T), parent)
    {
    }

    GHSaveData() = default;

    void operator=(T data)
    {
        setData((void *) &data, sizeof(T));
    }

    T *operator&()
    {
        setData(nullptr, sizeof(T));
        return (T *) getData();
    }

    operator T()
    {
        return *(T *) getData();
    }
};

class GHSaveDataBinary : public GHSaveDataBase
{
public:
    GHSaveDataBinary(GHStorageSaveDevice *storageSaveDevice, std::string id, std::pair<void *, size_t> data_size, GHSaveDataBase *parent = nullptr);
    void operator=(std::pair<void *, size_t> data_size);
    operator void *();
};

template<typename T>
class GHSaveDataString : public GHSaveDataBase
{
    size_t data_size;

public:
    GHSaveDataString(GHStorageSaveDevice *storageSaveDevice, std::string id, std::pair<const T *, size_t> data_size, GHSaveDataBase *parent = nullptr)
        : GHSaveDataBase(storageSaveDevice, id, (void *) data_size.first, data_size.second * sizeof(T), parent)
    {
        this->data_size = data_size.second * sizeof(T);
    }

    void operator=(const T *data)
    {
        size_t size = 0;
        for (; data[size]; size += sizeof(T))
            ;
        setData((void *) data, size + 1);
    }

    void operator=(std::basic_string<T> data)
    {
        setData((void *) data.c_str(), data.size() + 1);
    }

    T *operator&()
    {
        setData(nullptr, data_size);
        return (T *) getData();
    }

    operator T *()
    {
        return (T *) getData();
    }

    operator std::basic_string<T>()
    {
        return std::basic_string<T>((const T *) getData());
    }
};