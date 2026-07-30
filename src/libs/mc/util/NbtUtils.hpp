#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class Tag;
class CompoundTag;
class BlockPos;
class BlockState;

class NbtUtils
{
public:
    static bool compareNbt(Tag *arg1, Tag *arg2, bool arg3)
    {
        return ((bool(*)(Tag*,Tag*,bool))0x0322F3F4)(arg1, arg2, arg3);
    }
    static void readBlockPos(CompoundTag *arg1, BlockPos &arg2)
    {
        ((void(*)(CompoundTag*, BlockPos&))0x0322F904)(arg1, arg2);
    }
    static void writeBlockPos(BlockPos const &arg1)
    {
        ((void(*)(BlockPos const&))0x0322FB2C)(arg1);
    }
    static void mapToBlock(mstd::wstring &arg1, int &arg2)
    {
        ((void(*)(mstd::wstring&,int&))0x0322FD2C)(arg1, arg2);
    }
    static BlockState *readBlockState(CompoundTag *arg1)
    {
        return ((BlockState*(*)(CompoundTag*))0x03230CCC)(arg1);
    }
};

} // namespace mc
