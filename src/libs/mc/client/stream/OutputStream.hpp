#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/util/ArrayWithLength.hpp>

namespace mc
{

class OutputStream
{
public:
    mc_ghs::VTable *vtable;

    void __dt(bool disposing = true)
    {
        ((void(*)(OutputStream*,bool))0x021A4744)(this, disposing);
    }
};

} // namespace mc
