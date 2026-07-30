#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCKillAura.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/entity/eINSTANCEOF.h>
#include <libs/mc/entity/eINSTANCEOF.h>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/world/gamemode/MultiPlayerGameMode.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundInteractPacket.hpp>
#include <utils/kernel.hpp>

#include <opend/ui/OpenD.h>

MCKillAura::MCKillAura(OpenD *opend)
    : OpenDToggleModule(opend, ("KillAura"), OPEN_D_MESSAGE_COMBAT_KILL_AURA, OPEN_D_TEXTURE_NULL),
      interval(100), prioritizeAngle(false), range(5.0f), angle(40.0f), speed(0.15f), heightOffset(-0.5f),
      attackPlayers(true), attackMobs(true), attackMonsters(true), attackNonLivingEntities(false)
{
}

void MCKillAura::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();

    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_KILL_AURA_PRIORITIZE_ANGLE], &prioritizeAngle);
    GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_KILL_AURA_DETECTION_RANGE], &range, 0.0f, 100.0f);
    GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_KILL_AURA_DETECTION_ANGLE], &angle, 0.0f, 180.0f);
    GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_KILL_AURA_HEIGHT_OFFSET], &heightOffset, -2.0f, 2.0f);
    GHUI::SliderInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_KILL_AURA_INTERVAL], &interval, 0, 1000, "%d ms");
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_MULTI_AURA_ATTACK_PLAYERS], &attackPlayers);
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_MULTI_AURA_ATTACK_MOBS], &attackMobs);
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_MULTI_AURA_ATTACK_MONSTERS], &attackMonsters);
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_MULTI_AURA_ATTACK_NON_LIVING_ENTITY], &attackNonLivingEntities);

    InsertConfig("prioritize_angle", prioritizeAngle);
    InsertConfig("detection_range", range);
    InsertConfig("detection_angle", angle);
    InsertConfig("height_offset", heightOffset);
    InsertConfig("interval", interval);
    InsertConfig("attack_players", attackPlayers);
    InsertConfig("attack_mobs", attackMobs);
    InsertConfig("attack_monsters", attackMonsters);
    InsertConfig("attack_non_living_entity", attackNonLivingEntities);
}

void MCKillAura::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);

    prioritizeAngle = GetConfig("prioritize_angle", false);
    range = GetConfig("detection_range", 5.0f);
    angle = GetConfig("detection_angle", 40.0f);
    heightOffset = GetConfig("height_offset", -0.5f);
    interval = GetConfig("interval", 5);
    attackPlayers = GetConfig("attack_players", true);
    attackMobs = GetConfig("attack_mobs", true);
    attackMonsters = GetConfig("attack_monsters", true);
    attackNonLivingEntities = GetConfig("attack_non_living_entity", false);
}

bool MCKillAura::IsValidTarget(mc_boost::shared_ptr<mc::Entity> entity, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me)
{
    if (entity.get() == me.get())
        return false;
    
    if (!mc::Entity::instanceof(entity.get(), mc::eLivingEntity))
        return attackNonLivingEntities;
    
    if (mc::Entity::instanceof(entity.get(), mc::ePlayer))
        return attackPlayers;
    
    if (mc::Entity::instanceof(entity.get(), mc::eMonster))
        return attackMonsters;
    
    if (mc::Entity::instanceof(entity.get(), mc::eMob))
        return attackMobs;
    
    return false;
}

void MCKillAura::Main()
{
    if (!IsEnable())
        return;
    
    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return;

    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;

    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;
    
    mc_boost::shared_ptr<mc::Entity> target = me->getClosestEntity(level->entities, range, angle * (M_PI / 180.0f), heightOffset, prioritizeAngle);

    if (!target || !target->invoke_isAttackable())
        return;
    
    if (!IsValidTarget(target, me))
        return;
    
    if (mc::Entity::instanceof(target, mc::eLivingEntity))
    {
        mc::LivingEntity *livingEntity = reinterpret_cast<mc::LivingEntity*>(target.get());
        float health = livingEntity->invoke_getHealth();
        if (health <= 0)
            return;
    }
    
    int64_t currentTime = mc::Minecraft::currentTimeMillis();
    
    if (currentTime - lastAttackTime >= interval)
    {
        minecraft->multiPlayerGameMode->attack(mc_boost::static_pointer_cast<mc::Player>(me), target);
        me->swing(mc::InteractionHand::MAIN_HAND);
        
        lastAttackTime = currentTime;
    }
}

#endif // MICRO_DIAMOND_ENABLED