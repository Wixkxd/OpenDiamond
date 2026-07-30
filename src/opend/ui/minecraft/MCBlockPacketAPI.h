#pragma once

#include <chrono>
#include <deque>
#include <functional>
#include <mutex>
#include <thread>
#include <map>

#include <climits>

#include <libs/mc/mc.h>

#include "MCHookEvent.h"

class MCBlockPacketAPI : public MCHookEvent
{
public:
    //return bool 破壊/設置するかどうか 
    //arg const mc::BlockPos& 破壊/設置する座標
    //arg std::mutex& MCBlockPacketAPI内部のmutex
    using BlockPacketIfFunc = std::function<bool(const mc::BlockPos&, std::mutex&)>;
    using BlockPacketSendFunc = std::function<std::vector<mc::Packet*>(const mc::BlockPos&, std::mutex&)>;
private:
    struct ThreadData
    {
        uint64_t id{0};
        mc::BlockPos min;
        mc::BlockPos max;
        bool put{false};
        BlockPacketIfFunc ifFunc;
        BlockPacketSendFunc sendFunc;
        int interval{0};
        int bulkRange{7};
        bool moveSpoof{true};
        bool holdLocalPlayerSendPosition{false};
        bool processing{false};
        bool done{false};
        bool suspend{true};
        bool stop{false};
    };

    struct PendingPacket
    {
        mc::Packet *packet{nullptr};
        bool stopLocalPosition{false};
    };

    uint64_t idCount{0};
    bool stopLocalPlayer_sendPosition = false;
    bool workerStop{false};
    std::thread *workerThread{nullptr};
    std::map<uint64_t, ThreadData*> threads;
    std::map<uint64_t, std::pair<mc::BlockPos, mc::BlockPos>> lightNullifyingAreas;
    std::deque<PendingPacket, MCAllocator<PendingPacket>> pendingPackets;
    std::deque<mc::Packet *, MCAllocator<mc::Packet *>> deletePackets;
    std::mutex mtx;
public:

    MCBlockPacketAPI();
    virtual ~MCBlockPacketAPI();
    //非同期で実行されるため、渡すデータは必ず依存関係が無いように保証されなければならない
    uint64_t Break(const mc::BlockPos &pos, int range,  BlockPacketIfFunc ifFunc = DefaultBreakIfFunc, BlockPacketSendFunc sendFunc = DefaultBreakSendFunc);
    uint64_t Break(const mc::BlockPos &min, const mc::BlockPos &max, BlockPacketIfFunc ifFunc = DefaultBreakIfFunc, BlockPacketSendFunc sendFunc = DefaultBreakSendFunc);
    uint64_t Put(const mc::BlockPos &pos, int range, BlockPacketIfFunc ifFunc = DefaultPutIfFunc, BlockPacketSendFunc sendFunc = DefaultPutSendFunc);
    uint64_t Put(const mc::BlockPos &min, const mc::BlockPos &max, BlockPacketIfFunc ifFunc = DefaultPutIfFunc, BlockPacketSendFunc sendFunc = DefaultPutSendFunc);
    inline bool Exist(uint64_t id){ mtx.lock(); bool result = threads.find(id) != threads.end(); mtx.unlock(); return result; };
    inline bool IsProcessing(uint64_t id){ mtx.lock(); auto itr = threads.find(id); bool result = itr != threads.end() && itr->second->processing && !itr->second->done && !itr->second->stop; mtx.unlock(); return result; };
    inline bool IsSuspend(uint64_t id){ mtx.lock(); auto itr = threads.find(id); bool result = itr != threads.end() && !itr->second->processing && !itr->second->done && !itr->second->stop; mtx.unlock(); return result; };
    inline void SetInterval(uint64_t id, int interval){ mtx.lock(); auto itr = threads.find(id); if (itr != threads.end()) itr->second->interval = interval; mtx.unlock(); };
    inline void SetFastAlgorithm(uint64_t id, bool enabled){ mtx.lock(); auto itr = threads.find(id); if (itr != threads.end()) { itr->second->bulkRange = enabled ? 7 : 1; itr->second->moveSpoof = enabled; } mtx.unlock(); };
    inline void Stop(uint64_t id){ mtx.lock(); auto itr = threads.find(id); if (itr != threads.end()) itr->second->stop = true; mtx.unlock(); };

    static bool DefaultBreakIfFunc(const mc::BlockPos& pos, std::mutex &mtx);
    static bool DefaultPutIfFunc(const mc::BlockPos& pos, std::mutex &mtx);
    static std::vector<mc::Packet*> DefaultBreakSendFunc(const mc::BlockPos& pos, std::mutex &mtx);
    static std::vector<mc::Packet*> DefaultPutSendFunc(const mc::BlockPos& pos, std::mutex &mtx);

    void StartWorker();
    void Update();

    void WorkerLoop();
    void QueuePacket(mc::Packet *packet, bool stopLocalPosition = false);
    void ProcessBlockPacket(ThreadData *threadData);
    bool HasLocalPlayerSendPositionHoldLocked();
    inline void SetLocalPlayerSendPositionHold(uint64_t id, bool enabled)
    {
        mtx.lock();
        auto itr = threads.find(id);
        if (itr != threads.end())
            itr->second->holdLocalPlayerSendPosition = enabled;
        stopLocalPlayer_sendPosition = stopLocalPlayer_sendPosition || HasLocalPlayerSendPositionHoldLocked();
        mtx.unlock();
    }

    //競合対策
    void ClientPacketListener_tick_Hook_BeginCall() override;
    void ClientPacketListener_tick_Hook_EndCall() override;

    inline bool LocalPlayer_sendPosition_Hook_SkipReal() override
    {
        return stopLocalPlayer_sendPosition;
    }

    mc::BlockPos LevelChunk_recalcHeight_Pos;

    inline void LevelChunk_recalcHeight_Hook_GetArg(mc::LevelChunk *this__, int chunkPosX, int chunkPosY, int chunkPosZ)
    {
        LevelChunk_recalcHeight_Pos = mc::BlockPos(this__->chunkPosX * 16 + chunkPosX, chunkPosY, this__->chunkPosY * 16 + chunkPosZ);
    }

    inline bool LevelChunk_recalcHeight_Hook_SkipReal() override
    {
        bool result{false};

        if(LevelChunk_recalcHeight_Pos.x == INT_MAX) return result;

        auto pos = LevelChunk_recalcHeight_Pos;

        mtx.lock();
        for(auto &lightNullArea : lightNullifyingAreas)
        {
            auto minPos = lightNullArea.second.first;
            auto maxPos = lightNullArea.second.second;

            if(pos.x >= minPos.x && pos.y >= minPos.y && pos.z >= minPos.z && pos.x <= maxPos.x && pos.y <= maxPos.y && pos.z <= maxPos.z) result = true;
        }
        LevelChunk_recalcHeight_Pos.x = INT_MAX;
        mtx.unlock();

        return result;
    }
};
