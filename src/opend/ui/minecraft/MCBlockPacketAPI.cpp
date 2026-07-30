#include "MCBlockPacketAPI.h"

#include <libs/mc/block/Block.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/server/MinecraftServer.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/util/mth/AABB.hpp>


MCBlockPacketAPI::MCBlockPacketAPI()
{
}

MCBlockPacketAPI::~MCBlockPacketAPI()
{
    mtx.lock();
    workerStop = true;
    for (auto &thread : threads)
    {
        thread.second->stop = true;
        thread.second->suspend = false;
    }
    mtx.unlock();

    if (workerThread && workerThread->joinable())
        workerThread->join();
    delete workerThread;
    workerThread = nullptr;

    for (auto &thread : threads)
        delete thread.second;
    threads.clear();

    for (auto &pendingPacket : pendingPackets)
        if (pendingPacket.packet)
            pendingPacket.packet->deletePacket(true);
    pendingPackets.clear();

    for (auto &packet : deletePackets)
        packet->deletePacket(true);
    deletePackets.clear();
}

void MCBlockPacketAPI::StartWorker()
{
    std::lock_guard<std::mutex> lock(mtx);

    if (workerThread)
        return;

    workerStop = false;
    workerThread = new std::thread(&MCBlockPacketAPI::WorkerLoop, this);
}

uint64_t MCBlockPacketAPI::Break(const mc::BlockPos &pos, int range, BlockPacketIfFunc ifFunc, BlockPacketSendFunc sendFunc)
{
    return Break(mc::BlockPos(pos.x - range, pos.y - range, pos.z - range), mc::BlockPos(pos.x + range, pos.y + range, pos.z + range), ifFunc, sendFunc);
}

uint64_t MCBlockPacketAPI::Break(const mc::BlockPos &min, const mc::BlockPos &max, BlockPacketIfFunc ifFunc, BlockPacketSendFunc sendFunc)
{
    auto threadData = new ThreadData();

    mtx.lock();
    idCount++;
    threadData->id = idCount;
    threadData->min = min;
    threadData->max = max;
    threadData->put = false;
    threadData->ifFunc = ifFunc;
    threadData->sendFunc = sendFunc;
    threads[idCount] = threadData;
    mtx.unlock();

    return idCount;
}

uint64_t MCBlockPacketAPI::Put(const mc::BlockPos &pos, int range, BlockPacketIfFunc ifFunc, BlockPacketSendFunc sendFunc)
{
    return Put(mc::BlockPos(pos.x - range, pos.y - range, pos.z - range), mc::BlockPos(pos.x + range, pos.y + range, pos.z + range), ifFunc, sendFunc);
}

uint64_t MCBlockPacketAPI::Put(const mc::BlockPos &min, const mc::BlockPos &max, BlockPacketIfFunc ifFunc, BlockPacketSendFunc sendFunc)
{
    auto threadData = new ThreadData();

    mtx.lock();
    idCount++;
    threadData->id = idCount;
    threadData->min = min;
    threadData->max = max;
    threadData->put = true;
    threadData->ifFunc = ifFunc;
    threadData->sendFunc = sendFunc;
    threads[idCount] = threadData; 
    lightNullifyingAreas[idCount] = {min, max};
    mtx.unlock();

    return idCount;
}

void MCBlockPacketAPI::Update()
{
    mc::ClientPacketListener *listener = nullptr;
    auto minecraft = mc::Minecraft::GetInstance();
    if (minecraft && minecraft->thePlayer)
        listener = minecraft->thePlayer->packetListener;

    std::deque<PendingPacket, MCAllocator<PendingPacket>> packetsToSend;
    std::vector<ThreadData *> finishedThreads;
    {
        std::lock_guard<std::mutex> lock(mtx);
        packetsToSend.swap(pendingPackets);

        for (auto itr = threads.begin(); itr != threads.end(); )
        {
            if(itr->second->done)
            {
                finishedThreads.emplace_back(itr->second);
                itr = threads.erase(itr);
            }
            else itr++;
        }
        stopLocalPlayer_sendPosition = HasLocalPlayerSendPositionHoldLocked();

        for (int i = deletePackets.size(); i > 100000; i--)
        {
            (*deletePackets.begin())->deletePacket(true);
            deletePackets.pop_front();
        }
    }

    if (listener)
    {
        for (auto &pendingPacket : packetsToSend)
        {
            if (!pendingPacket.packet)
                continue;

            {
                std::lock_guard<std::mutex> lock(mtx);
                stopLocalPlayer_sendPosition = pendingPacket.stopLocalPosition || HasLocalPlayerSendPositionHoldLocked();
            }
            listener->send(pendingPacket.packet);

            std::lock_guard<std::mutex> lock(mtx);
            deletePackets.emplace_back(pendingPacket.packet);
            stopLocalPlayer_sendPosition = HasLocalPlayerSendPositionHoldLocked();
        }
    }
    else
    {
        std::lock_guard<std::mutex> lock(mtx);
        for (auto &pendingPacket : packetsToSend)
            pendingPackets.emplace_back(pendingPacket);
    }

    for (auto threadData : finishedThreads)
    {
        delete threadData;
    }
}

