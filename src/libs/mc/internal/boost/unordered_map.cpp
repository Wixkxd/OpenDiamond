#include "unordered_map.hpp"

#include "shared_ptr.hpp"

namespace mc_boost
{

class Player;
class Vec3;

#pragma region unordered_map<shared_ptr<Player>, Vec3*>

template<>
unordered_map<shared_ptr<Player>, Vec3*>*
unordered_map<shared_ptr<Player>, Vec3*>::__ct(unordered_map *ptr, unsigned int unk_ui0, char const &unk_c0, char const &unk_c1, char const &unk_c2)
{
    return ((unordered_map*(*)(unordered_map*,unsigned int,char const&,char const&,char const&))0x023EA824)(ptr, unk_ui0, unk_c0, unk_c1, unk_c2);
}

template<>
void unordered_map<shared_ptr<Player>, Vec3*>::__dt(bool disposing)
{
    ((void(*)(unordered_map*,bool))0x023EAB38)(this, disposing);
}

template<>
typename unordered_map<shared_ptr<Player>, Vec3*>::Node*
unordered_map<shared_ptr<Player>, Vec3*>::find(const char &key)
{
    return ((Node*(*)(unordered_map*,const char&))0x023EAF54)(this, key);
}

#pragma endregion

} // namespace mc_boost
