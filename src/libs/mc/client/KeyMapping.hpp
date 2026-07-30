#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class KeyMapping
{
public:
    mstd::wstring keyDescription;
    int keyCode;

    static KeyMapping *__ct(KeyMapping *ptr, mstd::wstring const &keyDescription, int keyCode)
    {
        return ((KeyMapping*(*)(KeyMapping*,mstd::wstring const&,int))0x0320A9A8)(ptr, keyDescription, keyCode);
    }
};
MC_CHECK_SIZE(KeyMapping, 0x24);

} // namespace mc
