#pragma once

#include "../../UseInternalAllocator.hpp"

namespace mc_boost::detail
{

template<typename T>
class sp_counted_impl : public mc::UseInternalAllocator
{
public:
    int use_count;
    int weak_count;
    void *vtable;
    T *instance;

    sp_counted_impl(T *ptr)
        : use_count(1)
        , weak_count(1)
        , instance(ptr)
    {
        vtable = getVtbl();
    }

    void *getVtbl() { return nullptr; }
};

} // namespace mc_boost::detail
