/*
未完成のため開発者のみ
勝手にいじってリリースしてOK

課題:
    描画サイズを上げるとピクセル数が増えるので重くなる 画像データに変換して描画させれば軽くなるし、斜めの描画ももっと滑らかで見やすくなるはず
    構造体とか定数とかをMCMinimapクラスにまとめる
*/

#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCMinimap.h"
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/item/DyeColor.h>
#include <libs/mc/block/Block.hpp>
#include <libs/mc/block/BlockState.hpp>
#include <libs/mc/world/storage/ElementStorage.hpp>
#include <libs/mc/util/mth/AABB.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/world/level/material/MaterialColor.hpp>
#include <libs/mc/world/chunk/LevelChunk.hpp>
#include <libs/mc/rendering/LevelRenderer.hpp>

MCMinimap::MCMinimap(OpenD *opend)
    : OpenDOverlayModule(opend, ("Minimap"), OPEN_D_MESSAGE_RENDER_MINIMAP, OPEN_D_TEXTURE_NULL)
    , rounding(5.0f), mapSize(200.0f), scale(4.0f), mapResolution(25), compressionLevel(2), partialTicks(0.0f)
    , updateThread(nullptr), threadStop(false), threadDone(true)
{
}

MCMinimap::~MCMinimap()
{
    if (updateThread)
    {
        threadStop = true;
        while (!threadDone)
            usleep(1000);
        delete updateThread;
        updateThread = nullptr;
    }
}

void MCMinimap::ModuleConfigMenu()
{
    OpenDOverlayModule::ModuleConfigMenu();

    GHUI::SliderFloat("Rounding", &rounding, 0.0f, 10.0f);
    GHUI::Separator();
    GHUI::SliderFloat("Map size", &mapSize, 100.0f, 500.0f, "%.0f");
    GHUI::SliderFloat("Scale", &scale, 1.0f, 10.0f, "%.1f");
    GHUI::SliderInt("Map resolution", &mapResolution, 0, 100);
    GHUI::SliderInt("Compression level", &compressionLevel, 0, 22);

    if (mc::Minecraft::GetInstance()->thePlayer && GHUI::Button("Reload"))
    {
        std::lock_guard<std::mutex> lock(chunksMutex);
        loadedChunks.clear();
        compressedChunks.clear();
        if (auto lr = mc::Minecraft::GetInstance()->levelRenderer)
            lr->allChanged();
    }

    InsertConfig("rounding", rounding);
    InsertConfig("map_size", mapSize);
    InsertConfig("scale", scale);
    InsertConfig("map_resolution", mapResolution);
}

void MCMinimap::SyncConfig(toml::table &config)
{
    OpenDOverlayModule::SyncConfig(config);
    rounding = GetConfig("rounding", rounding);
    mapSize = GetConfig("map_size", mapSize);
    scale = GetConfig("scale", scale);
    mapResolution = GetConfig("map_resolution", mapResolution);
}

void MCMinimap::manageChunks(const mc::BlockPos &playerPos)
{
    std::lock_guard<std::mutex> lock(chunksMutex);
    
    int playerChunkX = floor((float)playerPos.x / CHUNK_SIZE);
    int playerChunkZ = floor((float)playerPos.z / CHUNK_SIZE);

    for (auto it = loadedChunks.begin(); it != loadedChunks.end();)
    {
        int dx = it->first.x - playerChunkX;
        int dz = it->first.z - playerChunkZ;
        if (dx * dx + dz * dz > RENDER_DISTANCE_CHUNKS * RENDER_DISTANCE_CHUNKS)
        {
            if (it->second->dirty)
            {
                size_t const cBuffSize = ZSTD_compressBound(CHUNK_DATA_SIZE);
                vector<char> cBuffer(cBuffSize);
                size_t const cSize = ZSTD_compress(cBuffer.data(), cBuffSize, it->second->data, CHUNK_DATA_SIZE, compressionLevel);
                if (!ZSTD_isError(cSize))
                {
                    compressedChunks[it->first] = vector<char>(cBuffer.begin(), cBuffer.begin() + cSize);
                }
            }
            it = loadedChunks.erase(it);
        }
        else
        {
            ++it;
        }
    }

    for (int cz = -RENDER_DISTANCE_CHUNKS; cz <= RENDER_DISTANCE_CHUNKS; ++cz)
    {
        for (int cx = -RENDER_DISTANCE_CHUNKS; cx <= RENDER_DISTANCE_CHUNKS; ++cx)
        {
            if (cx * cx + cz * cz <= RENDER_DISTANCE_CHUNKS * RENDER_DISTANCE_CHUNKS)
            {
                loadChunk(playerChunkX + cx, playerChunkZ + cz);
            }
        }
    }
}

