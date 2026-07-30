#pragma once

#include <cstddef>


class mc_allocator
{
public:
    void *operator new(size_t size)
    {
        return malloc(size);
    }

    void operator delete(void *ptr)
    {
        free(ptr);
    }

    static void *malloc(unsigned int size)
    {
        return ((void *(*) (unsigned int) ) 0x02F1EC30)(size);
    }

    static void *calloc(unsigned int count, unsigned int size)
    {
        return ((void *(*) (unsigned int, unsigned int) ) 0x02F22FF8)(count, size);
    }

    static void *realloc(void *ptr, unsigned int size)
    {
        return ((void *(*) (void *, unsigned int) ) 0x02F23008)(ptr, size);
    }

    static void *memalign(unsigned int align, unsigned int size)
    {
        return ((void *(*) (unsigned int, unsigned int) ) 0x02F23018)(align, size);
    }

    static void free(void *ptr)
    {
        ((void (*)(void *)) 0x02F1CA6C)(ptr);
    }
};

template <typename T>
struct MCAllocator {
    using value_type = T;

    MCAllocator() = default;
    MCAllocator(const MCAllocator&) = default;
    MCAllocator(MCAllocator&&) = default;

    template <typename U>
    MCAllocator(const MCAllocator<U>&) {}

    bool operator==(const MCAllocator&) const noexcept {
        return true;
    }

    bool operator!=(const MCAllocator&) const noexcept {
        return false;
    }

    T* allocate(std::size_t n) {
        return static_cast<T*>(mc_allocator::malloc(n * sizeof(T)));
    }

    void deallocate(T* p, std::size_t n) {
        mc_allocator::free(p);
    }
};
