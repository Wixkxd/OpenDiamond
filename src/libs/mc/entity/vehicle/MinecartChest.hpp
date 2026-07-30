#pragma once

#include "Minecart.hpp"


namespace mc_boost
{

template<typename T>
class shared_ptr;

} // namespace mc_boost

namespace mc
{

class Level;
class Player;
class Inventory;
class DataFixerUpper;
class DamageSource;

class MinecartChest : public Minecart
{
public:
    // MinecartChest(Level *arg1, double arg2, double arg3, double arg4)
    // {
    //     ((void(*)(MinecartChest*,Level*,double,double,double))0x02653034)(this, arg1, arg2, arg3, arg4);
    // }
    // MinecartChest(Level *arg1)
    // {
    //     ((void(*)(MinecartChest*,Level*))0x0266F9D0)(this, arg1);
    // }
    ~MinecartChest()
    {
        ((void(*)(MinecartChest*))0x026191CC)(this);
    }
    static void create(Level *arg1)
    {
        ((void(*)(Level*))0x023E6430)(arg1);
    }
    void getContainerSize()
    {
        ((void(*)(MinecartChest*))0x026192CC)(this);
    }
    void createMenu(mc_boost::shared_ptr<Inventory> arg1, mc_boost::shared_ptr<Player> arg2)
    {
        ((void(*)(MinecartChest*,mc_boost::shared_ptr<Inventory>,mc_boost::shared_ptr<Player>))0x026193B8)(this, arg1, arg2);
    }
    void getTypeId(bool arg1)
    {
        ((void(*)(MinecartChest*,bool))0x02619874)(this, arg1);
    }
    static void addDataWalkers(DataFixerUpper *arg1)
    {
        ((void(*)(DataFixerUpper*))0x0266F9B4)(arg1);
    }
    void getContainerType()
    {
        ((void(*)(MinecartChest*))0x0266FB58)(this);
    }
    void destroy(DamageSource const *arg1)
    {
        ((void(*)(MinecartChest*,DamageSource const*))0x0266FB60)(this, arg1);
    }
    void getType()
    {
        ((void(*)(MinecartChest*))0x0266FC94)(this);
    }
    void getDefaultDisplayBlockState()
    {
        ((void(*)(MinecartChest*))0x0266FCA0)(this);
    }
    void getDefaultDisplayOffset()
    {
        ((void(*)(MinecartChest*))0x0266FD68)(this);
    }
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x026C4EB8)();
    }
};

} // namespace mc
