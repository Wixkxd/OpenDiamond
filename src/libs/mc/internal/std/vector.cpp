#include "vector.hpp"

#include "../mc_allocator.h"
#include "string.hpp"

template<>
void mstd::vector<mstd::wstring>::__dt(mstd::vector<mstd::wstring> *this__, bool disposing)
{
    ((void (*)(void *)) 0x026023d4)(this__);
    if (disposing)
        mc_allocator::free(this__);
}
