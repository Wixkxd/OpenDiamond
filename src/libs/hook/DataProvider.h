#pragma once

#include <cstddef>

#define MINECRAFT_EXECUTABLE_SPACE_START (0x0384CC20 + 0x20000)
#define MINECRAFT_NEW_OPERATOR_FUNCITON 0x00000000

namespace hook
{

    class DataProvider
    {
    public:
        void *allocateExecutable(size_t size);
        void *allocateData(size_t size);
        static DataProvider *getInstance();
        static void destroyInstance();
        static void init();

    private:
        int current_executable_space = MINECRAFT_EXECUTABLE_SPACE_START;

        static DataProvider *instance;
    };

}