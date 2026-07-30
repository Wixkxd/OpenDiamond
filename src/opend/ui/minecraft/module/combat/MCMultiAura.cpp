#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCMultiAura.h"

#include <opend/ui/OpenD.h>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/eINSTANCEOF.h>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/world/gamemode/MultiPlayerGameMode.hpp>
#include <libs/mc/entity/Monster.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundInteractPacket.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/Tesselator.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>


MCMultiAura::MCMultiAura(OpenD *opend)
    : OpenDToggleModule(opend, ("MultiAura"), OPEN_D_MESSAGE_COMBAT_MULTI_AURA, OPEN_D_TEXTURE_NULL),
      interval(100), maxDistance(9.0),
      attackPlayers(true), attackMobs(true), attackMonsters(true), attackNonLivingEntities(false)
{
}

void MCMultiAura::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();
    GHUI::SliderInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_MULTI_AURA_INTERVAL], &interval, 0, 1000, "%d ms");
    GHUI::SliderDouble(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_MULTI_AURA_MAX_DISTANCE], &maxDistance, 0.0, 9.0, "%.1f blocks");
    maxDistanceSliderActive = GHUI::IsItemActive();
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_MULTI_AURA_ATTACK_PLAYERS], &attackPlayers);
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_MULTI_AURA_ATTACK_MOBS], &attackMobs);
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_MULTI_AURA_ATTACK_MONSTERS], &attackMonsters);
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_MULTI_AURA_ATTACK_NON_LIVING_ENTITY], &attackNonLivingEntities);

    InsertConfig("interval", interval);
    InsertConfig("max_distance", maxDistance);
    InsertConfig("attack_players", attackPlayers);
    InsertConfig("attack_mobs", attackMobs);
    InsertConfig("attack_monsters", attackMonsters);
    InsertConfig("attack_non_living_entity", attackNonLivingEntities);
}

void MCMultiAura::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);
    
    interval = GetConfig("interval", 5);
    maxDistance = GetConfig("max_distance", 9.0);
    attackPlayers = GetConfig("attack_players", true);
    attackMobs = GetConfig("attack_mobs", true);
    attackMonsters = GetConfig("attack_monsters", true);
    attackNonLivingEntities = GetConfig("attack_non_living_entity", false);
}

void MCMultiAura::LevelRenderer_renderEntities_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> *entity, mc::Culler *culler, float partialTicks)
{
    LevelRenderer_renderEntities_Hook_entity = *entity,
    LevelRenderer_renderEntities_Hook_partialTicks = partialTicks;
}

void MCMultiAura::LevelRenderer_renderEntities_Hook_EndCall()
{
    Render(LevelRenderer_renderEntities_Hook_entity,
           LevelRenderer_renderEntities_Hook_partialTicks);
}

bool MCMultiAura::IsValidTarget(mc_boost::shared_ptr<mc::Entity> entity, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me)
{
    if (entity.get() == me.get())
        return false;
    
    if (me->distanceTo(entity) > maxDistance)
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

void MCMultiAura::Render(mc_boost::shared_ptr<mc::Entity> &entity, float partialTicks)
{
    if (!maxDistanceSliderActive)
        return;
    
    mc::GlStateManager::pushMatrix();
    {
        mc::GlStateManager::disableCull();
        mc::GlStateManager::disableLighting();
        mc::GlStateManager::disableTexture();
        mc::GlStateManager::disableFog();
        mc::GlStateManager::enableBlend();
        mc::GlStateManager::blendFunc(MC_GL_SRC_ALPHA, MC_GL_ONE_MINUS_SRC_ALPHA);

        mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

        const float height = 1.0f;
        const int segments = 50;
        const int verticalSteps = 20;

        builder->begin(mc::BufferBuilder::DrawMode::TRIANGLE_FAN);
        for (int yStep = 0; yStep < verticalSteps; ++yStep)
        {
            float y1 = (height / verticalSteps) * yStep;
            float y2 = (height / verticalSteps) * (yStep + 1);

            float alpha1 = 1.0f - (float) yStep / verticalSteps;
            float alpha2 = 1.0f - (float) (yStep + 1) / verticalSteps;

            for (int i = 0; i <= segments; ++i)
            {
                float angle = 2.0f * M_PI * i / segments;
                float x = maxDistance * cosf(angle);
                float z = maxDistance * sinf(angle);

                builder->color(1.0f, 0.0f, 0.0f, alpha1);
                builder->vertex(x, y1, z);

                builder->color(1.0f, 0.0f, 0.0f, alpha2);
                builder->vertex(x, y2, z);
            }
        }
        builder->end();

        mc::GlStateManager::enableFog();
        mc::GlStateManager::enableTexture();
        mc::GlStateManager::enableLighting();
        mc::GlStateManager::enableCull();
    }
    mc::GlStateManager::popMatrix();
}

void MCMultiAura::Main()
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
    
    int64_t currentTime = mc::Minecraft::currentTimeMillis();
    
    if (currentTime - lastAttackTime >= interval)
    {
        for (mc_boost::shared_ptr<mc::Entity> entity : level->entities)
        {
            if (!IsValidTarget(entity, me))
                continue;
            
            minecraft->multiPlayerGameMode->attack(mc_boost::static_pointer_cast<mc::Player>(me), entity);
        }
        lastAttackTime = currentTime;
    }
}

#endif // MICRO_DIAMOND_ENABLED