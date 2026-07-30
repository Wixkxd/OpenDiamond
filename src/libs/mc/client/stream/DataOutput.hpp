#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/common.h>

namespace mc
{

class DataOutput
{
public:
    mc_ghs::VTable *vtable;

    void __dt(bool disposing = true)
    {
        ((void(*)(DataOutput*,bool))0x02303F50)(this, disposing);
    }
};
MC_CHECK_SIZE(DataOutput, 0x4);

} // namespace mc
