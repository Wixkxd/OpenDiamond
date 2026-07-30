#pragma once

namespace mc
{

class FoodConstants
{
public:
    static int MaxFood()
    {
        return ((int(*)())0x02401F94)();
    }
    static float StartSaturation()
    {
        return ((float(*)())0x02402034)();
    }
    static float ExhaustionHeal()
    {
        return ((float(*)())0x0240270C)();
    }
    static float ExhaustionDrop()
    {
        return ((float(*)())0x024027D8)();
    }
    static int HealthTickCount()
    {
        return ((int(*)())0x024028A4)();
    }
    static int HealthTickCountSaturated()
    {
        return ((int(*)())0x02402944)();
    }
    static int MaxSaturation()
    {
        return ((int(*)())0x024029E4)();
    }
    static int HealLevel()
    {
        return ((int(*)())0x02402B18)();
    }
    static int StarveLevel()
    {
        return ((int(*)())0x02402BB8)();
    }
    static int SprintLevel()
    {
        return ((int(*)())0x02448F90)();
    }
    static float ExhaustionJump()
    {
        return ((float(*)())0x02449030)();
    }
    static float ExhaustionSprintJump()
    {
        return ((float(*)())0x024490FC)();
    }
    static float ExhaustionMine()
    {
        return ((float(*)())0x024491AC)();
    }
    static float ExhaustionAttack()
    {
        return ((float(*)())0x02449278)();
    }
    static float ExhaustionWalk()
    {
        return ((float(*)())0x02449344)();
    }
    static float ExhaustionSneak()
    {
        return ((float(*)())0x02449410)();
    }
    static float ExhaustionSprint()
    {
        return ((float(*)())0x024494DC)();
    }
    static float ExhaustionSwim()
    {
        return ((float(*)())0x024495A8)();
    }
    static float ExhaustionIdle()
    {
        return ((float(*)())0x02449674)();
    }
};

} // namespace mc
