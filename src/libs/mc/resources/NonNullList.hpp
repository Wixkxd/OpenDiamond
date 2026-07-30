#pragma once

#include <libs/mc/internal/std/vector.hpp>

namespace mc
{

template<typename T>
class NonNullList : public mstd::vector<T>
{
};

} // namespace mc
