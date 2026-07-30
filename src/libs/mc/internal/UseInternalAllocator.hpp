#pragma once

#include <libs/mc/internal/common.h>

namespace mc
{

class UseInternalAllocator
{
public:
    void *operator new(unsigned int size)
    {
        return ((void*(*)(unsigned int))0x02F1EC30)(size);
    }
    void operator delete(void *ptr)
    {
        ((void(*)(void*))0x02F1CA6C)(ptr);
    }
};

} // namespace mc
