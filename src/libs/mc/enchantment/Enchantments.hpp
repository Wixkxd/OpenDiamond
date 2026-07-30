#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc
{

template <typename Key, typename Value> class MappedRegistry;
class Enchantment;
class ResourceLocation;

class Enchantments
{
public:
    static Enchantment *&PROTECTION;
    static Enchantment *&FIRE_PROTECTION;
    static Enchantment *&FEATHER_FALLING;
    static Enchantment *&BLAST_PROTECTION;
    static Enchantment *&PROJECTILE_PROTECTION;
    static Enchantment *&RESPIRATION;
    static Enchantment *&AQUA_AFFINITY;
    static Enchantment *&THORNS;
    static Enchantment *&DEPTH_STRIDER;
    static Enchantment *&FROST_WALKER;
    static Enchantment *&BINDING_CURSE;
    static Enchantment *&SHARPNESS;
    static Enchantment *&SMITE;
    static Enchantment *&BANE_OF_ARTHROPODS;
    static Enchantment *&KNOCKBACK;
    static Enchantment *&FIRE_ASPECT;
    static Enchantment *&LOOTING;
    static Enchantment *&EFFICIENCY;
    static Enchantment *&SILK_TOUCH;
    static Enchantment *&UNBREAKING;
    static Enchantment *&FORTUNE;
    static Enchantment *&POWER;
    static Enchantment *&PUNCH;
    static Enchantment *&FLAME;
    static Enchantment *&INFINITY_;
    static Enchantment *&LUCK_OF_SEA;
    static Enchantment *&LURE;
    static Enchantment *&MENDING;
    static Enchantment *&VANISHING_CURSE;
    static Enchantment *&IMPALING;
    static Enchantment *&RIPTIDE;
    static Enchantment *&LOYALTY;
    static Enchantment *&CHANNELING;

    static MappedRegistry<ResourceLocation, Enchantment*> *&ENCHANTMENT_REGISTRY;

    static Enchantment *get(mstd::wstring const &name)
    {
        return ((Enchantment*(*)(mstd::wstring const&))0x02377B14)(name);
    }
    static void staticCtor()
    {
        ((void(*)())0x02377B98)();
    }
};

} // namespace mc
