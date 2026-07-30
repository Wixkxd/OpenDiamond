#include "Player.hpp"

#include <libs/mc/item/ItemInstance.hpp>
#include <utils/strUtils.h>

namespace mc
{

mstd::wstring *Player::createDisplayName()
{
    mstd::wstring *wcstr = new mstd::wstring;
    ((void(*)(Player*, mstd::wstring*))0x026D2EDC)
    (this, wcstr);
    return wcstr;
}

std::string Player::getDisplayName()
{
    auto name = createDisplayName();
    std::string result;

    result = UCS2ToUTF8(name->c_str());

    delete name;
    return result;
}




} // namespace mc
