#pragma once


namespace mstd
{

template <typename charT>
class basic_string;

using wstring = basic_string<wchar_t>;

} // namespace mstd

namespace mc_boost
{

template<typename T>
class shared_ptr;

} // namespace mc_boost

namespace mc
{

class ShulkerAttackGoal;
class ShulkerPeekGoal;
class Level;
class DifficultyInstance;
class MobGroupData;
class DamageSource;
class DataFixerUpper;
class CompoundTag;
class EntityDataAccessor_Base;
class BlockPos;
class Entity;
class EntityTooltipDataHolder;

class Shulker
{
public:
    class ShulkerAttackGoal
    {
    public:
        ShulkerAttackGoal(Shulker *arg1)
        {
            ((void(*)(ShulkerAttackGoal*,Shulker*))0x028BC9D8)(this, arg1);
        }
        bool canUse()
        {
            return ((bool(*)(ShulkerAttackGoal*))0x028C0810)(this);
        }
        void start()
        {
            ((void(*)(ShulkerAttackGoal*))0x028C0A58)(this);
        }
        void stop()
        {
            ((void(*)(ShulkerAttackGoal*))0x028C0A7C)(this);
        }
        void tick()
        {
            ((void(*)(ShulkerAttackGoal*))0x028C0A94)(this);
        }
        void getName()
        {
            ((void(*)(ShulkerAttackGoal*))0x028D1110)(this);
        } // NOTE: Arguments may be incorrect
        ~ShulkerAttackGoal()
        {
            ((void(*)(ShulkerAttackGoal*))0x028D11A8)(this);
        }
    };

    class ShulkerPeekGoal
    {
    public:
        ShulkerPeekGoal(Shulker *arg1)
        {
            ((void(*)(ShulkerPeekGoal*,Shulker*))0x028BCA6C)(this, arg1);
        }
        bool canUse()
        {
            return ((bool(*)(ShulkerPeekGoal*))0x028C0498)(this);
        }
        bool canContinueToUse()
        {
            return ((bool(*)(ShulkerPeekGoal*))0x028C05A4)(this);
        }
        void start()
        {
            ((void(*)(ShulkerPeekGoal*))0x028C0698)(this);
        }
        void stop()
        {
            ((void(*)(ShulkerPeekGoal*))0x028C0700)(this);
        }
        void tick()
        {
            ((void(*)(ShulkerPeekGoal*))0x028C0800)(this);
        }
        void getName()
        {
            ((void(*)(ShulkerPeekGoal*))0x028D1058)(this);
        } // NOTE: Arguments may be incorrect
        ~ShulkerPeekGoal()
        {
            ((void(*)(ShulkerPeekGoal*))0x028D10F0)(this);
        }
    };

    class ShulkerNearestAttackGoal
    {
    public:
        ShulkerNearestAttackGoal(Shulker *arg1)
        {
            ((void(*)(ShulkerNearestAttackGoal*,Shulker*))0x028BCAE8)(this, arg1);
        }
        bool canUse()
        {
            return ((bool(*)(ShulkerNearestAttackGoal*))0x028C1630)(this);
        }
        void getTargetSearchArea(double arg1)
        {
            ((void(*)(ShulkerNearestAttackGoal*,double))0x028C16A8)(this, arg1);
        }
        void getName()
        {
            ((void(*)(ShulkerNearestAttackGoal*))0x028D11C8)(this);
        } // NOTE: Arguments may be incorrect
        ~ShulkerNearestAttackGoal()
        {
            ((void(*)(ShulkerNearestAttackGoal*))0x028D1260)(this);
        }
    };

    class ShulkerDefenseAttackGoal
    {
    public:
        ShulkerDefenseAttackGoal(Shulker *arg1)
        {
            ((void(*)(ShulkerDefenseAttackGoal*,Shulker*))0x028BCB7C)(this, arg1);
        }
        bool canUse()
        {
            return ((bool(*)(ShulkerDefenseAttackGoal*))0x028C1824)(this);
        }
        void getTargetSearchArea(double arg1)
        {
            ((void(*)(ShulkerDefenseAttackGoal*,double))0x028C1890)(this, arg1);
        }
        void getName()
        {
            ((void(*)(ShulkerDefenseAttackGoal*))0x028D12CC)(this);
        } // NOTE: Arguments may be incorrect
        ~ShulkerDefenseAttackGoal()
        {
            ((void(*)(ShulkerDefenseAttackGoal*))0x028D1364)(this);
        }
    };

    class ShulkerBodyControl
    {
    public:
        ShulkerBodyControl(Shulker *arg1)
        {
            ((void(*)(ShulkerBodyControl*,Shulker*))0x028BD140)(this, arg1);
        }
        void clientTick()
        {
            ((void(*)(ShulkerBodyControl*))0x028C0494)(this);
        }
        ~ShulkerBodyControl()
        {
            ((void(*)(ShulkerBodyControl*))0x028D1038)(this);
        }
    };

    enum class MoverType
    {
    };