bool MCBlockPacketAPI::HasLocalPlayerSendPositionHoldLocked()
{
    for (auto &thread : threads)
    {
        auto threadData = thread.second;
        if (threadData && threadData->holdLocalPlayerSendPosition && !threadData->done && !threadData->stop)
            return true;
    }
    return false;
}

void MCBlockPacketAPI::QueuePacket(mc::Packet *packet, bool stopLocalPosition)
{
    std::lock_guard<std::mutex> lock(mtx);
    pendingPackets.emplace_back(PendingPacket{packet, stopLocalPosition});
}

void MCBlockPacketAPI::WorkerLoop()
{
    mc::LevelChunk::CreateNewThreadStorage();
    mc::Block::CreateNewThreadStorage();
    mc::AABB::CreateNewThreadStorage();
    mc::ElementStorage::CreateNewThreadStorage(
            mc::ElementStorage::eHESThreadId::BLOCK_PACKET_API);

    while (true)
    {
        ThreadData *threadData = nullptr;

        mtx.lock();
        if (workerStop)
        {
            mtx.unlock();
            break;
        }

        for (auto &thread : threads)
        {
            if (!thread.second->done && !thread.second->stop && !thread.second->processing)
            {
                threadData = thread.second;
                threadData->processing = true;
                threadData->suspend = false;
                break;
            }
        }
        mtx.unlock();

        if (!threadData)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            continue;
        }

        ProcessBlockPacket(threadData);
    }

    mc::ElementStorage::ReleaseThreadStorage();
    mc::AABB::ReleaseThreadStorage();
    mc::Block::ReleaseThreadStorage();
    mc::LevelChunk::ReleaseThreadStorage();
}

bool MCBlockPacketAPI::DefaultBreakIfFunc(const mc::BlockPos& pos, std::mutex &mtx)
{
    auto minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return false;
    auto me = minecraft->thePlayer;
    if (!me)
        return false;
    auto level = me->level;
    if (!level)
        return false;

    mtx.unlock();
    int id = level->getBlockId(pos.x, pos.y, pos.z);
    auto mcBlock = level->getBlock(pos);
    mtx.lock();

    if (mcBlock && !id)
        return false;
    return true;
}

bool MCBlockPacketAPI::DefaultPutIfFunc(const mc::BlockPos& pos, std::mutex &mtx)
{
    auto minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return false;
    auto me = minecraft->thePlayer;
    if (!me)
        return false;
    auto level = me->level;
    if (!level)
        return false;

    mtx.unlock();
    int id = level->getBlockId(pos.x, pos.y, pos.z);
    auto mcBlock = level->getBlock(pos);
    mtx.lock();

    if (mcBlock && id)
        return false;
    return true;
}

std::vector<mc::Packet*> MCBlockPacketAPI::DefaultBreakSendFunc(const mc::BlockPos& pos, std::mutex &mtx)
{
    auto p = mc::BlockPos(pos.x, pos.y, pos.z);
    return std::vector<mc::Packet*>
    {
        mc::ServerboundPlayerActionPacket::__ct(nullptr, mc::ServerboundPlayerActionPacket::Action::startDestroyBlock, p, mc::Direction::DOWN, 0),
        mc::ServerboundPlayerActionPacket::__ct(nullptr, mc::ServerboundPlayerActionPacket::Action::continueDestroyBlock, p, mc::Direction::DOWN, 0)
    };
}

std::vector<mc::Packet*> MCBlockPacketAPI::DefaultPutSendFunc(const mc::BlockPos& pos, std::mutex &mtx)
{
    auto p = mc::BlockPos(pos.x, pos.y, pos.z);
    return std::vector<mc::Packet*>{mc::ServerboundUseItemOnPacket::__ct(nullptr, p, mc::Direction::DOWN, (int) 0, 0, 0, 0)};
}

