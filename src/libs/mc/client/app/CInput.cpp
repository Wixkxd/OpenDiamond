#include "CInput.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

CInput *&CInput::instance = *(CInput **) IA(0x10A90E6C);

} // namespace mc
