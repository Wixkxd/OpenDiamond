#pragma once

#include <utils/kernel.hpp>

#include "Patch.h"

namespace hook {

class InjectFunc {
    void *injectAddress = nullptr;
    unsigned int originalValue = 0;
    unsigned int injectValue = 0;
public:
    using FuncType = void(*)();

    void (*real)() = nullptr;

    void init() {
        injectAddress = nullptr;
        originalValue = 0;
        injectValue = 0;
    }

    void inject(unsigned int address, FuncType newFunc, int reg = 12) {
        if(reg > 31 || reg < 0) return;
        
        injectAddress = (void*)address;
        originalValue = *(unsigned int*)address;
        if (injectValue) {
            kernel_write_value(injectAddress, injectValue);
        } else {
            Patch::injectInstruction((void*)address, new unsigned int[] {
                (0x3C000000 + reg*0x200000)               | (((unsigned int)newFunc >> 16) & 0xFFFF),
                (0x60000000 + reg*0x200000 + reg*0x10000) | ((unsigned int)newFunc & 0xFFFF),
                (0x7C0903A6U + reg*0x200000),
                0x4E800421
            }, sizeof(unsigned int[4]));
            injectValue = *(unsigned int*)address;
        }
    }

    void inject() {
        if (injectAddress && injectValue) {
            kernel_write_value(injectAddress, injectValue);
        }
    }

    void restore() {
        if (injectAddress && originalValue) {
            kernel_write_value(injectAddress, originalValue);
        }
    }
};

}