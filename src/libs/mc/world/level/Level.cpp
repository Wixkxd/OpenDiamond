#include "Level.hpp"

#include <libs/mc/util/BlockPos.hpp>
namespace mc
{
int Level::getBlockId(BlockPos const &pos)
{
    return getBlockId(pos.x, pos.y, pos.z);
}
int Level::getBlockId_OB(int x, int y, int z)
{
    return ((int(*)(Level*,int,int,int))(0x0254CCAC))(this, x, y, z);
}
int Level::getBlockId_OB(BlockPos const &pos)
{
    return getBlockId_OB(pos.x, pos.y, pos.z);
}
int Level::getBlockData(BlockPos const &pos)
{
    return getBlockData(pos.x, pos.y, pos.z);
}
mc_boost::shared_ptr<BlockEntity> Level::invoke_getBlockEntity(const BlockPos &blockPos)
{
    mc_boost::shared_ptr<BlockEntity> result;
    invoke_getBlockEntity(result, blockPos);
    return result;
}
int Level::invoke_getBlockId(BlockPos const &pos)
{
    return invoke_getBlockId(pos.x, pos.y, pos.z);
}
int Level::invoke_getBlockData(BlockPos const &pos)
{
    return invoke_getBlockData(pos.x, pos.y, pos.z);
}

} // namespace mc