void MCBlockPacketAPI::ProcessBlockPacket(ThreadData *threadData)
{
    auto min = threadData->min;
    auto max = threadData->max;
    bool put = threadData->put;
    auto ifFunc = threadData->ifFunc;
    auto sendFunc = threadData->sendFunc;

    mc::Minecraft *minecraft = nullptr;
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = nullptr;
    mc::Level *level = nullptr;

    auto updateMe = [&minecraft, &me, &level]() -> bool {
        minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return false;
        me = minecraft->thePlayer;
        if (!me)
            return false;
        level = me->level;
        if (!level)
            return false;
        return true;
    };

    if (!updateMe() || threadData->stop)
    {
        threadData->done = true;
        threadData->stop = true;
    }

    int r = std::max({ std::abs(max.x - min.x), std::abs(max.y - min.y), std::abs(max.z - min.z) });
    const int bulkRange = 7;
    int delay = (25 > r ? 1000 : 50 > r ? 5000 : 20000) + threadData->interval;
    int emptyCount = 0;
    int br = bulkRange;
    bool forwardX = true;
    bool forwardZ = true;
    bool noMove{true};

    if(delay < 0) delay = 0;

    for (
            int y = put ? -br + min.y : br + max.y - 1;
            put ? y < br + max.y : y >= -br + min.y;
            put ? y += bulkRange : y -= bulkRange)
    {
        for (
                int x = forwardX ? -br + min.x : br + max.x - 1;
                forwardX ? x < br + max.x : x >= -br + min.x;
                forwardX ? x += bulkRange : x -= bulkRange)
        {
            for (
                    int z = forwardZ ? -br + min.z : br + max.z - 1;
                    forwardZ ? z < br + max.z : z >= -br + min.z;
                    forwardZ ? z += bulkRange : z -= bulkRange)
            {
                std::vector<mc::BlockPos> breakPos;

                for (int jy = y + 4; jy >= y - 2; jy--)
                    for (int jx = x - 3; jx < x + 4; jx++)
                        for (int jz = z - 3; jz < z + 4; jz++)
                        {
                            // y座標が0未満ならスキップ
                            if (jy < 0)
                                continue;

                            if (!(jx >= min.x && jy >= min.y && jz >= min.z && jx <= max.x && jy <= max.y && jz <= max.z))
                                continue;
                            
                            mtx.lock();
                            if (!updateMe() || threadData->stop)
                            {
                                mtx.unlock();
                                goto stop;
                            }
                            
                            if (!ifFunc(mc::BlockPos(jx, jy, jz), mtx))
                            {
                                mtx.unlock();
                                continue;
                            }

                            mtx.unlock();

                            breakPos.emplace_back(jx, jy, jz);
                        }
                
                for (auto &pos : breakPos)
                {
                    int distance = std::max({ std::abs(pos.x - me->position.x), std::abs(pos.y - me->position.y), std::abs(pos.z - me->position.z) });

                    if(distance > 4)
                    {
                        noMove = false;
                        break;
                    }
                }
                
                if (!noMove && !breakPos.empty())
                {
                    mtx.lock();
                    if (!updateMe() || threadData->stop)
                    {
                        mtx.unlock();
                        goto stop;
                    }
                    pendingPackets.emplace_back(PendingPacket{
                            mc::ServerboundMovePlayerPosPacket::__ct(nullptr, x, y, 0.0f, z, true, true),
                            true});
                    mtx.unlock();
                    std::this_thread::sleep_for(std::chrono::microseconds(emptyCount > 5 ? delay * 5 : delay));
                }

                if (breakPos.empty())
                {
                    emptyCount++;
                }
                else
                {
                    emptyCount = 0;
                }

                std::vector<mc::BlockPos> rePutPos;

                mtx.lock();
                if (!updateMe() || threadData->stop)
                {
                    mtx.unlock();
                    goto stop;
                }
                
                for (auto &pos : breakPos)
                {
                    if(put && pos.x >= x - 1 && pos.y >= y && pos.z >= z - 1 && pos.x <= x && pos.y <= y + 1 && pos.z <= z)
                    {
                        rePutPos.emplace_back(pos);
                        continue;
                    }

                    for(auto packet : sendFunc(pos, mtx))
                    {
                        pendingPackets.emplace_back(PendingPacket{packet, false});
                    }
                }

                if(!rePutPos.empty())
                {
                    pendingPackets.emplace_back(PendingPacket{
                            mc::ServerboundMovePlayerPosPacket::__ct(nullptr, x, y + 2, 0.0f, z, true, true),
                            true});
                }

                for (auto &pos : rePutPos)
                {
                    for(auto packet : sendFunc(pos, mtx))
                    {
                        pendingPackets.emplace_back(PendingPacket{packet, false});
                    }
                }
                mtx.unlock();
            }
            forwardZ = !forwardZ;
        }
        forwardX = !forwardX;
        forwardZ = !forwardZ;
    }

    mtx.lock();

    if(lightNullifyingAreas.find(threadData->id) != lightNullifyingAreas.end())
    {
        lightNullifyingAreas.erase(threadData->id);
    }

    mtx.unlock();

    stop:

    mtx.lock();
    threadData->done = true;
    threadData->stop = true;
    threadData->processing = false;
    stopLocalPlayer_sendPosition = HasLocalPlayerSendPositionHoldLocked();
    mtx.unlock();
}

void MCBlockPacketAPI::ClientPacketListener_tick_Hook_BeginCall()
{
    //mtx.lock();
}

void MCBlockPacketAPI::ClientPacketListener_tick_Hook_EndCall()
{
    //mtx.unlock();
}
