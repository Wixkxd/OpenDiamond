#include "utils/kernel.hpp"

#include <coreinit/cache.h>
#include <coreinit/memorymap.h>
#include <cstring>

#include "tcpgecko/libs/kernel/syscalls.h"

extern "C" void *kernel_memcpy(void *dst, void *src, size_t size)
{
    SC0x25_KernelCopyData(OSEffectiveToPhysical((uint32_t) dst), OSEffectiveToPhysical((uint32_t) src), size);
    DCFlushRange((void *) dst, size);
    ICInvalidateRange((void *) dst, size);

    return dst;
}

extern "C" void *kernel_memcpy_flush(void *dst, void *src, size_t size)
{
    void *ptr = kernel_memcpy(dst, src, size);

    DCFlushRange(dst, size);
    ICInvalidateRange(dst, size);

    return ptr;
}