#pragma once

#include <deque>
#include <mutex>
#include <vector>

#include <libs/mc/internal/mc_allocator.h>
#include <utils/CThread.h>

#include <libs/zstd/zstd.h>

#include "../../../interfaces/module/OpenDOverlayModule.h"
#include "../../MCHookEvent.h"

class OpenD;
namespace mc { class BlockPos; }

struct ChunkPos
{
    int x, z;
    bool operator<(const ChunkPos &other) const
    {
        if (x != other.x)
            return x < other.x;
        return z < other.z;
    }
};

struct Chunk
{
    char data[16 * 16];
    char height[16 * 16];
    bool dirty = false;
    Chunk()
    {
        memset(data, 0, sizeof(data));
        memset(height, 255, sizeof(height));
    }
};

template <typename T>
using deque = std::deque<T, MCAllocator<T>>;

template <typename T>
using vector = std::vector<T, MCAllocator<T>>;

template <typename Key, typename Value>
using unordered_map = std::unordered_map<
    Key,
    Value,
    std::hash<Key>,
    std::equal_to<Key>,
    MCAllocator<std::pair<const Key, Value>>
>;

template <typename Key, typename Value, typename Compare = std::less<Key>>
using map = std::map<
    Key,
    Value,
    Compare,
    MCAllocator<std::pair<const Key, Value>>
>;

class MCMinimap : public OpenDOverlayModule, public MCHookEvent
{
private:
    float rounding;
    float mapSize;
    float scale;
    int mapResolution;
    int compressionLevel;
    float partialTicks;

    const int RENDER_DISTANCE_CHUNKS = 8;
    const int CHUNK_SIZE = 16;
    const int CHUNK_DATA_SIZE = CHUNK_SIZE * CHUNK_SIZE;

    bool playerIsInBuilding = false;

    map<ChunkPos, std::unique_ptr<Chunk>> loadedChunks;
    map<ChunkPos, vector<char>> compressedChunks;
    std::mutex chunksMutex;

    CThread *updateThread = nullptr;
    std::mutex mtx;
    bool threadStop = false;
    bool threadDone = true;

    void manageChunks(const mc::BlockPos &playerPos);
    void loadChunk(int chunkX, int chunkZ);
    char getMapData(int worldX, int worldZ);
    void setMapData(int worldX, int worldZ, char colorId);

    static void UpdateThread(CThread *, void *this__);
    void UpdateMapData();

public:
    MCMinimap(OpenD *opend);
    ~MCMinimap();

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;
    void Main() override;
};
