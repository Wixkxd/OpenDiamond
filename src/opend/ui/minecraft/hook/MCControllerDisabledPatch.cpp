#include "MCControllerDisabledPatch.h"

void MCControllerDisabledPatch(int disableFlags)
{
    // コントローラー無効化mod by:katope
    if (disableFlags & MC_CONTROLLER_DISABLED_PAD)
        kernel_write_value(0x034083DC, 0x38600000);
    else
        kernel_write_value(0x034083DC, 0x38600001);
    //タッチ無効化mod by:katope
    if (disableFlags & MC_CONTROLLER_DISABLED_TOUCH_PAD)
        kernel_write_value(0x03409934, 0x4E800020);
    else
        kernel_write_value(0x03409934, 0x7C0802A6);
}