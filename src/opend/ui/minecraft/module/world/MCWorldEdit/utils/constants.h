#pragma once

#if !defined(__cplusplus) || __cplusplus < 202002L
    #error "This header requires C++20 or later."
#endif

namespace we
{

namespace detail
{

constexpr unsigned int compile_time_pow(unsigned int base, unsigned int exp)
{
    unsigned int result = 1;
    for (unsigned int i = 0; i < exp; ++i)
        result *= base;
    return result;
}

} // namespace we::detail

constexpr unsigned long HISTORY_MAX_SIZE = detail::compile_time_pow(8, 6);

} // namespace we