    static void create(Level *arg1)
    {
        ((void(*)(Level*))0x023E5A74)(arg1);
    }
    static void staticCtor()
    {
        ((void(*)())0x028BC410)();
    }
    Shulker(Level *arg1)
    {
        ((void(*)(Shulker*,Level*))0x028BC7B8)(this, arg1);
    }
    void finalizeMobSpawn(DifficultyInstance const &arg1, MobGroupData *arg2, const mstd::wstring &arg3)
    {
        ((void(*)(Shulker*,DifficultyInstance const&,MobGroupData*,const mstd::wstring&))0x028BC8E0)(this, arg1, arg2, arg3);
    }
    void registerGoals()
    {
        ((void(*)(Shulker*))0x028BCC44)(this);
    }
    void makeStepSound()
    {
        ((void(*)(Shulker*))0x028BCE2C)(this);
    }
    void getSoundSource()
    {
        ((void(*)(Shulker*))0x028BCE34)(this);
    }
    void getAmbientSound()
    {
        ((void(*)(Shulker*))0x028BCE3C)(this);
    }
    bool isClosed()
    {
        return ((bool(*)(Shulker*))0x028BCE48)(this);
    }
    void playAmbientSound()
    {
        ((void(*)(Shulker*))0x028BCE7C)(this);
    }
    void getDeathSound()
    {
        ((void(*)(Shulker*))0x028BCED0)(this);
    }
    void getHurtSound(DamageSource const *arg1)
    {
        ((void(*)(Shulker*,DamageSource const*))0x028BCEDC)(this, arg1);
    }
    void defineSynchedData()
    {
        ((void(*)(Shulker*))0x028BCF30)(this);
    }
    void registerAttributes()
    {
        ((void(*)(Shulker*))0x028BD0D4)(this);
    }
    void createBodyControl()
    {
        ((void(*)(Shulker*))0x028BD1C0)(this);
    }
    static void addDataWalkers(DataFixerUpper *arg1)
    {
        ((void(*)(DataFixerUpper*))0x028BD1D8)(arg1);
    }
    void readAdditionalSaveData(CompoundTag *arg1)
    {
        ((void(*)(Shulker*,CompoundTag*))0x028BD1F4)(this, arg1);
    }
    void addAdditonalSaveData(CompoundTag *arg1)
    {
        ((void(*)(Shulker*,CompoundTag*))0x028BD9F0)(this, arg1);
    }
    void tick()
    {
        ((void(*)(Shulker*))0x028BDE70)(this);
    }
    void move(MoverType arg1, double arg2, double arg3, double arg4, bool arg5)
    {
        ((void(*)(Shulker*,MoverType,double,double,double,bool))0x028BF060)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void setPos(double arg1, double arg2, double arg3)
    {
        ((void(*)(Shulker*,double,double,double))0x028BF088)(this, arg1, arg2, arg3);
    }
    void getRidingHeight()
    {
        ((void(*)(Shulker*))0x028BF230)(this);
    }
    void teleportSomewhere()
    {
        ((void(*)(Shulker*))0x028BF23C)(this);
    }
    void aiStep()
    {
        ((void(*)(Shulker*))0x028BF9D0)(this);
    }
    void onSyncedDataUpdated(EntityDataAccessor_Base const *arg1)
    {
        ((void(*)(Shulker*,EntityDataAccessor_Base const*))0x028BFA30)(this, arg1);
    }
    void hurt(DamageSource const *arg1, float arg2)
    {
        ((void(*)(Shulker*,DamageSource const*,float))0x028BFBF8)(this, arg1, arg2);
    }
    void getCollideBox()
    {
        ((void(*)(Shulker*))0x028BFE84)(this);
    }
    void getAttachFace()
    {
        ((void(*)(Shulker*))0x028BFED8)(this);
    }
    void getAttachPosition()
    {
        ((void(*)(Shulker*))0x028BFF58)(this);
    }
    void setAttachPosition(BlockPos *arg1)
    {
        ((void(*)(Shulker*,BlockPos*))0x028BFFD8)(this, arg1);
    }
    void getRawPeekAmount()
    {
        ((void(*)(Shulker*))0x028C0068)(this);
    }
    void setRawPeekAmount(int arg1)
    {
        ((void(*)(Shulker*,int))0x028C00E8)(this, arg1);
    }
    void getClientPeekAmount(float arg1)
    {
        ((void(*)(Shulker*,float))0x028C0290)(this, arg1);
    }
    void getClientSideTeleportInterpolation()
    {
        ((void(*)(Shulker*))0x028C02A4)(this);
    }
    void getOldAttachPosition()
    {
        ((void(*)(Shulker*))0x028C02AC)(this);
    }
    void getEyeHeight()
    {
        ((void(*)(Shulker*))0x028C02B4)(this);
    }
    void getMaxHeadXRot()
    {
        ((void(*)(Shulker*))0x028C02C0)(this);
    }
    void getMaxHeadYRot()
    {
        ((void(*)(Shulker*))0x028C02C8)(this);
    }
    void push(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Shulker*,mc_boost::shared_ptr<Entity>))0x028C02D0)(this, arg1);
    }
    void getPickRadius()
    {
        ((void(*)(Shulker*))0x028C02D4)(this);
    }
    bool hasValidInterpolationPositions()
    {
        return ((bool(*)(Shulker*))0x028C02E0)(this);
    }
    void getDefaultLootTable()
    {
        ((void(*)(Shulker*))0x028C0334)(this);
    }
    void getColor()
    {
        ((void(*)(Shulker*))0x028C0340)(this);
    }
    void GetInteractTooltip(EntityTooltipDataHolder const &arg1)
    {
        ((void(*)(Shulker*,EntityTooltipDataHolder const&))0x028C03D0)(this, arg1);
    }
    ~Shulker()
    {
        ((void(*)(Shulker*))0x028CE080)(this);
    }
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x028D1028)();
    }
};

} // namespace mc
