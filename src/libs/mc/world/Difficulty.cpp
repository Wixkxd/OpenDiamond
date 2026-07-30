#include "Difficulty.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

const Difficulty *&Difficulty::PEACEFUL = *(const Difficulty **) IA(0x109DED20);
const Difficulty *&Difficulty::EASY     = *(const Difficulty **) IA(0x109DED24);
const Difficulty *&Difficulty::NORMAL   = *(const Difficulty **) IA(0x109DED28);
const Difficulty *&Difficulty::HARD     = *(const Difficulty **) IA(0x109DE900);

} // namespace mc
