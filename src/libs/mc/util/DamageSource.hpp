#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/network/packet/clientbound/ClientboundChatPacket.hpp>

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc
{

class Arrow;
class DamageSource;
class Entity;
class EntityDamageSource;
class Explosion;
class Fireball;
class IndirectEntityDamageSource;
class LivingEntity;
class Player;
class ServerPlayer;
class ThrownTrident;
class Vec3;

} // namespace mc

namespace mc_vtbl
{

struct VTable_DamageSource_Functions
{
    MC_VFUNC(void, mc::DamageSource, __dt__Fv, bool);
    MC_VFUNC(void, mc::DamageSource, getDirectEntity__CFv, mc_boost::shared_ptr<mc::Entity>&);
    MC_VFUNC(void, mc::DamageSource, getEntity__CFv, mc_boost::shared_ptr<mc::Entity>&);
    MC_VFUNC(void, mc::DamageSource, scalesWithDifficulty__CFv);
    MC_VFUNC(void, mc::DamageSource, getDeathMessagePacket__CFQ2_5boost33shared_ptr__tm__15_12LivingEntity, mc_boost::shared_ptr<mc::LivingEntity>);
    MC_VFUNC(mc::Vec3*, mc::DamageSource, getSourcePosition__CFv);
    MC_VFUNC(mc::DamageSource*, mc::DamageSource, GetBaseDamageSource__CFv);
    MC_VFUNC(mc::DamageSource*, mc::DamageSource, copy__CFv);
};

struct VTable_DamageSource : public mc_ghs::VTable, public VTable_DamageSource_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class DamageSource
{
public:
    ClientboundChatPacket::EChatPacketMessage field_0x0;
    ClientboundChatPacket::EChatPacketMessage field_0x4;
    bool m_isBypassArmor;
    bool m_isBypassInvul;
    bool m_isBypassGraceInvul;
    bool m_isBypassMagic;
    float exhaustion;
    bool m_isFire;
    bool m_isProjectile;
    bool m_scalesWithDifficulty;
    bool m_isMagic;
    bool m_isExplosion;
    bool m_isFireProjectile;
    bool field_0x16;
    bool field_0x17;
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_DamageSource *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_DamageSource*>(vtable);
    }

