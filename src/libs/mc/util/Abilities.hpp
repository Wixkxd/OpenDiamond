#pragma once

#include <libs/mc/internal/common.h>

namespace mc
{

class CompoundTag;
class DataInputStream;
class DataOutputStream;

class Abilities
{
public:
    bool isInvulnerable;
    bool isFlying;
    bool isEnableFly;
    bool isInstabuild;
    bool isEnableBuild;
    float flySpeed;
    float walkSpeed;

    static Abilities *__ct(Abilities *ptr)
    {
        return ((Abilities*(*)(Abilities*))0x0200E180)(ptr);
    }
    bool operator==(Abilities const &arg1)
    {
        return ((bool(*)(Abilities*,Abilities const&))0x0200E1F4)(this, arg1);
    }
    void addSaveData(CompoundTag *arg1)
    {
        ((void(*)(Abilities*,CompoundTag*))0x0200E274)(this, arg1);
    }
    void loadSaveData(CompoundTag *arg1)
    {
        ((void(*)(Abilities*,CompoundTag*))0x0200E6F4)(this, arg1);
    }
    float getFlyingSpeed()
    {
        return ((float(*)(Abilities*))0x0200ED38)(this);
    }
    void setFlyingSpeed(float speed)
    {
        ((void(*)(Abilities*,float))0x0200ED40)(this, speed);
    }
    float getWalkingSpeed()
    {
        return ((float(*)(Abilities*))0x0200ED48)(this);
    }
    void setWalkingSpeed(float speed)
    {
        ((void(*)(Abilities*,float))0x0200ED50)(this, speed);
    }
    void write(DataOutputStream *arg1)
    {
        ((void(*)(Abilities*,DataOutputStream*))0x0200ED58)(this, arg1);
    }
    void read(DataInputStream *arg1)
    {
        ((void(*)(Abilities*,DataInputStream*))0x0200EE34)(this, arg1);
    }
};
MC_CHECK_SIZE(Abilities, 0x10);

} // namespace mc
