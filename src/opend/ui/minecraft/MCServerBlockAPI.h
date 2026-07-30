#pragma once

#include <chrono>
#include <deque>
#include <functional>
#include <mutex>
#include <thread>
#include <map>

#include <libs/mc/mc.h>

class MCServerBlockAPI
{
public:
    //return bool 破壊/設置するかどうか 
    //arg const mc::BlockPos& 破壊/設置する座標
    //arg bool packet送信モードか
    using SeverBlockIfFunc = std::function<bool(mc::ServerLevel*, const mc::BlockPos&)>;
    using SeverBlockSendFunc = std::function<void(mc::ServerLevel*, const mc::BlockPos&)>;
private:
    struct ThreadData
    {
        std::thread *thread{nullptr};
        bool done{false};
        bool stop{false};
    };

    uint64_t idCount{0};
    std::map<uint64_t, ThreadData*> threads;
    std::mutex mtx;
public:

    MCServerBlockAPI();
    virtual ~MCServerBlockAPI();
    //非同期で実行されるため、渡すデータは必ず依存関係が無いように保証されなければならない
    uint64_t Execute(const mc::BlockPos &pos, int range,  SeverBlockIfFunc ifFunc = DefaultBreakIfFunc, SeverBlockSendFunc sendFunc = DefaultBreakSendFunc);
    uint64_t Execute(const mc::BlockPos &min, const mc::BlockPos &max, SeverBlockIfFunc ifFunc = DefaultBreakIfFunc, SeverBlockSendFunc sendFunc = DefaultBreakSendFunc);
    inline bool Exist(uint64_t id){ mtx.lock(); bool result = threads.find(id) != threads.end(); mtx.unlock(); return result; };
    inline bool IsProcessing(uint64_t id){ mtx.lock(); auto &t = threads[id]; bool result = !t->done && !t->stop; mtx.unlock(); return result; };
    inline void Stop(uint64_t id){ mtx.lock(); threads[id]->stop = true; mtx.unlock(); };

    static bool DefaultBreakIfFunc(mc::ServerLevel *slevel, const mc::BlockPos& pos);
    static bool DefaultPutIfFunc(mc::ServerLevel *slevel, const mc::BlockPos& pos);
    static void DefaultBreakSendFunc(mc::ServerLevel *slevel, const mc::BlockPos& pos);
    static void DefaultPutSendFunc(mc::ServerLevel *slevel, const mc::BlockPos& pos);

    void Update();

    void ProcessServerBlock(ThreadData *threadData, mc::BlockPos min, mc::BlockPos max, SeverBlockIfFunc ifFunc, SeverBlockSendFunc sendFunc);
};
