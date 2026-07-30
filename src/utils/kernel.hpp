#pragma once

#include <coreinit/cache.h>
#include <coreinit/memorymap.h>

#include "tcpgecko/libs/kernel/syscalls.h"

extern "C" void *kernel_memcpy(void *dst, void *src, size_t size);
extern "C" void *kernel_memcpy_flush(void *dst, void *src, size_t size);

template<typename T>
void kernel_write_value(void *dst, T value)
{
    kernel_memcpy_flush(dst, &value, sizeof(T));
}

inline void kernel_write_value_u8(unsigned int address, unsigned char value)
{
    kernel_write_value((void*)address, value);
}

inline void kernel_write_value(unsigned int address, unsigned int value)
{
    kernel_write_value((void*)address, value);
}

template<typename T>
T kernel_read_value(void *src) {
    T buf;
    kernel_memcpy_flush(&buf, src, sizeof(T));
    return buf;
}