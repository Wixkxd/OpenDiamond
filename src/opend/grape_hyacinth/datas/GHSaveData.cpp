#include "GHSaveData.h"

GHSaveDataBase::GHSaveDataBase(GHStorageSaveDevice *storageSaveDevice, std::string id, void *initData, size_t maxSize, GHSaveDataBase *parent)
    : maxSize(maxSize), id(id), parent(parent), storageSaveDevice(storageSaveDevice)
{
    storageSaveDevice->init(this, parent, saveData, initData, maxSize, isEmpty);
}

GHSaveDataBase::GHSaveDataBase(const GHSaveDataBase &other)
{
    storageSaveDevice = other.storageSaveDevice;
    setData(other.saveData, other.saveDataSize);
    maxSize = other.maxSize;
    id = other.id;
    isEmpty = other.isEmpty;
    parent = other.parent;
    storageSaveDevice = other.storageSaveDevice;
}

GHSaveDataBase &GHSaveDataBase::operator=(const GHSaveDataBase &other)
{
    setData(other.saveData, other.saveDataSize);
    maxSize = other.maxSize;
    id = other.id;
    isEmpty = other.isEmpty;
    parent = other.parent;
    storageSaveDevice = other.storageSaveDevice;
    return *this;
}

GHSaveDataBase::~GHSaveDataBase()
{
    storageSaveDevice->deinit(this, saveData, isEmpty);
}

bool GHSaveDataBase::empty()
{
    return isEmpty;
}

const std::string &GHSaveDataBase::getId()
{
    return id;
}

void *GHSaveDataBase::getData()
{
    return saveData;
}

void GHSaveDataBase::setData(void *data, size_t size)
{
    if (data)
        storageSaveDevice->setData(this, saveData, data, size);
    saveDataSize = size;
    isEmpty = false;
}

void GHSaveDataBase::save()
{
    storageSaveDevice->save(this, parent, saveData, saveDataSize);
}

void GHSaveDataBase::saveAsync()
{
    storageSaveDevice->saveAsync(this, parent, saveData, saveDataSize);
}

GHSaveDataBinary::GHSaveDataBinary(GHStorageSaveDevice *storageSaveDevice, std::string id, std::pair<void *, size_t> data_size, GHSaveDataBase *parent)
    : GHSaveDataBase(storageSaveDevice, id, data_size.first, data_size.second, parent)
{
}

void GHSaveDataBinary::operator=(std::pair<void *, size_t> data_size)
{
    setData(data_size.first, data_size.second);
}

GHSaveDataBinary::operator void *()
{
    return (void *) getData();
}
