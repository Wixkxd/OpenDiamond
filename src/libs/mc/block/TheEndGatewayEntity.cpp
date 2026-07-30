#include "TheEndGatewayEntity.hpp"

#include <libs/mc/nbt/CompoundTag.hpp>

namespace mc
{

void TheEndGatewayEntity::setTeleportTo(const mc::BlockPos &pos)
{
    mc::CompoundTag *rootTag = mc::CompoundTag::__ct(nullptr);
    mc::CompoundTag *ExitPortal = mc::CompoundTag::__ct(nullptr);

    save(rootTag);

    ExitPortal->putInt(L"X", pos.x);
    ExitPortal->putInt(L"Y", pos.y);
    ExitPortal->putInt(L"Z", pos.z);
    rootTag->put(L"ExitPortal", ExitPortal);
    rootTag->putBoolean(L"ExactTeleport", true);

    load(rootTag);
}

} // namespace mc
