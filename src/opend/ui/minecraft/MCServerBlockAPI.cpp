#include "MCServerBlockAPI.h"

#include <vector>

#include <libs/mc/block/Block.hpp>
#include <libs/mc/network/server/MinecraftServer.hpp>
#include <libs/mc/network/server/PlayerList.hpp>
#include <libs/mc/util/mth/AABB.hpp>

MCServerBlockAPI::MCServerBlockAPI()
{

}

MCServerBlockAPI::~MCServerBlockAPI()
{
    mtx.lock();
    for (auto &thread : threads)
        thread.second->stop = true;
    mtx.unlock();

    for (auto &thread : threads)
    {
        if (thread.second->thread && thread.second->thread->joinable())
            thread.second->thread->join();
        delete thread.second->thread;
        delete thread.second;
    }
    threads.clear();
}

uint64_t MCServerBlockAPI::Execute(const mc::BlockPos &pos, int range, SeverBlockIfFunc ifFunc, SeverBlockSendFunc sendFunc)
{
    return Execute(mc::BlockPos(pos.x - range, pos.y - range, pos.z - range), mc::BlockPos(pos.x + range, pos.y + range, pos.z + range), ifFunc, sendFunc);
}

uint64_t MCServerBlockAPI::Execute(const mc::BlockPos &min, const mc::BlockPos &max, SeverBlockIfFunc ifFunc, SeverBlockSendFunc sendFunc)
{
    idCount++;

    auto threadData = new ThreadData();

    threadData->thread = new std::thread(
        &MCServerBlockAPI::ProcessServerBlock, this, threadData, 
        min, max, ifFunc, sendFunc
    );
    threads[idCount] = threadData;
    return idCount;
}

void MCServerBlockAPI::Update()
{
    std::vector<ThreadData *> finishedThreads;
    {
        std::lock_guard<std::mutex> lock(mtx);
        for (auto itr = threads.begin(); itr != threads.end(); )
        {
            if(itr->second->done)
            {
                finishedThreads.emplace_back(itr->second);
                itr = threads.erase(itr);
            }
            else itr++;
        }
    }

    for (auto threadData : finishedThreads)
    {
        if (threadData->thread && threadData->thread->joinable())
            threadData->thread->join();
        delete threadData->thread;
        delete threadData;
    }
}

bool MCServerBlockAPI::DefaultBreakIfFunc(mc::ServerLevel *slevel, const mc::BlockPos& pos)
{
    int id = slevel->getBlockId(pos.x, pos.y, pos.z);
    auto mcBlock = slevel->getBlock(pos);

    if (mcBlock && !id)
        return false;
    return true;
}

bool MCServerBlockAPI::DefaultPutIfFunc(mc::ServerLevel *slevel, const mc::BlockPos& pos)
{
    int id = slevel->getBlockId(pos.x, pos.y, pos.z);
    auto mcBlock = slevel->getBlock(pos);

    if (mcBlock && id)
        return false;
    return true;
}

void MCServerBlockAPI::DefaultBreakSendFunc(mc::ServerLevel *slevel, const mc::BlockPos& pos)
{
    mc::BlockPos tmp(pos.x, pos.y, pos.z);
    slevel->removeBlock(tmp);
}

void MCServerBlockAPI::DefaultPutSendFunc(mc::ServerLevel *slevel, const mc::BlockPos& pos)
{
    mc::BlockPos tmp(pos.x, pos.y, pos.z);
    mc::BlockState *blockState = mc::Block::byId(1)->invoke_getBlockState(0);
    slevel->setBlock(pos, blockState);
}

void MCServerBlockAPI::ProcessServerBlock(ThreadData *threadData, mc::BlockPos min, mc::BlockPos max, SeverBlockIfFunc ifFunc, SeverBlockSendFunc sendFunc)
{
    mc::MinecraftServer *sminecraft = mc::MinecraftServer::GetInstance();
    mc::ServerLevel *slevel{nullptr};
    mc::PlayerList *playerList{nullptr};

    auto updateServer = [this, &sminecraft, &slevel, &playerList]() -> bool {
        mtx.lock();
        bool result = false;
        do
        {
            sminecraft = mc::MinecraftServer::GetInstance();
            if (!sminecraft)
                break;
            slevel = sminecraft->getLevel(0);
            if (!slevel)
                break;
            playerList = sminecraft->playerList;
            if (!playerList)
                break;
            result = true;
        } while (false);
        
        mtx.unlock();
        return result;
    };

    if (!updateServer() || threadData->stop)
    {
        threadData->done = true;
        threadData->stop = true;
    }

    mc::LevelChunk::CreateNewThreadStorage();
    mc::Block::CreateNewThreadStorage();
    mc::AABB::CreateNewThreadStorage();
    mc::ElementStorage::CreateNewThreadStorage(
            mc::ElementStorage::eHESThreadId::SERVER_BLOCK_API);

    for (int x = min.x; x <= max.x; x++)
    {
        for (int y = min.y; y <= max.y; y++)
        {
            for (int z = min.z; z <= max.z; z++)
            {
                if (!updateServer() || threadData->stop)
                {
                    goto stop;
                }
                mtx.lock();
                mc::BlockPos pos(x, y, z);
                if (ifFunc(slevel, pos))
                {
                    sendFunc(slevel, pos);
                    playerList->broadcastAll(mc::ClientboundBlockUpdatePacket::__ct(nullptr, slevel, &pos));
                }
                mtx.unlock();
            }
        }
    }

    stop:

    mc::ElementStorage::ReleaseThreadStorage();
    mc::AABB::ReleaseThreadStorage();
    mc::Block::ReleaseThreadStorage();
    mc::LevelChunk::ReleaseThreadStorage();

    threadData->done = true;
    threadData->stop = true;
}
