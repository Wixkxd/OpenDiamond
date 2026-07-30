#include "EquipmentSlot.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

EquipmentSlot const *&EquipmentSlot::MAINHAND = *(EquipmentSlot const **) IA(0x109C4978);
EquipmentSlot const *&EquipmentSlot::OFFHAND  = *(EquipmentSlot const **) IA(0x109C497C);
EquipmentSlot const *&EquipmentSlot::FEET     = *(EquipmentSlot const **) IA(0x109C4980);
EquipmentSlot const *&EquipmentSlot::LEGS     = *(EquipmentSlot const **) IA(0x109C4984);
EquipmentSlot const *&EquipmentSlot::CHEST    = *(EquipmentSlot const **) IA(0x109C4988);
EquipmentSlot const *&EquipmentSlot::HEAD     = *(EquipmentSlot const **) IA(0x109C498C);

} // namespace mc
