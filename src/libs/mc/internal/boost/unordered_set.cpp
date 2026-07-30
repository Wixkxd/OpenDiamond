#include "unordered_set.hpp"

#include <libs/mc/util/BlockPos.hpp>

namespace mc_boost
{

#pragma region unordered_set<BlockPos>

template<>
unordered_set<mc::BlockPos>*
unordered_set<mc::BlockPos>::__ct(unordered_set *ptr, unsigned int unk_ui0, char const &unk_c0, char const &unk_c1, char const &unk_c2)
{
    return ((unordered_set*(*)(unordered_set*,unsigned int,char const &,char const &,char const &))0x023EA790)(ptr, unk_ui0, unk_c0, unk_c1, unk_c2);
}

template<>
void unordered_set<mc::BlockPos>::__dt(bool disposing)
{
    ((void(*)(unordered_set*,bool))0x023EABA0)(this, disposing);
}

template<>
typename unordered_set<mc::BlockPos>::Node*
unordered_set<mc::BlockPos>::find(const char &key)
{
    return ((Node*(*)(unordered_set*,const char&))0x023EAC08)(this, key);
}

template<>
void unordered_set<mc::BlockPos>::clear()
{
    ((void(*)(unordered_set*))0x023EB1E0)(this);
}

#pragma endregion

} // namespace mc_boost
