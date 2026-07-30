#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCClickTP.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/block/Block.hpp>
#include <libs/mc/util/BlockPos.hpp>
#include <libs/mc/util/mth/AABB.hpp>
#include <libs/mc/client/sound/SoundEvent.hpp>
#include <libs/mc/client/ui/ConsoleUIController.hpp>
#include <libs/mc/network/packet/clientbound/ClientboundSoundPacket.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundMovePlayerPacket.hpp>

#include <opend/ui/OpenD.h>

MCClickTP::MCClickTP(OpenD *parent)
    : OpenDToggleModule(parent, ("ClickTP"), OPEN_D_MESSAGE_MOVEMENT_CLICK_TP, OPEN_D_TEXTURE_NULL)
    , clickTpControlsUI(opend, "ClickTpUIControls", BUTTON_LEFT | BUTTON_ZL)
    , shouldPlaySound(true), maxDistance(200.0)
{
}

void MCClickTP::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();

    GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MOVEMENT_CLICK_TP_PLAY_SOUND], &shouldPlaySound);
    GHUI::SliderDouble(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MOVEMENT_CLICK_TP_MAX_DISTANCE], &maxDistance, 5.0, 500.0, "%.0f");

    InsertConfig("play_sound", shouldPlaySound);
    InsertConfig("max_distance", maxDistance);
}

void MCClickTP::ModuleConfigMenuControlsUI()
{
    OpenDToggleModule::ModuleConfigMenuControlsUI();
    
    GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MOVEMENT_CLICK_TP]);
    clickTpControlsUI.Update();
    InsertConfig("click_tp_button_code", (int) clickTpControlsUI.GetButtonCode());
}

void MCClickTP::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);
    
    shouldPlaySound = GetConfig("play_sound", true);
    maxDistance = GetConfig("max_distance", 200.0);
    clickTpControlsUI.SetButtonCode(GetConfig("click_tp_button_code", (int) clickTpControlsUI.GetButtonCode()));
}

void MCClickTP::Main()
{
    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return;
    
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;
    
    mc::Level *level = me->level;
    if (!level)
        return;

    if (operation_prohibited)
        return;

    if (IsEnable())
    {
        static unsigned int buttonPressedDuration = 0;
        if (clickTpControlsUI.Hold()) buttonPressedDuration++;
        else buttonPressedDuration = 0;
        if (buttonPressedDuration != 1 && (buttonPressedDuration <= 20 || buttonPressedDuration % 6 != 0))
            return;
        
        mc::BlockPos *blockPos = GetLookAt(me.get());
        if (!blockPos)
            return;

        auto hasSpace = [level](const mc::BlockPos &pos) -> bool {
            mc::BlockPos upperPos(pos.x, pos.y + 1, pos.z);
            
            for (const mc::BlockPos &blockPos : { pos, upperPos })
            {
                mc::Block *block = level->getBlock(blockPos);
                int blockData = level->getBlockData(blockPos.x, blockPos.y, blockPos.z);
                mc::BlockState *blockState = block->invoke_getBlockState(blockData);
                mc::AABB *blockAABB = block->invoke_getClipAABB(blockState, level, blockPos);

                if (blockAABB)
                    return false;
            }
            return true;
        };

        if (me->pitch > 72.0f && me->onGround)
        {
            while (!hasSpace(*blockPos))
                blockPos->y--;

            while (hasSpace({blockPos->x, blockPos->y - 1, blockPos->z}))
            {
                blockPos->y--;
                if (blockPos->y < 0)
                    goto END;
            }
        }
        else
        {
            while (!hasSpace(*blockPos))
                blockPos->y++;
        }

        blockPos->y++;

        Teleport(me, *blockPos, shouldPlaySound);
    END:
        delete blockPos;
    }
}

