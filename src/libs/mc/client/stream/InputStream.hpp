#pragma once

#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/util/ArrayWithLength.hpp>

namespace mc
{

class InputStream
{
public:
    mc_ghs::VTable *vtable;

    void __dt(bool disposing = true)
    {
        ((void(*)(InputStream*,bool))0x021A4724)(this, disposing);
    }
    static void getResourceAsStream(const mstd::wstring &arg1)
    {
        ((void(*)(const mstd::wstring&))0x024853DC)(arg1);
    }
};

} // namespace mc
