#pragma once

#include <algorithm>
#include <cstdio>
#include <string>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/world/level/Level.hpp>
#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCPlayerCamera : public OpenDToggleModule, public MCHookEvent
{
    static constexpr int MAX_CAMERA_PLAYERS = 32;

    int selectedPlayerIndex = -1;
    bool cameraApplied = false;
    bool playerCameraApplied = false;
    bool applyingCamera = false;
    bool restoringCamera = false;
    bool prevPlayerHold = false;
    bool nextPlayerHold = false;
    mc::Entity *currentCameraTarget = nullptr;
    mc::Player *hookSetCameraPlayer = nullptr;
    mc::Entity *hookSetCameraEntity = nullptr;
    OpenDControlsUI prevPlayerControlsUI;
    OpenDControlsUI nextPlayerControlsUI;

    inline bool IsUsableTarget(mc_boost::shared_ptr<mc::Player> player, mc::Level *level, mc::Player *localPlayer)
    {
        if (!player || player.get() == localPlayer)
            return false;
        if (level && player->level && player->level != level)
            return false;
        return true;
    }

    inline mc_boost::shared_ptr<mc::Player> GetTargetPlayer(mc::Level *level, mc::Player *localPlayer, int targetIndex)
    {
        if (!level || targetIndex < 0)
            return {};

        auto &players = level->players;
        const int playerCount = std::min((int)players.size(), MAX_CAMERA_PLAYERS);
        int remoteIndex = 0;

        for (int i = 0; i < playerCount; i++)
        {
            auto player = players[i];
            if (!IsUsableTarget(player, level, localPlayer))
                continue;

            if (remoteIndex == targetIndex)
                return player;

            remoteIndex++;
        }

        return {};
    }

    inline int GetRemotePlayerCount(mc::Level *level, mc::Player *localPlayer)
    {
        if (!level)
            return 0;

        auto &players = level->players;
        const int playerCount = std::min((int)players.size(), MAX_CAMERA_PLAYERS);
        int count = 0;

        for (int i = 0; i < playerCount; i++)
        {
            auto player = players[i];
            if (IsUsableTarget(player, level, localPlayer))
                count++;
        }

        return count;
    }

    inline std::string GetPlayerLabel(mc_boost::shared_ptr<mc::Player> player, int index)
    {
        char label[96];
        if (player)
            std::snprintf(label, sizeof(label), "Player %d  %08X", index + 1, player->firstUid.uid[0]);
        else
            std::snprintf(label, sizeof(label), "Player %d", index + 1);
        return label;
    }

    inline mc_boost::shared_ptr<mc::Entity> PlayerToEntity(mc_boost::shared_ptr<mc::Player> player)
    {
        return player ? mc_boost::static_pointer_cast<mc::Entity>(player) : mc_boost::shared_ptr<mc::Entity>();
    }

    inline mc_boost::shared_ptr<mc::Entity> LocalPlayerToEntity(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> player)
    {
        if (!player)
            return {};

        return PlayerToEntity(mc_boost::static_pointer_cast<mc::Player>(player));
    }

    inline void RestoreCamera(mc::Minecraft *minecraft, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> localPlayer)
    {
        if (!minecraft || !cameraApplied)
            return;

        mc_boost::shared_ptr<mc::Entity> localEntity = LocalPlayerToEntity(localPlayer);
        if (playerCameraApplied && localPlayer && localEntity)
        {
            restoringCamera = true;
            localPlayer->SetCamera(localEntity);
            restoringCamera = false;
        }
        if (localEntity && minecraft->cameraEntity.get() != localEntity.get())
            minecraft->setCameraEntity(localEntity);

        cameraApplied = false;
        playerCameraApplied = false;
        currentCameraTarget = nullptr;
    }

    inline void SelectPrevPlayer(int remoteCount)
    {
        if (remoteCount <= 0)
        {
            selectedPlayerIndex = -1;
            return;
        }

        if (selectedPlayerIndex < 0)
            selectedPlayerIndex = remoteCount - 1;
        else if (selectedPlayerIndex == 0)
            selectedPlayerIndex = -1;
        else
            selectedPlayerIndex--;
    }

    inline void SelectNextPlayer(int remoteCount)
    {
        if (remoteCount <= 0)
        {
            selectedPlayerIndex = -1;
            return;
        }

        if (selectedPlayerIndex < 0)
            selectedPlayerIndex = 0;
        else if (selectedPlayerIndex + 1 >= remoteCount)
            selectedPlayerIndex = -1;
        else
            selectedPlayerIndex++;
    }

public:
    inline MCPlayerCamera(OpenD *opend)
        : OpenDToggleModule(opend, ("PlayerCamera"), OPEN_D_MESSAGE_RENDER_PLAYER_CAMERA, OPEN_D_TEXTURE_NULL)
        , prevPlayerControlsUI(opend, "PlayerCameraPrevPlayer", BUTTON_UP | BUTTON_L | BUTTON_ZR)
        , nextPlayerControlsUI(opend, "PlayerCameraNextPlayer", BUTTON_UP | BUTTON_R | BUTTON_ZR)
    {
    }

    inline void ModuleConfigMenuControlsUI() override
    {
        OpenDToggleModule::ModuleConfigMenuControlsUI();
        GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_PLAYER_CAMERA_PREVIOUS_PLAYER]);
        prevPlayerControlsUI.Update();
        InsertConfig("prev_player_button_code", (int)prevPlayerControlsUI.GetButtonCode());
        GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_PLAYER_CAMERA_NEXT_PLAYER]);
        nextPlayerControlsUI.Update();
        InsertConfig("next_player_button_code", (int)nextPlayerControlsUI.GetButtonCode());
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);

        selectedPlayerIndex = -1;
        prevPlayerControlsUI.SetButtonCode(GetConfig("prev_player_button_code", (int)prevPlayerControlsUI.GetButtonCode()));
        nextPlayerControlsUI.SetButtonCode(GetConfig("next_player_button_code", (int)nextPlayerControlsUI.GetButtonCode()));
    }

    inline void Main() override
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> localPlayer = minecraft ? minecraft->thePlayer : mc_boost::shared_ptr<mc::MultiplayerLocalPlayer>();

        if (!IsEnable())
        {
            RestoreCamera(minecraft, localPlayer);
            DisableActive();
            return;
        }

        if (!minecraft || !localPlayer || !localPlayer->level)
        {
            RestoreCamera(minecraft, localPlayer);
            DisableActive();
            return;
        }

        if (opend->getToggleModule().count("Freecam") && opend->getToggleModule().at("Freecam")->IsEnable())
        {
            RestoreCamera(minecraft, localPlayer);
            DisableActive();
            return;
        }

        mc_boost::shared_ptr<mc::Player> localPlayerAsPlayer = mc_boost::static_pointer_cast<mc::Player>(localPlayer);
        const int remoteCount = GetRemotePlayerCount(localPlayer->level, localPlayerAsPlayer.get());

        if (!prevPlayerHold && prevPlayerControlsUI.Hold())
            SelectPrevPlayer(remoteCount);
        if (!nextPlayerHold && nextPlayerControlsUI.Hold())
            SelectNextPlayer(remoteCount);
        prevPlayerHold = prevPlayerControlsUI.Hold();
        nextPlayerHold = nextPlayerControlsUI.Hold();

        if (selectedPlayerIndex >= remoteCount)
            selectedPlayerIndex = -1;

        if (selectedPlayerIndex < 0)
        {
            RestoreCamera(minecraft, localPlayer);
            DisableActive();
            return;
        }

        mc_boost::shared_ptr<mc::Player> targetPlayer = GetTargetPlayer(localPlayer->level, localPlayerAsPlayer.get(), selectedPlayerIndex);
        if (!IsUsableTarget(targetPlayer, localPlayer->level, localPlayerAsPlayer.get()))
        {
            RestoreCamera(minecraft, localPlayer);
            selectedPlayerIndex = -1;
            DisableActive();
            return;
        }

        mc_boost::shared_ptr<mc::Entity> targetEntity = PlayerToEntity(targetPlayer);
        if (targetEntity)
        {
            if (!playerCameraApplied || currentCameraTarget != targetEntity.get())
            {
                applyingCamera = true;
                localPlayer->SetCamera(targetEntity);
                applyingCamera = false;
                playerCameraApplied = true;
            }
            if (minecraft->cameraEntity.get() != targetEntity.get())
                minecraft->setCameraEntity(targetEntity);
        }

        currentCameraTarget = targetEntity.get();
        cameraApplied = targetEntity.get() != nullptr;
        DisableActive();
    }

    inline void Player_SetCamera_Hook_GetArg(mc::Player *this__, mc_boost::shared_ptr<mc::Entity> entity) override
    {
        hookSetCameraPlayer = this__;
        hookSetCameraEntity = entity.get();
    }

    inline bool Player_SetCamera_Hook_SkipReal() override
    {
        if (applyingCamera || restoringCamera)
            return false;
        if (!IsEnable() || !cameraApplied || !currentCameraTarget)
            return false;

        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> localPlayer = minecraft ? minecraft->thePlayer : mc_boost::shared_ptr<mc::MultiplayerLocalPlayer>();
        if (!localPlayer)
            return false;

        mc_boost::shared_ptr<mc::Player> localPlayerAsPlayer = mc_boost::static_pointer_cast<mc::Player>(localPlayer);
        if (hookSetCameraPlayer != localPlayerAsPlayer.get())
            return false;

        return hookSetCameraEntity != currentCameraTarget;
    }

    inline void Player_SetCamera_Hook_EndCall() override
    {
        hookSetCameraPlayer = nullptr;
        hookSetCameraEntity = nullptr;
    }
};
