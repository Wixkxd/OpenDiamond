#pragma once

namespace mc
{

class Random
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;

    void next(int arg1)
    {
        ((void(*)(Random*,int))0x027DAE78)(this, arg1);
    }
    void nextFloat()
    {
        ((void(*)(Random*))0x027DAEE0)(this);
    }
    void nextInt(int arg1)
    {
        ((void(*)(Random*,int))0x027DAFE0)(this, arg1);
    }
    void nextBoolean()
    {
        ((void(*)(Random*))0x027DB0C0)(this);
    }
    void setSeed(long long arg1)
    {
        ((void(*)(Random*,long long))0x027DCA58)(this, arg1);
    }
    static Random *__ct(Random *ptr)
    {
        return ((Random*(*)(Random*))0x027DCA84)(ptr);
    }
    static Random *__ct(Random *ptr, long long arg2)
    {
        return ((Random*(*)(Random*,long long))0x027DCB28)(ptr, arg2);
    }
    void nextDouble()
    {
        ((void(*)(Random*))0x027E05C8)(this);
    }
    void nextGaussian()
    {
        ((void(*)(Random*))0x027E0664)(this);
    }
    void nextGaussianFloat()
    {
        ((void(*)(Random*))0x027E07F4)(this);
    }
    void nextGaussianInt(int arg1)
    {
        ((void(*)(Random*,int))0x027E0860)(this, arg1);
    }
    void nextInt()
    {
        ((void(*)(Random*))0x027E08CC)(this);
    }
    void nextInt(int arg1, int arg2)
    {
        ((void(*)(Random*,int,int))0x027E08E0)(this, arg1, arg2);
    }
    void nextFloat(float arg1)
    {
        ((void(*)(Random*,float))0x027E092C)(this, arg1);
    }
    void nextFloat(float arg1, float arg2)
    {
        ((void(*)(Random*,float,float))0x027E0978)(this, arg1, arg2);
    }
    void nextLong()
    {
        ((void(*)(Random*))0x027E09E0)(this);
    }
    void rollPercentageChance(int arg1)
    {
        ((void(*)(Random*,int))0x027E0A4C)(this, arg1);
    }
};
MC_CHECK_SIZE(Random, 0x18);

} // namespace mc
