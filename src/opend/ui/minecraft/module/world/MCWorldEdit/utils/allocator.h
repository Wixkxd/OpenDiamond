#pragma once

#include <libs/mc/internal/mc_allocator.h>
#include <vector>
#include <deque>
#include <stack>
#include <unordered_map>
#include <unordered_set>

namespace we
{

template <typename T>
using vector = std::vector<T, MCAllocator<T>>;

template <typename T>
using deque = std::deque<T, MCAllocator<T>>;

template <typename T>
// using stack = std::stack<T, MCAllocator<T>>;
using stack = std::stack<T>;

template <typename Key, typename Value>
using unordered_map = std::unordered_map<
    Key,
    Value,
    std::hash<Key>,
    std::equal_to<Key>,
    MCAllocator<std::pair<const Key, Value>>
>;

template <typename T>
using unordered_set = std::unordered_set<T, std::hash<T>, std::equal_to<T>, MCAllocator<T>>;

} // namespace we
