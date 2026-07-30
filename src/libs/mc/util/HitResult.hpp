#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mc
{

class Entity;

class HitResult
{
public:
    enum class Type
    {
        MISS,
        BLOCK,
        ENTITY
    };

    BlockPos blockPos;
    Type typeOfHit;
    Direction *direction;
    Vec3 *field_0x14;
    mc_boost::shared_ptr<Entity> field_0x18;

    static HitResult *__ct(HitResult *ptr, Vec3 *arg2, Direction const *arg3, BlockPos const &arg4)
    {
        return ((HitResult*(*)(HitResult*,Vec3*,Direction const*,BlockPos const&))0x024F398C)(ptr, arg2, arg3, arg4);
    }
    static HitResult *__ct(HitResult *ptr, Vec3 *arg2, Direction const *arg3)
    {
        return ((HitResult*(*)(HitResult*,Vec3*,Direction const*))0x024F3BA0)(ptr, arg2, arg3);
    }
    static HitResult *__ct(HitResult *ptr, mc_boost::shared_ptr<Entity> arg2)
    {
        return ((HitResult*(*)(HitResult*,mc_boost::shared_ptr<Entity>))0x024F3DAC)(ptr, arg2);
    }
    static HitResult *__ct(HitResult *ptr, HitResult::Type arg2, Vec3 *arg3, Direction const *arg4, BlockPos const &arg5)
    {
        return ((HitResult*(*)(HitResult*,HitResult::Type,Vec3*,Direction const*,BlockPos const&))0x024F3FE8)(ptr, arg2, arg3, arg4, arg5);
    }
    static HitResult *__ct(HitResult *ptr, mc_boost::shared_ptr<Entity> arg2, Vec3 *arg3)
    {
        return ((HitResult*(*)(HitResult*,mc_boost::shared_ptr<Entity>,Vec3*))0x024F41FC)(ptr, arg2, arg3);
    }
    BlockPos *getBlockPos()
    {
        return ((BlockPos*(*)(HitResult*))0x024F4384)(this);
    }


    //         hitResult["type"] = type;

    //     type["MISS"] = Type::MISS;
    //     type["BLOCK"] = Type::BLOCK;
    //     type["ENTITY"] = Type::ENTITY;

    //     mcTable.new_usertype<HitResult>
    //     (
    //         "HitResult",
    //         "blockPos", &HitResult::blockPos,
    //         "typeOfHit", &HitResult::typeOfHit
    //     );

};
MC_CHECK_SIZE(HitResult, 0x20);

} // namespace mc
