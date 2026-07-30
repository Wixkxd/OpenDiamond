#pragma once

#include <opend/grape_hyacinth/datas/GHSaveData.h>
#include <opend/grape_hyacinth/devices/GHStorageSaveDevice.h>

class StorageSaveSystem : public GHStorageSaveDevice
{
    void setData(GHSaveDataBase *ghSaveData, void *&saveData, void *data, size_t size) override;
    void save(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *data, size_t size) override;
    void saveAsync(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *data, size_t size) override;
    void init(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *&saveData, void *initData, size_t size, bool &isEmpty) override;
    void initAsync(GHSaveDataBase *ghSaveData, GHSaveDataBase *parent, void *&saveData, void *initData, size_t size, bool &isEmpty) override;
    void deinit(GHSaveDataBase *ghSaveData, void *data, bool &isEmpty) override;

    void initDevice() override;
    void deinitDevice() override;
};