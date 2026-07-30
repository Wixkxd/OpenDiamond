#include "GameType.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

const GameType *&GameType::NONE      = *(const GameType **) IA(0x109C4D20);
const GameType *&GameType::SURVIVAL  = *(const GameType **) IA(0x109C4D24);
const GameType *&GameType::CREATIVE  = *(const GameType **) IA(0x109C4D28);
const GameType *&GameType::ADVENTURE = *(const GameType **) IA(0x109C4D2C);
const GameType *&GameType::SPECTATOR = *(const GameType **) IA(0x109C4D30);
const GameType *&GameType::LOBBY     = *(const GameType **) IA(0x109C4D34);

} // namespace mc
