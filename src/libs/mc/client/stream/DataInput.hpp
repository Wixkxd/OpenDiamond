#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/common.h>

namespace mc
{

class DataInput
{
public:
    mc_ghs::VTable *vtable;

    void __dt(bool disposing = true)
    {
        ((void(*)(DataInput*,bool))0x02280214)(this, disposing);
    }
};
MC_CHECK_SIZE(DataInput, 0x4);

} // namespace mc