mc::BlockPos *MCClickTP::GetLookAt(mc::Entity *entity, float partialTicks)
{
    mc::Level *level = entity->level;
    if (!level)
        return nullptr;

    mc::Vec3 pos(
        entity->prevPos.x + (entity->position.x - entity->prevPos.x) * partialTicks,
        entity->prevPos.y + (entity->position.y - entity->prevPos.y) * partialTicks + entity->invoke_getEyeHeight(),
        entity->prevPos.z + (entity->position.z - entity->prevPos.z) * partialTicks
    );

    float yaw = entity->yaw_old + (entity->yaw - entity->yaw_old) * partialTicks;
    float pitch = entity->pitch_old + (entity->pitch - entity->pitch_old) * partialTicks;

    float yawRad = yaw * M_PI / 180.0f;
    float pitchRad = pitch * M_PI / 180.0f;

    float cosPitch = cos(pitchRad);
    float sinPitch = sin(pitchRad);
    float sinYaw = sin(yawRad);
    float cosYaw = cos(yawRad);

    mc::Vec3 direction(
        -sinYaw * cosPitch,
        -sinPitch,
        cosYaw * cosPitch
    );

    int x = static_cast<int>(std::floor(pos.x));
    int y = static_cast<int>(std::floor(pos.y));
    int z = static_cast<int>(std::floor(pos.z));

    double dirX = direction.x;
    double dirY = direction.y;
    double dirZ = direction.z;

    double invDirX = (dirX == 0) ? std::numeric_limits<double>::max() : 1.0 / dirX;
    double invDirY = (dirY == 0) ? std::numeric_limits<double>::max() : 1.0 / dirY;
    double invDirZ = (dirZ == 0) ? std::numeric_limits<double>::max() : 1.0 / dirZ;

    int stepX = (dirX > 0) ? 1 : -1;
    int stepY = (dirY > 0) ? 1 : -1;
    int stepZ = (dirZ > 0) ? 1 : -1;

    double tMaxX = (dirX > 0) ? (std::floor(pos.x + 1) - pos.x) * invDirX : (pos.x - std::floor(pos.x)) * -invDirX;
    double tMaxY = (dirY > 0) ? (std::floor(pos.y + 1) - pos.y) * invDirY : (pos.y - std::floor(pos.y)) * -invDirY;
    double tMaxZ = (dirZ > 0) ? (std::floor(pos.z + 1) - pos.z) * invDirZ : (pos.z - std::floor(pos.z)) * -invDirZ;

    while (true)
    {
        mc::BlockPos blockPos(x, y, z);
        mc::Block *block = level->getBlock(blockPos);

        if (block && block->getId() != 0)
        {
            bool isLiquidBlock = block->invoke_isLiquidBlock();
            
            if (entity->headInWater() && isLiquidBlock)
                goto SKIP;

            int blockData = level->getBlockData(x, y, z);
            mc::BlockState *blockState = block->invoke_getBlockState(blockData);
            mc::AABB *aabb = block->invoke_getOutlineAABB(blockState, level, blockPos);
            mc::AABB *caabb = block->invoke_getClipAABB(blockState, level, blockPos);

            if (!caabb)
            {
                if (!isLiquidBlock)
                    goto SKIP;
            }
            else
            {
                mc::Vec3 blockSize(caabb->max - caabb->min);
                if (std::min({blockSize.x, blockSize.y, blockSize.z}) < 0.5f)
                    goto SKIP;
            }

            double distance = std::min({tMaxX, tMaxY, tMaxZ});

            if (aabb && RayIntersectsAABB(pos, direction, *aabb, distance))
                return new mc::BlockPos(x, y, z);
        }

    SKIP:
        if (tMaxX < tMaxY)
        {
            if (tMaxX < tMaxZ)
            {
                if (tMaxX > maxDistance)
                    break;
                x += stepX;
                tMaxX += std::abs(invDirX);
            }
            else
            {
                if (tMaxZ > maxDistance)
                    break;
                z += stepZ;
                tMaxZ += std::abs(invDirZ);
            }
        }
        else
        {
            if (tMaxY < tMaxZ)
            {
                if (tMaxY > maxDistance)
                    break;
                y += stepY;
                tMaxY += std::abs(invDirY);
            }
            else
            {
                if (tMaxZ > maxDistance)
                    break;
                z += stepZ;
                tMaxZ += std::abs(invDirZ);
            }
        }
    }

    return nullptr;
}

bool MCClickTP::RayIntersectsAABB(const mc::Vec3 &rayOrigin, const mc::Vec3 &rayDir, const mc::AABB &aabb, double maxDistance)
{
    double tmin = 0.0;
    double tmax = maxDistance;

    double invDirX = 1.0 / rayDir.x;
    double t1 = (aabb.min.x - rayOrigin.x) * invDirX;
    double t2 = (aabb.max.x - rayOrigin.x) * invDirX;
    
    tmin = std::max(tmin, std::min(t1, t2));
    tmax = std::min(tmax, std::max(t1, t2));
    
    if (tmax <= tmin)
        return false;

    double invDirY = 1.0 / rayDir.y;
    t1 = (aabb.min.y - rayOrigin.y) * invDirY;
    t2 = (aabb.max.y - rayOrigin.y) * invDirY;
    
    tmin = std::max(tmin, std::min(t1, t2));
    tmax = std::min(tmax, std::max(t1, t2));
    
    if (tmax <= tmin)
        return false;

    double invDirZ = 1.0 / rayDir.z;
    t1 = (aabb.min.z - rayOrigin.z) * invDirZ;
    t2 = (aabb.max.z - rayOrigin.z) * invDirZ;
    
    tmin = std::max(tmin, std::min(t1, t2));
    tmax = std::min(tmax, std::max(t1, t2));
    
    return tmax > tmin;
}

void MCClickTP::Teleport(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, double x, double y, double z, bool shouldPlaySound)
{
    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;
    
    me->fallDistance = 2.0f;

    std::vector<mc::Packet*> packets;

    if (shouldPlaySound) packets.push_back(mc::ClientboundSoundPacket::__ct(me->position.x, me->position.y, me->position.z, 1, 1, 0, *(mc::SoundEvent**) 0x109C6248_IA, 7));
    packets.push_back(mc::ServerboundMovePlayerPosPacket::__ct(nullptr, x, y, 0, z, true, false));
    if (shouldPlaySound) packets.push_back(mc::ClientboundSoundPacket::__ct(x, y, z, 1, 1, 0, *(mc::SoundEvent**) 0x109C6248_IA, 7));

    for (mc::Packet *packet : packets)
    {
        mc_boost::shared_ptr<mc::Packet> boost_packet(packet);
        listener->send(boost_packet);
        boost_packet->deletePacket();
    }

    me->boundingBox->setPos(x, y, z);

    if (shouldPlaySound)
        mc::ConsoleUIController().PlayUISFX(*(mc::SoundEvent**) 0x109C6248_IA);
}

void MCClickTP::Teleport(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const mc::BlockPos &pos, bool shouldPlaySound)
{
    Teleport(me, pos.x, pos.y, pos.z, shouldPlaySound);
}

#endif // MICRO_DIAMOND_ENABLED