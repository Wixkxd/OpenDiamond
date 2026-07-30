#pragma once

#include <utils/kernel.hpp>

#include "Patch.h"

namespace hook
{

    template<typename ReturnType, typename... Args>
    class ReplaceFunc
    {
        void *replaceFuncAddress = nullptr;
        unsigned int originalValue = 0;
        unsigned int replaceValue = 0;

    public:
        using FuncType = ReturnType (*)(Args...);

        ReturnType (*real)(Args...) = nullptr;

        void init()
        {
            replaceFuncAddress = nullptr;
            originalValue = 0;
            replaceValue = 0;
        }

        void replace(unsigned int address, FuncType newFunc, int target_register = 12)
        {
            replaceFuncAddress = (void *) address;
            originalValue = *(unsigned int *) address;
            if (replaceValue)
                kernel_write_value(replaceFuncAddress, replaceValue);
            else
            {
                real = (decltype(real)) Patch::replaceFunction((void *) address, (void *) newFunc, target_register);
                replaceValue = *(unsigned int *) address;
            }
        }

        void replace()
        {
            if (replaceFuncAddress && replaceValue)
            {
                kernel_write_value(replaceFuncAddress, replaceValue);
            }
        }

        void restore()
        {
            if (replaceFuncAddress && originalValue)
            {
                kernel_write_value(replaceFuncAddress, originalValue);
            }
        }
    };

}