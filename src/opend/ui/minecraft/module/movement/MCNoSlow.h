#pragma once
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCNoSlow : public OpenDToggleModule
{
public:
    MCNoSlow(OpenD *opend)
        : OpenDToggleModule(opend, ("NoSlow"), OPEN_D_MESSAGE_MOVEMENT_NO_SLOW, OPEN_D_TEXTURE_NULL)
    {
    }

    void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x031ECD1C, 0x48000084); // b 0x84      # アイテム使用時のスローダウンを無効化
            kernel_write_value(0x031ECF58, 0x3BA00001); // li r29, 0x1 # 空腹でも走れる
            kernel_write_value(0x031ECFCC, 0x60000000); // nop         # アイテム使用中に走れる
        }
        else if (IsActive())
        {
            kernel_write_value(0x031ECD1C, 0x41820028); // beq 0x28
            kernel_write_value(0x031ECF58, 0x3BA00000); // li r29, 0x0
            kernel_write_value(0x031ECFCC, 0x40820044); // bne 0x4c
        }
        DisableActive();
    }
};
