#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/std/vector.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include "Container.hpp"

namespace net_minecraft_world { class ContainerListener; }

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc
{

class SimpleContainer;
class Container;
class Player;

} // namespace mc

namespace mc_vtbl
{

struct VTable_SimpleContainer_Functions
{
    MC_VFUNC(void, mc::SimpleContainer, __dt__Fv, bool);
    MC_VFUNC(void, mc::SimpleContainer, addListener__FPQ2_19net_minecraft_world17ContainerListener);
    MC_VFUNC(void, mc::SimpleContainer, removeListener__FPQ2_19net_minecraft_world17ContainerListener);
    MC_VFUNC(void, mc::SimpleContainer, getItem__FUi, mc_boost::shared_ptr<mc::ItemInstance>&, unsigned int);
    MC_VFUNC(void, mc::SimpleContainer, removeItem__FUii);
    MC_VFUNC(void, mc::SimpleContainer, addItem__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::SimpleContainer, removeItemNoUpdate__Fi);
    MC_VFUNC(void, mc::SimpleContainer, setItem__FUi35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::SimpleContainer, getContainerSize__Fv);
    MC_VFUNC(void, mc::SimpleContainer, isEmpty__Fv);
    MC_VFUNC(void, mc::SimpleContainer, getName__Fv);
    MC_VFUNC(void, mc::SimpleContainer, getCustomName__Fv);
    MC_VFUNC(void, mc::SimpleContainer, hasCustomName__Fv);
    MC_VFUNC(void, mc::SimpleContainer, setCustomName__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w);
    MC_VFUNC(void, mc::SimpleContainer, getDisplayName__Fv);
    MC_VFUNC(void, mc::SimpleContainer, getMaxStackSize__Fv);
    MC_VFUNC(void, mc::SimpleContainer, setChanged__Fv);
    MC_VFUNC(void, mc::SimpleContainer, stillValid__FQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::SimpleContainer, startOpen__FQ2_5boost25shared_ptr__tm__8_6Player, mc_boost::shared_ptr<mc::Player>);
    MC_VFUNC(void, mc::SimpleContainer, stopOpen__FQ2_5boost25shared_ptr__tm__8_6Player, mc_boost::shared_ptr<mc::Player>);
    MC_VFUNC(void, mc::SimpleContainer, canPlaceItem__Fi35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::SimpleContainer, getContainerData__Fi);
    MC_VFUNC(void, mc::SimpleContainer, setContainerData__FiT1);
    MC_VFUNC(void, mc::SimpleContainer, getContainerDataCount__Fv);
    MC_VFUNC(void, mc::SimpleContainer, clearContent__Fv);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4____dt__15SimpleContainerFv);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__getContainerSize__15SimpleContainerFv);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__isEmpty__15SimpleContainerFv);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__getItem__15SimpleContainerFUi);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__removeItem__15SimpleContainerFUii);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__removeItemNoUpdate__15SimpleContainerFi);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__setItem__15SimpleContainerFUi35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__getMaxStackSize__15SimpleContainerFv);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__setChanged__15SimpleContainerFv);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__stillValid__15SimpleContainerFQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__startOpen__15SimpleContainerFQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__stopOpen__15SimpleContainerFQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__canPlaceItem__15SimpleContainerFi35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__getContainerData__15SimpleContainerFi);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__setContainerData__15SimpleContainerFiT1);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__getContainerDataCount__15SimpleContainerFv);
    MC_VFUNC(void, mc::SimpleContainer, __ghs_thunk__xffffffa4__clearContent__15SimpleContainerFv);
};

struct VTable_SimpleContainer : public mc_ghs::VTable, public VTable_SimpleContainer_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class SimpleContainer
{
public:
    unsigned int field_0x0;
    mstd::wstring customName;
    unsigned int containerSize;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    mstd::vector<net_minecraft_world::ContainerListener*> listeners;
    bool m_hasCustomName;
    bool field_0x49;
    bool field_0x4A;
    bool field_0x4B;
    mc_ghs::VTable *vtable;
    unsigned int field_0x50;
    unsigned int field_0x54;
    unsigned int field_0x58;
    Container container;

    mc_boost::shared_ptr<SimpleContainer> toShared()
    {
        mc_boost::shared_ptr<SimpleContainer> result;
        ((void(*)(mc_boost::shared_ptr<SimpleContainer>&,SimpleContainer*))0x03065EE0)(result, this); // __CPR86____ct__tm__18_15SimpleContainer__Q2_5boost36shared_ptr__tm__J10JFPZ1_2Z
        return result;
    }

