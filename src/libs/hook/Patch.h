#pragma once

#include <cstdlib>

#define BRANCH_MAX_DISTANCE_POSITIVE 0x1FFFFFCU
#define BRANCH_MAX_DISTANCE_NEGATIVE (-0x2000000U)

#define INSTRUCTION_BRANCH 0x48000000
#define INSTRUCTION_BRANCH_OFFSET_BIT 0x3FFFFFC

namespace hook
{

    class Patch
    {
    public:
        static Patch *getInstance();
        static void destroyInstance();
        static void *replaceFunction(void *original_func, void *my_func, int target_register = 12);
        static void injectInstruction(void *dest, void *instruction, std::size_t instr_size);
        static void init();

    private:
        static Patch *instance;
        static char executable_buffer[sizeof(int) * 1024];
        static char *executable_buffer_begin;
    };

}