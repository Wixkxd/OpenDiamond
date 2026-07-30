#pragma once

#include "Registry.hpp"

namespace mc
{

template <typename Key, typename Value>
class SimpleRegistry : public Registry<Key, Value>
{
public:
};

} // namespace mc
