#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mc
{

template<typename T>
class not_null_ptr : public mc_boost::shared_ptr<T>
{
};

} // namespace mc
