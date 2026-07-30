#pragma once

#include <cstddef>

namespace mc_boost
{

template<typename Key, typename T>
class unordered_map
{
public:
    struct Node
    {
        Key key;
        T value;
        Node *next;
    };

    Node **buckets;
    size_t bucket_count;
    size_t num_elements;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;

    static unordered_map *__ct(unordered_map*, unsigned int, char const&, char const&, char const&);
	void __dt(bool = true);
    Node *find(const char&);
};

} // namespace mc_boost