    bool equals(DamageSource const *arg1)
    {
        return ((bool(*)(DamageSource*,DamageSource const*))0x0224E7C8)(this, arg1);
    }
    static void CreateMobAttack(mc_boost::shared_ptr<LivingEntity> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<LivingEntity>))0x022527D0)(arg1);
    }
    void setProjectile()
    {
        ((void(*)(DamageSource*))0x022528D4)(this);
    }
    static IndirectEntityDamageSource *CreateIndirectMobAttack(mc_boost::shared_ptr<Entity> const &arg1, mc_boost::shared_ptr<LivingEntity> const &arg2, bool arg3)
    {
        return ((IndirectEntityDamageSource*(*)(mc_boost::shared_ptr<Entity> const&,mc_boost::shared_ptr<LivingEntity> const&,bool))0x022528E0)(arg1, arg2, arg3);
    }
    static EntityDamageSource *CreatePlayerAttack(mc_boost::shared_ptr<Player> arg1)
    {
        return ((EntityDamageSource*(*)(mc_boost::shared_ptr<Player>))0x02252AC4)(arg1);
    }
    void setIsFireProjectile()
    {
        ((void(*)(DamageSource*))0x02252BC8)(this);
    }
    static void CreateArrow(mc_boost::shared_ptr<Arrow> arg1, mc_boost::shared_ptr<Entity> arg2, bool arg3)
    {
        ((void(*)(mc_boost::shared_ptr<Arrow>,mc_boost::shared_ptr<Entity>,bool))0x02252BD4)(arg1, arg2, arg3);
    }
    static void CreateTrident(mc_boost::shared_ptr<ThrownTrident> arg1, mc_boost::shared_ptr<Entity> arg2)
    {
        ((void(*)(mc_boost::shared_ptr<ThrownTrident>,mc_boost::shared_ptr<Entity>))0x02252DC8)(arg1, arg2);
    }
    void setIsFire()
    {
        ((void(*)(DamageSource*))0x02252F94)(this);
    }
    static void CreateFireball(mc_boost::shared_ptr<Fireball> arg1, mc_boost::shared_ptr<Entity> arg2)
    {
        ((void(*)(mc_boost::shared_ptr<Fireball>,mc_boost::shared_ptr<Entity>))0x02252FA0)(arg1, arg2);
    }
    static void CreateThrown(mc_boost::shared_ptr<Entity> arg1, mc_boost::shared_ptr<Entity> arg2)
    {
        ((void(*)(mc_boost::shared_ptr<Entity>,mc_boost::shared_ptr<Entity>))0x02253350)(arg1, arg2);
    }
    void setMagic()
    {
        ((void(*)(DamageSource*))0x0225351C)(this);
    }
    void bypassArmor()
    {
        ((void(*)(DamageSource*))0x02253528)(this);
    }
    static void CreateIndirectMagic(mc_boost::shared_ptr<Entity> arg1, mc_boost::shared_ptr<Entity> arg2, DamageSource const *arg3)
    {
        ((void(*)(mc_boost::shared_ptr<Entity>,mc_boost::shared_ptr<Entity>,DamageSource const*))0x02253540)(arg1, arg2, arg3);
    }
    static DamageSource *CreateThorns(mc_boost::shared_ptr<Entity> arg1)
    {
        return ((DamageSource*(*)(mc_boost::shared_ptr<Entity>))0x02253980)(arg1);
    }
    void setExplosion()
    {
        ((void(*)(DamageSource*))0x02253AA4)(this);
    }
    void setScalesWithDifficulty()
    {
        ((void(*)(DamageSource*))0x02253AB0)(this);
    }
    static DamageSource *__ct(DamageSource *ptr, ClientboundChatPacket::EChatPacketMessage arg2, ClientboundChatPacket::EChatPacketMessage arg3)
    {
        return ((DamageSource*(*)(DamageSource*,ClientboundChatPacket::EChatPacketMessage,ClientboundChatPacket::EChatPacketMessage))0x02253ABC)(ptr, arg2, arg3);
    }
    static DamageSource *CreateExplosion(Explosion *arg1)
    {
        return ((DamageSource*(*)(Explosion*))0x02253B7C)(arg1);
    }
    static DamageSource *CreateExplosion(mc_boost::shared_ptr<LivingEntity> const &arg1)
    {
        return ((DamageSource*(*)(mc_boost::shared_ptr<LivingEntity> const&))0x02254388)(arg1);
    }
    void getDirectEntity(mc_boost::shared_ptr<Entity> &result)
    {
        ((void(*)(DamageSource*,mc_boost::shared_ptr<Entity>&))0x02254508)(this, result);
    }
    void getEntity(mc_boost::shared_ptr<Entity> &result)
    {
        ((void(*)(DamageSource*,mc_boost::shared_ptr<Entity>&))0x02254518)(this, result);
    }
    bool isProjectile()
    {
        return ((bool(*)(DamageSource*))0x02254564)(this);
    }
    bool isExplosion()
    {
        return ((bool(*)(DamageSource*))0x0225456C)(this);
    }
    bool isFireProjectile()
    {
        return ((bool(*)(DamageSource*))0x02254574)(this);
    }
    bool isBypassArmor()
    {
        return ((bool(*)(DamageSource*))0x0225457C)(this);
    }
    float getFoodExhaustion()
    {
        return ((float(*)(DamageSource*))0x02254584)(this);
    }
    bool isBypassInvul()
    {
        return ((bool(*)(DamageSource*))0x0225458C)(this);
    }
    bool isBypassGraceInvul()
    {
        return ((bool(*)(DamageSource*))0x02254594)(this);
    }
    bool isBypassMagic()
    {
        return ((bool(*)(DamageSource*))0x0225459C)(this);
    }
    bool isMagic()
    {
        return ((bool(*)(DamageSource*))0x022545A4)(this);
    }
    bool scalesWithDifficulty()
    {
        return ((bool(*)(DamageSource*))0x022545AC)(this);
    }
    void sendDamageIndicatorUpdate(mc_boost::shared_ptr<ServerPlayer> arg1)
    {
        ((void(*)(DamageSource*,mc_boost::shared_ptr<ServerPlayer>))0x022545B4)(this, arg1);
    }
    void getDeathMessagePacket(mc_boost::shared_ptr<LivingEntity> arg1)
    {
        ((void(*)(DamageSource*,mc_boost::shared_ptr<LivingEntity>))0x022550DC)(this, arg1);
    }
    bool isFire()
    {
        return ((bool(*)(DamageSource*))0x02255AA8)(this);
    }
    ClientboundChatPacket::EChatPacketMessage getMsgId()
    {
        return ((ClientboundChatPacket::EChatPacketMessage(*)(DamageSource*))0x02255AB0)(this);
    }
    bool isCreativePlayer()
    {
        return ((bool(*)(DamageSource*))0x02255AB8)(this);
    }
    Vec3 *getSourcePosition()
    {
        return ((Vec3*(*)(DamageSource*))0x02255CB0)(this);
    }
    DamageSource *GetBaseDamageSource()
    {
        return ((DamageSource*(*)(DamageSource*))0x02255CB8)(this);
    }
    static DamageSource *__ct(DamageSource *ptr, DamageSource const &arg2)
    {
        return ((DamageSource*(*)(DamageSource*,DamageSource const&))0x02255CBC)(ptr, arg2);
    }
    DamageSource *copy()
    {
        return ((DamageSource*(*)(DamageSource*))0x02255D7C)(this);
    }
    void bypassInvul()
    {
        ((void(*)(DamageSource*))0x02255D94)(this);
    }
    void bypassGraceInvul()
    {
        ((void(*)(DamageSource*))0x02255DA0)(this);
    }
    void bypassMagic()
    {
        ((void(*)(DamageSource*))0x02255DAC)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(DamageSource*,bool))0x02282B40)(this, disposing);
    }

    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    void invoke_getDirectEntity(mc_boost::shared_ptr<Entity> &arg1) { getVTable()->getDirectEntity__CFv(this, arg1); }
    void invoke_getEntity(mc_boost::shared_ptr<Entity> &arg1) { getVTable()->getEntity__CFv(this, arg1); }
    void invoke_scalesWithDifficulty() { getVTable()->scalesWithDifficulty__CFv(this); }
    void invoke_getDeathMessagePacket(mc_boost::shared_ptr<LivingEntity> arg1) { getVTable()->getDeathMessagePacket__CFQ2_5boost33shared_ptr__tm__15_12LivingEntity(this, arg1); }
    Vec3 *invoke_getSourcePosition() { return getVTable()->getSourcePosition__CFv(this); }
    DamageSource *invoke_GetBaseDamageSource() { return getVTable()->GetBaseDamageSource__CFv(this); }
    DamageSource *invoke_copy() { return getVTable()->copy__CFv(this); }
};
MC_CHECK_SIZE(DamageSource, 0x1C);

} // namespace mc