void MCMinimap::loadChunk(int chunkX, int chunkZ)
{
    std::lock_guard<std::mutex> lock(chunksMutex);
    
    ChunkPos pos = {chunkX, chunkZ};
    if (loadedChunks.count(pos)) return;

    auto chunk = std::make_unique<Chunk>();
    auto it = compressedChunks.find(pos);
    if (it != compressedChunks.end())
    {
        ZSTD_decompress(chunk->data, CHUNK_DATA_SIZE, it->second.data(), it->second.size());
        // compressedChunks.erase(it);
    }
    loadedChunks[pos] = std::move(chunk);
}

char MCMinimap::getMapData(int worldX, int worldZ)
{
    int chunkX = floor((float)worldX / CHUNK_SIZE);
    int chunkZ = floor((float)worldZ / CHUNK_SIZE);
    int localX = (worldX % CHUNK_SIZE + CHUNK_SIZE) % CHUNK_SIZE;
    int localZ = (worldZ % CHUNK_SIZE + CHUNK_SIZE) % CHUNK_SIZE;

    auto it = loadedChunks.find({chunkX, chunkZ});
    if (it != loadedChunks.end())
    {
        return it->second->data[localZ * CHUNK_SIZE + localX];
    }
    return 0;
}

void MCMinimap::setMapData(int worldX, int worldZ, char colorId)
{
    std::lock_guard<std::mutex> lock(chunksMutex);
    
    int chunkX = floor((float)worldX / CHUNK_SIZE);
    int chunkZ = floor((float)worldZ / CHUNK_SIZE);
    int localX = (worldX % CHUNK_SIZE + CHUNK_SIZE) % CHUNK_SIZE;
    int localZ = (worldZ % CHUNK_SIZE + CHUNK_SIZE) % CHUNK_SIZE;

    auto it = loadedChunks.find({chunkX, chunkZ});
    if (it != loadedChunks.end())
    {
        it->second->data[localZ * CHUNK_SIZE + localX] = colorId;
        it->second->dirty = true;
    }
}

void MCMinimap::Main()
{
    if (IsEnable())
    {
        if (!updateThread)
        {
            threadStop = false;
            threadDone = false;
            updateThread = CThread::create(UpdateThread, this, CThread::eAttributeNone, 16);
            OSMemoryBarrier();
            updateThread->resumeThread();
        }
    }
    else
    {
        if (updateThread)
        {
            threadStop = true;
            while (!threadDone)
                usleep(1000); 
            delete updateThread;
            updateThread = nullptr;
        }
        return;
    }

    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
    {
        std::lock_guard<std::mutex> lock(chunksMutex);
        if (!loadedChunks.empty() || !compressedChunks.empty())
        {
            loadedChunks.clear();
            compressedChunks.clear();
        }
        return;
    }

    mc::Level *level = me->level;
    if (!level) return;

    mc::BlockPos centerPos(me.get());
    manageChunks(centerPos);

    playerIsInBuilding = false;
    for (int y = centerPos.y + 2; y < centerPos.y + 20; ++y)
    {
        if (level->getBlockId(centerPos.x, y, centerPos.z) != 0)
        {
            playerIsInBuilding = true;
            break;
        }
    }

    auto drawMap = [=, this, &minecraft, &me, &level]() {
        // mc::Vec3 myPos = {
        //     me->prevPos.x + (me->position.x - me->prevPos.x) * partialTicks,
        //     me->prevPos.y + (me->position.y - me->prevPos.y) * partialTicks,
        //     me->prevPos.z + (me->position.z - me->prevPos.z) * partialTicks
        // };

        const float yaw = me->yaw, prevYaw = me->yaw_old;
        const float yawDiff = std::fmod(yaw - prevYaw + 540.0f, 360.0f) - 180.0f;
        const float yawDegrees = prevYaw + yawDiff * partialTicks;
        const float yawRadians = (yawDegrees + 180.0f) * (3.14159265f / 180.0f);
        const float cosYaw = std::cos(yawRadians);
        const float sinYaw = std::sin(yawRadians);

        GHDrawList *drawList = GHUI::GetFormDrawList();
        if (!drawList)
            return;

        GHVec2 mapPos = GHUI::GetFormPos();
        const float mapRadius = mapSize * 0.5f;

        static float currentScale = scale;
        { // animation
            float targetScale = scale * (playerIsInBuilding ? 2 : 1); // プレイヤーが建造物内にいる場合は2倍にズーム
            currentScale += (targetScale - currentScale) * 0.2f;
        }

        float half = currentScale * 0.5f;

        for (int dy = -mapResolution; dy <= mapResolution; ++dy)
        {
            for (int dx = -mapResolution; dx <= mapResolution; ++dx)
            {
                float rx = dx * cosYaw - dy * sinYaw;
                float rz = dx * sinYaw + dy * cosYaw;
                int worldX = centerPos.x + int(std::round(rx));
                int worldZ = centerPos.z + int(std::round(rz));

                const char colorId = getMapData(worldX, worldZ);
                if (colorId == 0)
                    continue;

                int argb = mc::MaterialColor::getColorRGBA(colorId, 1.0f);
                int r = (argb >> 24) & 0xFF;
                int g = (argb >> 16) & 0xFF;
                int b = (argb >> 8) & 0xFF;
                int a = argb & 0xFF;
                GHU32 ghuiColor = GH_COL32(r, g, b, a);

                float px = mapPos.x + mapRadius + dx * currentScale;
                float py = mapPos.y + mapRadius + dy * currentScale;
                drawList->AddRectFilled({px - half, py - half}, {px + half, py + half}, ghuiColor);
            }
        }
    };

    Overlay("map", drawMap, {mapSize, mapSize}, 0x00000080, {10.0f, 10.0f}, rounding);
}


