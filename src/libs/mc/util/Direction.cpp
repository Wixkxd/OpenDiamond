#include "Direction.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

const Direction *&Direction::DOWN  = *(const Direction **) IA(0x109C46A0);
const Direction *&Direction::UP    = *(const Direction **) IA(0x109C46A4);
const Direction *&Direction::NORTH = *(const Direction **) IA(0x109C46A8);
const Direction *&Direction::SOUTH = *(const Direction **) IA(0x109C46AC);
const Direction *&Direction::WEST  = *(const Direction **) IA(0x109C46B0);
const Direction *&Direction::EAST  = *(const Direction **) IA(0x109C46B4);

} // namespace mc
