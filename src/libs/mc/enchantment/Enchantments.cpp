#include "Enchantments.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

Enchantment *&Enchantments::PROTECTION            = *(Enchantment **) IA(0x109C48F4);
Enchantment *&Enchantments::FIRE_PROTECTION       = *(Enchantment **) IA(0x109C48F8);
Enchantment *&Enchantments::FEATHER_FALLING       = *(Enchantment **) IA(0x109C48FC);
Enchantment *&Enchantments::BLAST_PROTECTION      = *(Enchantment **) IA(0x109C4900);
Enchantment *&Enchantments::PROJECTILE_PROTECTION = *(Enchantment **) IA(0x109C4904);
Enchantment *&Enchantments::RESPIRATION           = *(Enchantment **) IA(0x109C4908);
Enchantment *&Enchantments::AQUA_AFFINITY         = *(Enchantment **) IA(0x109C490C);
Enchantment *&Enchantments::THORNS                = *(Enchantment **) IA(0x109C4910);
Enchantment *&Enchantments::DEPTH_STRIDER         = *(Enchantment **) IA(0x109C4914);
Enchantment *&Enchantments::FROST_WALKER          = *(Enchantment **) IA(0x109C4918);
Enchantment *&Enchantments::BINDING_CURSE         = *(Enchantment **) IA(0x109C491C);
Enchantment *&Enchantments::SHARPNESS             = *(Enchantment **) IA(0x109C4920);
Enchantment *&Enchantments::SMITE                 = *(Enchantment **) IA(0x109C4924);
Enchantment *&Enchantments::BANE_OF_ARTHROPODS    = *(Enchantment **) IA(0x109C4928);
Enchantment *&Enchantments::KNOCKBACK             = *(Enchantment **) IA(0x109C492C);
Enchantment *&Enchantments::FIRE_ASPECT           = *(Enchantment **) IA(0x109C4930);
Enchantment *&Enchantments::LOOTING               = *(Enchantment **) IA(0x109C4934);
Enchantment *&Enchantments::EFFICIENCY            = *(Enchantment **) IA(0x109C4938);
Enchantment *&Enchantments::SILK_TOUCH            = *(Enchantment **) IA(0x109C493C);
Enchantment *&Enchantments::UNBREAKING            = *(Enchantment **) IA(0x109C4940);
Enchantment *&Enchantments::FORTUNE               = *(Enchantment **) IA(0x109C4944);
Enchantment *&Enchantments::POWER                 = *(Enchantment **) IA(0x109C4948);
Enchantment *&Enchantments::PUNCH                 = *(Enchantment **) IA(0x109C494C);
Enchantment *&Enchantments::FLAME                 = *(Enchantment **) IA(0x109C4950);
Enchantment *&Enchantments::INFINITY_             = *(Enchantment **) IA(0x109C4954);
Enchantment *&Enchantments::LUCK_OF_SEA           = *(Enchantment **) IA(0x109C4958);
Enchantment *&Enchantments::LURE                  = *(Enchantment **) IA(0x109C495C);
Enchantment *&Enchantments::MENDING               = *(Enchantment **) IA(0x109C4960);
Enchantment *&Enchantments::VANISHING_CURSE       = *(Enchantment **) IA(0x109C4964);
Enchantment *&Enchantments::IMPALING              = *(Enchantment **) IA(0x109C4968);
Enchantment *&Enchantments::RIPTIDE               = *(Enchantment **) IA(0x109C496C);
Enchantment *&Enchantments::LOYALTY               = *(Enchantment **) IA(0x109C4970);
Enchantment *&Enchantments::CHANNELING            = *(Enchantment **) IA(0x109C4974);

MappedRegistry<ResourceLocation, Enchantment*> *&Enchantments::ENCHANTMENT_REGISTRY =
    *(MappedRegistry<ResourceLocation, Enchantment*> **) IA(0x109DEDCC);

} // namespace mc
