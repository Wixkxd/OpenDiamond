#include "GHSaveDataFactory.h"

GHSaveDataFactory::GHSaveDataFactory(GHStorageSaveDevice *storageSaveDevice)
    : storageSaveDevice(storageSaveDevice)
{
}

GHSaveDataFactory::~GHSaveDataFactory()
{
}

GHSaveDataBinary GHSaveDataFactory::csave(const char *id, void *data, size_t size)
{
    return GHSaveDataBinary(storageSaveDevice, id, {data, size});
}

GHSaveDataBinary GHSaveDataFactory::csave(const char *id, void *data, size_t size, GHSaveDataBase *parent)
{
    return GHSaveDataBinary(storageSaveDevice, id, {data, size}, parent);
}