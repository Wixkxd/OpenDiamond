#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCAutoFish.h"

#include <opend/ui/OpenD.h>
#include <libs/mc/mc.h>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/entity/FishingHook.hpp>
#include <libs/mc/item/FishingRodItem.hpp>
#include <utils/kernel.hpp>


MCAutoFish::MCAutoFish(OpenD *opend)
    : OpenDToggleModule(opend, ("AutoFish"), OPEN_D_MESSAGE_MISC_AUTO_FISH, OPEN_D_TEXTURE_NULL),
      catchDelay(250), retryDelay(1000),
      autoStop(true)
{
}

void MCAutoFish::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();

    GHUI::SliderInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUTO_FISH_CATCH_DELAY], &catchDelay, 0, 1000, "%d ms");
    GHUI::SliderInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUTO_FISH_RETRIEVE_DELAY], &retryDelay, 0, 2500, "%d ms");
    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUTO_FISH_AUTO_STOP], &autoStop);
    if (GHUI::IsItemHovered())
        GHUI::SetTooltip(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_AUTO_FISH_AUTO_STOP_TOOLTIP]);

    InsertConfig("catch_delay", catchDelay);
    InsertConfig("retry_delay", retryDelay);
    InsertConfig("auto_stop", autoStop);
}

void MCAutoFish::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);

    catchDelay = GetConfig("catch_delay", 250);
    retryDelay = GetConfig("retry_delay", 1000);
    autoStop = GetConfig("auto_stop", true);
}

void MCAutoFish::MultiPlayerLevel_playSound_Hook_GetArg(mc::MultiPlayerLevel *this__, mc_boost::shared_ptr<mc::Player> player, double unk_d0, double unk_d1, double unk_d2, mc::SoundEvent const *soundEvent, mc::SoundSource::ESoundSource soundSource, float unk_f0, float unk_f1, float unk_f2)
{
    (void)this__;
    (void)player;
    (void)unk_d0;
    (void)unk_d1;
    (void)unk_d2;
    (void)soundSource;
    (void)unk_f0;
    (void)unk_f1;
    (void)unk_f2;

    if (!IsEnable() || !soundEvent)
        return;

    mc::SoundEvent **bobberThrow = mc::SoundEvent::getEntity_bobber_throw();
    if (bobberThrow && *bobberThrow == soundEvent)
        OnBite();
}

void MCAutoFish::throwHook(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &me)
{
    if (me->thrownItem)
        return;

    me->handleMouseClick(1);

    catched = false;
    retrieved = false;
}

void MCAutoFish::retrieveHook(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &me)
{
    if (!me->thrownItem)
        return;
    
    me->handleMouseClick(1);

    catched = false;
    retrieved = true;
}

void MCAutoFish::OnBite()
{
    if (!IsEnable())
        return;
    
    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return;

    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;

    if (!me->handHoldItem)
        return;

    if (me->handHoldItem->getItemId() != 346) // fishing_rod
        return;
    
    if (!me->thrownItem)
        return;

    lastCatchedTime = mc::Minecraft::currentTimeMillis();
    catched = true;
    retrieved = false;
}

void MCAutoFish::Main()
{
    if (!IsEnable())
        return;
    
    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return;

    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;

    if (!me->handHoldItem)
    {
        catched = false;
        retrieved = false;
        return;
    }

    if (me->handHoldItem->getItemId() != 346) // fishing_rod
    {
        catched = false;
        retrieved = false;
        return;
    }

    if (autoStop && me->handHoldItem->getAuxValue() >= me->handHoldItem->getMaxDamage())
    {
        catched = false;
        retrieved = false;
        return;
    }

    uint64_t currentTime = mc::Minecraft::currentTimeMillis();
    
    if (catched)
    {
        if (!me->thrownItem)
        {
            catched = false;
            return;
        }
        
        if (currentTime - lastCatchedTime >= (uint64_t) catchDelay)
        {
            retrieveHook(me);
            lastRetrievedTime = mc::Minecraft::currentTimeMillis();
        }
    }
    
    if (retrieved && !catched)
    {
        if (currentTime - lastRetrievedTime >= (uint64_t) retryDelay)
        {
            throwHook(me);
            retrieved = false;
        }
    }
}

#endif // MICRO_DIAMOND_ENABLED
