#include "CommonStats.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

CommonStats *&CommonStats::instance = *(CommonStats **) IA(0x109C4D08);

} // namespace mc
