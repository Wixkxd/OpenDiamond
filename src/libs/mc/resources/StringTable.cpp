#include "StringTable.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

StringTable *&StringTable::instance = *(StringTable **) IA(0x109CC720);

} // namespace mc
