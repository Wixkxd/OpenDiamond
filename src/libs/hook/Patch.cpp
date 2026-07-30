#include "DataProvider.h"
#include "Patch.h"

#include <utils/kernel.hpp>
#include <utils/logger.h>

namespace hook
{

    Patch *Patch::instance = NULL;
    char Patch::executable_buffer[sizeof(int) * 1024];
    char *Patch::executable_buffer_begin = executable_buffer;

    Patch *Patch::getInstance()
    {
        if (!Patch::instance)
        {
            Patch::instance = new Patch();
        }
        return Patch::instance;
    }

    void Patch::destroyInstance()
    {
        if (Patch::instance)
        {
            delete Patch::instance;
            Patch::instance = nullptr;
        }
    }

    void *Patch::replaceFunction(void *original_func, void *my_func, int target_register)
    {
        DEBUG_FUNCTION_LINE("original_func addr %p my_func addr %p", original_func, my_func);

        if ((unsigned int) original_func % 4 != 0 || (unsigned int) my_func % 4 != 0)
        {
            return NULL;
        }

        unsigned int jump_length = (unsigned int) my_func - (unsigned int) original_func;

        if (jump_length > BRANCH_MAX_DISTANCE_POSITIVE || jump_length < BRANCH_MAX_DISTANCE_NEGATIVE)
        {
            unsigned int big_jump[] = {
                    target_register == 13 ? 0x3DA00000 | (((unsigned int) my_func >> 16) & 0xFFFF)   : 0x3D800000 | (((unsigned int) my_func >> 16) & 0xFFFF), // lis r12, my_func@h
                    target_register == 13 ? 0x61AD0000 | ((unsigned int) my_func & 0xFFFF)           : 0x618C0000 | ((unsigned int) my_func & 0xFFFF),         // ori r12, r12, my_func@l
                    target_register == 13 ? 0x7DA903A6U                                              : 0x7D8903A6U,                                             // mtctr r12
                    0x4E800420                                              // bctr
            };

            void *destination = DataProvider::getInstance()->allocateExecutable(sizeof(big_jump));
            kernel_memcpy_flush(destination, big_jump, sizeof(big_jump));

            jump_length = (unsigned int) destination - (unsigned int) original_func;
        }

        unsigned int real_func_buffer[2];
        void *real_func = DataProvider::getInstance()->allocateExecutable(sizeof(real_func_buffer));
        real_func_buffer[0] = *(unsigned int *) original_func;
        real_func_buffer[1] = INSTRUCTION_BRANCH | ((((unsigned int) original_func + 4) - ((unsigned int) real_func + 4)) & INSTRUCTION_BRANCH_OFFSET_BIT);
        kernel_memcpy_flush(real_func, real_func_buffer, sizeof(real_func_buffer));

        unsigned int instr_jump_to_my_func = INSTRUCTION_BRANCH | (jump_length & INSTRUCTION_BRANCH_OFFSET_BIT);
        kernel_write_value(original_func, instr_jump_to_my_func);

        DEBUG_FUNCTION_LINE("replace success");

        return real_func;
    }

    void Patch::injectInstruction(void *dest, void *instruction, std::size_t instr_size)
    {
        DEBUG_FUNCTION_LINE("dest addr %p instruction addr %p", dest, instruction);
        if ((unsigned int) dest % 4 != 0 || instr_size % 4 != 0)
        {
            return;
        }

        int inject_size = instr_size + sizeof(int) * 2;

        int *allocated_space = (int *) DataProvider::getInstance()->allocateExecutable(inject_size);
        int jump_length = (int) allocated_space - (int) dest;
        int jump_return_length = ((unsigned int) dest + sizeof(int)) - (((unsigned int) allocated_space + sizeof(unsigned int) + instr_size));
        unsigned int instr_jump_to_injected = INSTRUCTION_BRANCH | (jump_length & INSTRUCTION_BRANCH_OFFSET_BIT);
        unsigned int instr_return_to_original = INSTRUCTION_BRANCH | (jump_return_length & INSTRUCTION_BRANCH_OFFSET_BIT);
        unsigned int instr_real = *(int *) dest;

        //if((unsigned int)jump_length > BRANCH_MAX_DISTANCE_POSITIVE || (unsigned int)jump_length < BRANCH_MAX_DISTANCE_NEGATIVE){
        //    DEBUG_FUNCTION_LINE("(unsigned int)jump_length > BRANCH_MAX_DISTANCE_POSITIVE || (unsigned int)jump_length < BRANCH_MAX_DISTANCE_NEGATIVE");
        //    return;
        //}

        //if((unsigned int)jump_return_length > BRANCH_MAX_DISTANCE_POSITIVE || (unsigned int)jump_return_length < BRANCH_MAX_DISTANCE_NEGATIVE){
        //    DEBUG_FUNCTION_LINE("(unsigned int)jump_return_length > BRANCH_MAX_DISTANCE_POSITIVE || (unsigned int)jump_return_length < BRANCH_MAX_DISTANCE_NEGATIVE");
        //    return;
        //}

        kernel_write_value(allocated_space, instr_real);
        allocated_space++;
        kernel_memcpy_flush(allocated_space, instruction, instr_size);
        allocated_space += instr_size / sizeof(unsigned int);
        kernel_write_value(allocated_space, instr_return_to_original);

        kernel_write_value(dest, instr_jump_to_injected);
    }

    void Patch::init()
    {
        Patch::instance = new Patch();
    }

}