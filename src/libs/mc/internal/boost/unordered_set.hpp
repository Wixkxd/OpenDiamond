#pragma once

#include <cstddef>

namespace mc_boost
{

template<typename Key>
class unordered_set
{
public:
    struct Node
    {
        Key key;
        Node *next;
    };

    Node **buckets;
    size_t bucket_count;
    size_t num_elements;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;

    static unordered_set *__ct(unordered_set*, unsigned int, char const&, char const&, char const&);
	void __dt(bool = true);
    Node *find(const char&);
    void clear();
};

} // namespace mc_boost
