#include "DataProvider.h"

namespace hook
{

    DataProvider *DataProvider::instance = NULL;

    void *DataProvider::allocateExecutable(size_t size)
    {
        int ret = current_executable_space;
        current_executable_space += size;
        return (void *) ret;
    }

    void *DataProvider::allocateData(size_t size)
    {
        return ((void *(*) (unsigned int) ) 0x0382AACC)((unsigned int) size);
    }

    DataProvider *DataProvider::getInstance()
    {
        if (!DataProvider::instance)
        {
            DataProvider::instance = new DataProvider();
        }
        return DataProvider::instance;
    }

    void DataProvider::destroyInstance()
    {
        if (DataProvider::instance)
        {
            delete DataProvider::instance;
            DataProvider::instance = NULL;
        }
    }

    void DataProvider::init()
    {
        DataProvider::instance = new DataProvider();
    }

}