void MCMinimap::UpdateThread(CThread *thread, void *arg)
{
    auto this_ = (MCMinimap *)arg;
    this_->threadDone = false;

    mc::LevelChunk::CreateNewThreadStorage();
    mc::Block::CreateNewThreadStorage();
    mc::AABB::CreateNewThreadStorage();
    mc::ElementStorage::CreateNewThreadStorage(mc::ElementStorage::eHESThreadId::BACKGROUND_WORKER);

    while (!this_->threadStop)
    {
        this_->UpdateMapData();
        usleep(10000 * 2);
    }

    mc::ElementStorage::ReleaseThreadStorage();
    mc::AABB::ReleaseThreadStorage();
    mc::Block::ReleaseThreadStorage();
    mc::LevelChunk::ReleaseThreadStorage();

    this_->threadDone = true;
}

#include "../../define/MCInWorldDraw.h"

void MCMinimap::UpdateMapData()
{
    if (!MC_IN_WORLD_DRAW) return;
    
    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft) return;
    
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me) return;
    
    mc::Level *level = me->level;
    if (!level) return;
    
    mc::BlockPos centerPos(me.get());
    
    int playerChunkX = floor((float)centerPos.x / CHUNK_SIZE);
    int playerChunkZ = floor((float)centerPos.z / CHUNK_SIZE);

    int cx = 0, cz = 0;
    int dx = 0, dz = -1;
    int limit = RENDER_DISTANCE_CHUNKS * 2 + 1;
    for (int i = 0; i < limit * limit; ++i)
    {
        if (cx * cx + cz * cz <= RENDER_DISTANCE_CHUNKS * RENDER_DISTANCE_CHUNKS)
        {
            int chunkX = playerChunkX + cx;
            int chunkZ = playerChunkZ + cz;

            for (int localZ = 0; localZ < CHUNK_SIZE; ++localZ)
            {
                for (int localX = 0; localX < CHUNK_SIZE; ++localX)
                {
                    int worldX = chunkX * CHUNK_SIZE + localX;
                    int worldZ = chunkZ * CHUNK_SIZE + localZ;

                    int lastPosY = centerPos.y;

                    while (lastPosY >= 0 && level->getBlockId(worldX, lastPosY, worldZ) != 0)
                        lastPosY += playerIsInBuilding ? 1 : 25;

                    for (int y = lastPosY; y >= 0; --y)
                    {
                        if (playerIsInBuilding && abs(centerPos.y - y) > 3)
                        {
                            setMapData(worldX, worldZ, 51);
                            break;
                        }
                        
                        if (level->getBlockId(worldX, y, worldZ) != 0)
                        {
                            mc::BlockPos pos(worldX, y, worldZ);
                            mc::Block *block = level->getBlock(pos);
                            if (!block) continue;

                            int blockData = level->getBlockData(worldX, y, worldZ);
                            mc::BlockState *state = block->invoke_getBlockState(blockData);
                            if (!state) continue;

                            char colorId = block->invoke_getMapColor(state, level, pos)->mId;
                            if (colorId == 0) continue;

                            setMapData(worldX, worldZ, colorId);
                            lastPosY = y;
                            break;
                        }
                    }
                }
            }
        }

        if ((cx == cz) || (cx < 0 && cx == -cz) || (cx > 0 && cx == 1 - cz))
        {
            int temp_dx = dx;
            dx = -dz;
            dz = temp_dx;
        }
        cx += dx;
        cz += dz;
    }
}

#endif // MICRO_DIAMOND_ENABLED