    mc_vtbl::VTable_SimpleContainer *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_SimpleContainer*>(vtable);
    }

    void startOpen(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(SimpleContainer*,mc_boost::shared_ptr<Player>))0x023039FC)(this, arg1);
    }
    void stopOpen(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(SimpleContainer*,mc_boost::shared_ptr<Player>))0x02303A00)(this, arg1);
    }
    void getName(mstd::wstring &name)
    {
        ((void(*)(SimpleContainer*,mstd::wstring&))0x028DC570)(this, name);
    }
    void getCustomName(mstd::wstring &name)
    {
        ((void(*)(SimpleContainer*,mstd::wstring&))0x028DC6BC)(this, name);
    }
    bool hasCustomName()
    {
        return ((bool(*)(SimpleContainer*))0x028DC800)(this);
    }
    void getDisplayName(mstd::wstring &name)
    {
        ((void(*)(SimpleContainer*,mstd::wstring&))0x028DC81C)(this, name);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(SimpleContainer*,bool))0x028DC894)(this, disposing);
    }
    int getContainerSize()
    {
        return ((int(*)(SimpleContainer*))0x028DCA5C)(this);
    }
    bool isEmpty()
    {
        return ((bool(*)(SimpleContainer*))0x028DCA78)(this);
    }
    void getItem(mc_boost::shared_ptr<ItemInstance> &result, unsigned int slot)
    {
        ((void(*)(SimpleContainer*,mc_boost::shared_ptr<ItemInstance>&,unsigned int))0x028DCB78)(this, result, slot);
    }
    // クラッシュする可能性高
    void removeItem(unsigned int slot, int unk_i0 = 1)
    {
        ((void(*)(SimpleContainer*,unsigned int,int))0x028DCD18)(this, slot, unk_i0);
    }
    void removeItemNoUpdate(int arg1)
    {
        ((void(*)(SimpleContainer*,int))0x028DCFC4)(this, arg1);
    }
    void setItem(unsigned int arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        ((void(*)(SimpleContainer*,unsigned int,mc_boost::shared_ptr<ItemInstance>))0x028DD3C8)(this, arg1, arg2);
    }
    int getMaxStackSize()
    {
        return ((int(*)(SimpleContainer*))0x028DD624)(this);
    }
    void setChanged()
    {
        ((void(*)(SimpleContainer*))0x028DD7BC)(this);
    }
    void stillValid(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(SimpleContainer*,mc_boost::shared_ptr<Player>))0x028DD85C)(this, arg1);
    }
    bool canPlaceItem(int arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        return ((bool(*)(SimpleContainer*,int,mc_boost::shared_ptr<ItemInstance>))0x028DD8A0)(this, arg1, arg2);
    }
    int getContainerData(int arg1)
    {
        return ((int(*)(SimpleContainer*,int))0x028DD8BC)(this, arg1);
    }
    void setContainerData(int arg1, int arg2)
    {
        ((void(*)(SimpleContainer*,int,int))0x028DD8D8)(this, arg1, arg2);
    }
    int getContainerDataCount()
    {
        return ((int(*)(SimpleContainer*))0x028DD8F0)(this);
    }
    void clearContent()
    {
        ((void(*)(SimpleContainer*))0x028DD90C)(this);
    }
    void _init(int arg1, const mstd::wstring &arg2, bool arg3, int arg4)
    {
        ((void(*)(SimpleContainer*,int,const mstd::wstring&,bool,int))0x028F3488)(this, arg1, arg2, arg3, arg4);
    }
    static SimpleContainer *__ct(SimpleContainer *ptr, int arg2, const mstd::wstring &arg3, bool arg4, int arg5)
    {
        return ((SimpleContainer*(*)(SimpleContainer*,int,const mstd::wstring&,bool,int))0x028F3850)(ptr, arg2, arg3, arg4, arg5);
    }
#if 0 // 本当は上が正しいはずだけど下で問題なく動作
    static SimpleContainer *__ct(SimpleContainer *ptr, const mstd::wstring &arg2, int arg3)
    {
        return ((SimpleContainer*(*)(SimpleContainer*,const mstd::wstring&,int))0x028F39DC)(ptr, arg2, arg3);
    }
#else
    static SimpleContainer *__ct(SimpleContainer *ptr, int arg1, int arg2, const mstd::wstring &arg3, int arg4)
    {
        return ((SimpleContainer*(*)(SimpleContainer*,int,int,const mstd::wstring&,int))0x028F39DC)(ptr, arg1, arg2, arg3, arg4);
    }
#endif
    void addListener(net_minecraft_world::ContainerListener *arg1)
    {
        ((void(*)(SimpleContainer*,net_minecraft_world::ContainerListener*))0x028F4100)(this, arg1);
    }
    void removeListener(net_minecraft_world::ContainerListener *arg1)
    {
        ((void(*)(SimpleContainer*,net_minecraft_world::ContainerListener*))0x028F41A4)(this, arg1);
    }
    void addItem(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(SimpleContainer*,mc_boost::shared_ptr<ItemInstance>))0x028F4200)(this, arg1);
    }
    void setCustomName(const mstd::wstring &arg1)
    {
        ((void(*)(SimpleContainer*,const mstd::wstring&))0x028F4D20)(this, arg1);
    }
};
// MC_CHECK_SIZE(SimpleContainer, 0x64); // FIXME: サイズが合いません4バイトオーバー

} // namespace mc
