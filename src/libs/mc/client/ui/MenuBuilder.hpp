#pragma once

#include "scene/UIScene_CreativeMenu.hpp"
#include <libs/mc/internal/std/vector.hpp>

namespace mc
{

template <typename T> class AbstractProperty;
template <typename T> class not_null_ptr;
class BannerPattern;
class Block;
class BlockState;
class DyeColor;
class Item;
class ItemInstance;
class Potion;

class MenuBuilder
{
public:
    mstd::vector<UIScene_CreativeMenu::ItemBuilder> *content;

    template <typename T>
    void ITEM_AUX(Block *arg1, AbstractProperty<char> const *arg2, char arg3);

    template <typename T>
    void ITEM_AUX(Item *arg1, char *arg2);

    void ITEM_BLOCKSTATE(BlockState const *arg1)
    {
        ((void(*)(MenuBuilder*,BlockState const*))0x02ECCD20)(this, arg1);
    }
    void FIREWORK(unsigned char arg1, int arg2, int arg3, bool arg4, bool arg5, int arg6)
    {
        ((void(*)(MenuBuilder*,unsigned char,int,int,bool,bool,int))0x02ECD1F4)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void ADD(not_null_ptr<ItemInstance> const &arg1)
    {
        ((void(*)(MenuBuilder*,not_null_ptr<ItemInstance> const&))0x02F0F424)(this, arg1);
    }
    void BANNER(DyeColor const *arg1, BannerPattern const *arg2)
    {
        ((void(*)(MenuBuilder*,DyeColor const*,BannerPattern const*))0x02F0FDF8)(this, arg1, arg2);
    }
    void POTION(Item *arg1, Potion *arg2)
    {
        ((void(*)(MenuBuilder*,Item*,Potion*))0x02F10680)(this, arg1, arg2);
    }
};

/*template <>
inline void MenuBuilder::ITEM_AUX<QuartzBlock::Variant *>(Block *arg1, AbstractProperty<char> const *arg2, char arg3)
{
    ((void(*)(MenuBuilder*,Block*,AbstractProperty<char> const*,char))0x02F0F560)(this, arg1, arg2, arg3);
}
template <>
inline void MenuBuilder::ITEM_AUX<PlanksBlock::Variant *>(Block *arg1, AbstractProperty<char> const *arg2, char arg3)
{
    ((void(*)(MenuBuilder*,Block*,AbstractProperty<char> const*,char))0x02F0F63C)(this, arg1, arg2, arg3);
}
template <>
inline void MenuBuilder::ITEM_AUX<DirtBlock::Variant *>(Block *arg1, AbstractProperty<char> const *arg2, char arg3)
{
    ((void(*)(MenuBuilder*,Block*,AbstractProperty<char> const*,char))0x02F0F718)(this, arg1, arg2, arg3);
}
template <>
inline void MenuBuilder::ITEM_AUX<StoneSlabBlock::Variant *>(Block *arg1, AbstractProperty<char> const *arg2, char arg3)
{
    ((void(*)(MenuBuilder*,Block*,AbstractProperty<char> const*,char))0x02F0F7F4)(this, arg1, arg2, arg3);
}
template <>
inline void MenuBuilder::ITEM_AUX<NewStoneSlabBlock::Variant *>(Block *arg1, AbstractProperty<char> const *arg2, char arg3)
{
    ((void(*)(MenuBuilder*,Block*,AbstractProperty<char> const*,char))0x02F0F8D0)(this, arg1, arg2, arg3);
}
template <>
inline void MenuBuilder::ITEM_AUX<PrismarineSlabBlock::Variant *>(Block *arg1, AbstractProperty<char> const *arg2, char arg3)
{
    ((void(*)(MenuBuilder*,Block*,AbstractProperty<char> const*,char))0x02F0F9AC)(this, arg1, arg2, arg3);
}
template <>
inline void MenuBuilder::ITEM_AUX<bool>(Block *arg1, AbstractProperty<char> const *arg2, char arg3)
{
    ((void(*)(MenuBuilder*,Block*,AbstractProperty<char> const*,char))0x02F0FA88)(this, arg1, arg2, arg3);
}
template <>
inline void MenuBuilder::ITEM_AUX<TallGrassBlock::Variant *>(Block *arg1, AbstractProperty<char> const *arg2, char arg3)
{
    ((void(*)(MenuBuilder*,Block*,AbstractProperty<char> const*,char))0x02F0FB64)(this, arg1, arg2, arg3);
}
template <>
inline void MenuBuilder::ITEM_AUX<FlowerBlock::Flower *>(Block *arg1, AbstractProperty<char> const *arg2, char arg3)
{
    ((void(*)(MenuBuilder*,Block*,AbstractProperty<char> const*,char))0x02F0FC40)(this, arg1, arg2, arg3);
}
template <>
inline void MenuBuilder::ITEM_AUX<DoublePlantBlock::Variant *>(Block *arg1, AbstractProperty<char> const *arg2, char arg3)
{
    ((void(*)(MenuBuilder*,Block*,AbstractProperty<char> const*,char))0x02F0FD1C)(this, arg1, arg2, arg3);
}
template <>
inline void MenuBuilder::ITEM_AUX<HugeMushroomBlock::Variant *>(Block *arg1, AbstractProperty<char> const *arg2, char arg3)
{
    ((void(*)(MenuBuilder*,Block*,AbstractProperty<char> const*,char))0x02F10390)(this, arg1, arg2, arg3);
}

template <>
inline void MenuBuilder::ITEM_AUX<FishFoodItem::Type>(Item *arg1, char *arg2)
{
    ((void(*)(MenuBuilder*,Item*,char*))0x02F10598)(this, arg1, arg2);
}*/

} // namespace mc
