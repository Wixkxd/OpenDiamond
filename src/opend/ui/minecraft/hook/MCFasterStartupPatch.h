#pragma once

#include <utils/kernel.hpp>

#include "MCPatch.h"

class MCFasterStartupPatch : public MCModuleWidget
{
public:
    MCFasterStartupPatch(OpenDBaseForm *parent)
        : MCModuleWidget(parent, , , , )
    {
    }

    inline void fasterStartupPatch()
    {
        //起動時高速化mod by:katope
        kernel_write_value(0x02e76784, 0x38A00002);
    }
};