#pragma once
#include <utils/kernel.hpp>
#include <libs/hook/Patch.h>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCFixDoubleSlab : public OpenDToggleModule
{
private:
    uint32_t prevValue = 0, newValue = 0;

public:
    MCFixDoubleSlab(OpenD *opend)
        : OpenDToggleModule(opend, ("FixDoubleSlab"), OPEN_D_MESSAGE_PATCH_FIX_DOUBLE_SLAB, OPEN_D_TEXTURE_NULL)
    {
    }

    void Main() override
    {
        if (!IsActive())
            return;
        
        constexpr uint32_t ADDRESS = 0x0217C224;
        
        if (IsEnable())
        {
            if (!prevValue)
                prevValue = *(uint32_t *) ADDRESS;
            
            if (!newValue)
            {
                static uint32_t instr[] = {
                    0x2C030000UL, // cmpwi r3, 0
                    0x40820024UL, // bne   0x24
                    0x83A1000CUL, // lwz   r29, 0x0C(r1)
                    0x8001001CUL, // lwz   r0, 0x1C(r1)
                    0x7FE3FB78UL, // or    r3, r31, r31
                    0x83C10010UL, // lwz   r30, 0x10(r1)
                    0x7C0803A6UL, // mtlr  r0
                    0x83E10014UL, // lwz   r31, 0x14(r1)
                    0x38210018UL, // addi  r1, r1, 0x18
                    0x4E800020UL  // blr
                };

                hook::Patch::injectInstruction((void *) ADDRESS, instr, sizeof(instr));

                newValue = *(uint32_t *) ADDRESS;
            }
            else
            {
                kernel_write_value(ADDRESS, newValue);
            }
        }
        else
        {
            kernel_write_value(ADDRESS, prevValue);
        }

        DisableActive();
    }
};
