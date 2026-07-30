#pragma once

#include <utils/kernel.hpp>

#include "MCPatch.h"

class MCThreadPriorityPatch : public MCModuleWidget
{
public:
    MCThreadPriorityPatch(OpenDBaseForm *parent)
        : MCModuleWidget(parent, , , , )
    {
    }

    inline void threadPriorityPatch()
    {
        //threadの優先度を改変してminecraftを軽量化するmod by:katope
        kernel_write_value(0x02F2BF1C, 0x39200000);
        kernel_write_value(0x02F36FD4, 0x39200000);
        kernel_write_value(0x0340A5B0, 0x39200000);
        kernel_write_value(0x0340A608, 0x39200000);
        kernel_write_value(0x0341EC10, 0x39200000);
        kernel_write_value(0x0341ECCC, 0x39200000);
        kernel_write_value(0x0341ED5C, 0x39200000);
        kernel_write_value(0x0341EDEC, 0x39200000);
        kernel_write_value(0x0341EE7C, 0x39200000);
        kernel_write_value(0x0341FCF8, 0x39200000);
        kernel_write_value(0x03420098, 0x39200000);
        kernel_write_value(0x03420CF8, 0x39200000);
        kernel_write_value(0x03420FBC, 0x39200000);
        kernel_write_value(0x034217D8, 0x39200000);
        kernel_write_value(0x03421B44, 0x39200000);
        kernel_write_value(0x03428E10, 0x39200000);
        kernel_write_value(0x0345AC98, 0x39200000);
        kernel_write_value(0x0345AD40, 0x39200000);
        kernel_write_value(0x0345D4E4, 0x39200000);
        kernel_write_value(0x0345D654, 0x39200000);
        kernel_write_value(0x0346F244, 0x39200000);
        //C4JThreadImpl::_ct 優先度高
        kernel_write_value(0x034ACBAC, 0x3BE0001F);
        kernel_write_value(0x034ACBFC, 0x3920001F);

        //Default Core 1
        OSSetThreadPriority((OSThread *) 0x100457E0, 0x1F);

        OSSetThreadPriority((OSThread *) 0x100CAFE0, 1);
        OSSetThreadPriority((OSThread *) 0x100CBD20, 1);
        OSSetThreadPriority((OSThread *) 0x100CB680, 1);
        OSSetThreadPriority((OSThread *) 0x100763C0, 1);
        OSSetThreadPriority((OSThread *) 0x10076A60, 1);
        OSSetThreadPriority((OSThread *) 0x10077100, 1);
        OSSetThreadPriority((OSThread *) 0x1007D348, 1);
        OSSetThreadPriority((OSThread *) 0x1007D9E8, 1);
        OSSetThreadPriority((OSThread *) 0x1007E088, 1);
        OSSetThreadPriority((OSThread *) 0x10063580, 1);
        OSSetThreadPriority((OSThread *) 0x10063C20, 1);
        OSSetThreadPriority((OSThread *) 0x102CB4A0, 1);
        OSSetThreadPriority((OSThread *) 0x1022A890, 1);
    }
};