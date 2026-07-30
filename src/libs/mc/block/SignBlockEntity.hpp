#pragma once

#include <libs/mc/internal/std/string.hpp>
#include "BlockEntity.hpp"

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc
{

class CompoundTag;
class Level;
class Player;

class SignBlockEntity : public BlockEntity
{
public:
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    mstd::wstring line1; 
    mstd::wstring line2;
    mstd::wstring line3;
    mstd::wstring line4;
    unsigned int field_0xC8;
    unsigned int field_0xCC;

    SignBlockEntity()
    {
        ((void(*)(SignBlockEntity*))0x028DDC10)(this);
    }
    ~SignBlockEntity()
    {
        ((void(*)(SignBlockEntity*))0x02913574)(this);
    }
    static void create()
    {
        ((void(*)())0x021A4A40)();
    }
    void setUniqueId()
    {
        ((void(*)(SignBlockEntity*))0x028DDB54)(this);
    }
    void SetMessage(int arg1, const mstd::wstring &arg2)
    {
        ((void(*)(SignBlockEntity*,int,const mstd::wstring&))0x02913680)(this, arg1, arg2);
    }
    bool IsVerified()
    {
        return ((bool(*)(SignBlockEntity*))0x029136E4)(this);
    }
    void SetVerified(bool arg1)
    {
        ((void(*)(SignBlockEntity*,bool))0x029136EC)(this, arg1);
    }
    bool IsCensored()
    {
        return ((bool(*)(SignBlockEntity*))0x029136F4)(this);
    }
    void SetCensored(bool arg1)
    {
        ((void(*)(SignBlockEntity*,bool))0x029136FC)(this, arg1);
    }
    void setCreatedByRestrictedPlayer(bool arg1)
    {
        ((void(*)(SignBlockEntity*,bool))0x02913704)(this, arg1);
    }
    void wasCreatedByRestrictedPlayer()
    {
        ((void(*)(SignBlockEntity*))0x0291370C)(this);
    }
    void wasCreatedByHostPlayer()
    {
        ((void(*)(SignBlockEntity*))0x02913714)(this);
    }
    void setCreatedByHostPlayer(bool arg1)
    {
        ((void(*)(SignBlockEntity*,bool))0x0291371C)(this, arg1);
    }
    void tick()
    {
        ((void(*)(SignBlockEntity*))0x02913724)(this);
    }
    void save(CompoundTag *arg1)
    {
        ((void(*)(SignBlockEntity*,CompoundTag*))0x02913734)(this, arg1);
    }
    void setLevelForLoading(Level *arg1)
    {
        ((void(*)(SignBlockEntity*,Level*))0x02913C30)(this, arg1);
    }
    void load(CompoundTag *arg1)
    {
        ((void(*)(SignBlockEntity*,CompoundTag*))0x02913C40)(this, arg1);
    }
    void getUpdatePacket()
    {
        ((void(*)(SignBlockEntity*))0x029144B8)(this);
    }
    void getUpdateTag()
    {
        ((void(*)(SignBlockEntity*))0x02914900)(this);
    }
    void onlyOpCanSetNbt()
    {
        ((void(*)(SignBlockEntity*))0x02914978)(this);
    }
    void setCreatedPlayer(const mstd::wstring &arg1)
    {
        ((void(*)(SignBlockEntity*,const mstd::wstring&))0x02914980)(this, arg1);
    }
    void getCreatedPlayerUUID()
    {
        ((void(*)(SignBlockEntity*))0x0291499C)(this);
    }
    static void StringVerifyCallback(void *arg1, void *arg2)
    {
        ((void(*)(void*,void*))0x02914AA0)(arg1, arg2);
    }
    void setChanged()
    {
        ((void(*)(SignBlockEntity*))0x02914F68)(this);
    }
    void clone()
    {
        ((void(*)(SignBlockEntity*))0x02914F80)(this);
    }
    void executeClickCommands(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(SignBlockEntity*,mc_boost::shared_ptr<Player>))0x02915610)(this, arg1);
    }
    void getUniqueId()
    {
        ((void(*)(SignBlockEntity*))0x02915618)(this);
    }
    void setTextCacheIndex(int arg1)
    {
        ((void(*)(SignBlockEntity*,int))0x02915620)(this, arg1);
    }
    void getTextCacheIndex()
    {
        ((void(*)(SignBlockEntity*))0x02915628)(this);
    }
    void disableTextCache()
    {
        ((void(*)(SignBlockEntity*))0x02915630)(this);
    }
    void getTextCacheEnabled()
    {
        ((void(*)(SignBlockEntity*))0x0291563C)(this);
    }
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x0297BF48)();
    }
};

}
