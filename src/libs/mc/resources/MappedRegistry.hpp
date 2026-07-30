#pragma once

#include "IdMap.hpp"
#include "SimpleRegistry.hpp"

namespace mc
{

template <typename Key, typename Value>
class MappedRegistry : public SimpleRegistry<Key, Value>, public IdMap<Value>
{
public:
};

} // namespace mc
