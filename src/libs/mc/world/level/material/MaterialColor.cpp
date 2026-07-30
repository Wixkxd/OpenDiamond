#include "MaterialColor.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

MaterialColor **&MaterialColor::MATERIAL_COLORS       = *(MaterialColor ***) IA(0x109E0774);
MaterialColor *&MaterialColor::NONE                   = *(MaterialColor **) IA(0x109C5630);
MaterialColor *&MaterialColor::GRASS                  = *(MaterialColor **) IA(0x109C5634);
MaterialColor *&MaterialColor::SAND                   = *(MaterialColor **) IA(0x109C5638);
MaterialColor *&MaterialColor::WOOL                   = *(MaterialColor **) IA(0x109C563C);
MaterialColor *&MaterialColor::FIRE                   = *(MaterialColor **) IA(0x109C5640);
MaterialColor *&MaterialColor::ICE                    = *(MaterialColor **) IA(0x109C5644);
MaterialColor *&MaterialColor::METAL                  = *(MaterialColor **) IA(0x109C5648);
MaterialColor *&MaterialColor::PLANT                  = *(MaterialColor **) IA(0x109C564C);
MaterialColor *&MaterialColor::SNOW                   = *(MaterialColor **) IA(0x109C5650);
MaterialColor *&MaterialColor::CLAY                   = *(MaterialColor **) IA(0x109C5654);
MaterialColor *&MaterialColor::DIRT                   = *(MaterialColor **) IA(0x109C5658);
MaterialColor *&MaterialColor::STONE                  = *(MaterialColor **) IA(0x109C565C);
MaterialColor *&MaterialColor::WATER                  = *(MaterialColor **) IA(0x109C5660);
MaterialColor *&MaterialColor::WOOD                   = *(MaterialColor **) IA(0x109C5664);
MaterialColor *&MaterialColor::QUARTZ                 = *(MaterialColor **) IA(0x109C5668);
MaterialColor *&MaterialColor::COLOR_ORANGE           = *(MaterialColor **) IA(0x109C566C);
MaterialColor *&MaterialColor::COLOR_MAGENTA          = *(MaterialColor **) IA(0x109C5670);
MaterialColor *&MaterialColor::COLOR_LIGHT_BLUE       = *(MaterialColor **) IA(0x109C5674);
MaterialColor *&MaterialColor::COLOR_YELLOW           = *(MaterialColor **) IA(0x109C5678);
MaterialColor *&MaterialColor::COLOR_LIGHT_GREEN      = *(MaterialColor **) IA(0x109C567C);
MaterialColor *&MaterialColor::COLOR_PINK             = *(MaterialColor **) IA(0x109C5680);
MaterialColor *&MaterialColor::COLOR_GRAY             = *(MaterialColor **) IA(0x109C5684);
MaterialColor *&MaterialColor::COLOR_LIGHT_GRAY       = *(MaterialColor **) IA(0x109C5688);
MaterialColor *&MaterialColor::COLOR_CYAN             = *(MaterialColor **) IA(0x109C568C);
MaterialColor *&MaterialColor::COLOR_PURPLE           = *(MaterialColor **) IA(0x109C5690);
MaterialColor *&MaterialColor::COLOR_BLUE             = *(MaterialColor **) IA(0x109C5694);
MaterialColor *&MaterialColor::COLOR_BROWN            = *(MaterialColor **) IA(0x109C5698);
MaterialColor *&MaterialColor::COLOR_GREEN            = *(MaterialColor **) IA(0x109C569C);
MaterialColor *&MaterialColor::COLOR_RED              = *(MaterialColor **) IA(0x109C56A0);
MaterialColor *&MaterialColor::COLOR_BLACK            = *(MaterialColor **) IA(0x109C56A4);
MaterialColor *&MaterialColor::GOLD                   = *(MaterialColor **) IA(0x109C56A8);
MaterialColor *&MaterialColor::DIAMOND                = *(MaterialColor **) IA(0x109C56AC);
MaterialColor *&MaterialColor::LAPIS                  = *(MaterialColor **) IA(0x109C56B0);
MaterialColor *&MaterialColor::EMERALD                = *(MaterialColor **) IA(0x109C56B4);
MaterialColor *&MaterialColor::PODZOL                 = *(MaterialColor **) IA(0x109C56B8);
MaterialColor *&MaterialColor::NETHER                 = *(MaterialColor **) IA(0x109C56BC);
MaterialColor *&MaterialColor::TERRACOTTA_WHITE       = *(MaterialColor **) IA(0x109C56C0);
MaterialColor *&MaterialColor::TERRACOTTA_ORANGE      = *(MaterialColor **) IA(0x109C56C4);
MaterialColor *&MaterialColor::TERRACOTTA_MAGENTA     = *(MaterialColor **) IA(0x109C56C8);
MaterialColor *&MaterialColor::TERRACOTTA_LIGHT_BLUE  = *(MaterialColor **) IA(0x109C56CC);
MaterialColor *&MaterialColor::TERRACOTTA_YELLOW      = *(MaterialColor **) IA(0x109C56D0);
MaterialColor *&MaterialColor::TERRACOTTA_LIGHT_GREEN = *(MaterialColor **) IA(0x109C56D4);
MaterialColor *&MaterialColor::TERRACOTTA_PINK        = *(MaterialColor **) IA(0x109C56D8);
MaterialColor *&MaterialColor::TERRACOTTA_GRAY        = *(MaterialColor **) IA(0x109C56DC);
MaterialColor *&MaterialColor::TERRACOTTA_LIGHT_GRAY  = *(MaterialColor **) IA(0x109C56E0);
MaterialColor *&MaterialColor::TERRACOTTA_CYAN        = *(MaterialColor **) IA(0x109C56E4);
MaterialColor *&MaterialColor::TERRACOTTA_PURPLE      = *(MaterialColor **) IA(0x109C56E8);
MaterialColor *&MaterialColor::TERRACOTTA_BLUE        = *(MaterialColor **) IA(0x109C56EC);
MaterialColor *&MaterialColor::TERRACOTTA_BROWN       = *(MaterialColor **) IA(0x109C56F0);
MaterialColor *&MaterialColor::TERRACOTTA_GREEN       = *(MaterialColor **) IA(0x109C56F4);
MaterialColor *&MaterialColor::TERRACOTTA_RED         = *(MaterialColor **) IA(0x109C56F8);
MaterialColor *&MaterialColor::TERRACOTTA_BLACK       = *(MaterialColor **) IA(0x109C56FC);

MaterialColor **MaterialColor::DYE_COLORS = (MaterialColor **) IA(0x109E0778);

} // namespace mc
