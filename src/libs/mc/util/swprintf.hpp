#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc {
    template <typename ... Args>
    void swprintf(wchar_t *wcsbuffer, int n, const wchar_t *format, Args ... args)
    {
        ((void(*)(wchar_t*, int, const wchar_t*, ...))0x0382C8C0)(wcsbuffer, n, format, args ...);
    }
} // namespace mc