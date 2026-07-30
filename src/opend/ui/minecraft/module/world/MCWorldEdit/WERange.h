#pragma once

#include <libs/mc/util/BlockPos.hpp>

#include "utils/Vec3i.h"


namespace we
{

class WERange
{
private:
    Vec3i startPos;
    Vec3i endPos;
    
    bool startPosSet{false};
    bool endPosSet{false};

public:
    void setStartPos(const Vec3i &pos)
    {
        startPos = pos;
        startPosSet = true;
    }

    void setEndPos(const Vec3i &pos)
    {
        endPos = pos;
        endPosSet = true;
    }

    void resetStartPos() { startPosSet = false; }
    void resetEndPos() { endPosSet = false; }
    void clear() { resetStartPos(); resetEndPos(); }
    bool isStartPosSet() const { return startPosSet; }
    bool isEndPosSet() const { return endPosSet; }
    bool isRangeSet() const { return isStartPosSet() && isEndPosSet(); }

    Vec3i getStartPos() const { return startPos; }
    Vec3i getEndPos() const { return endPos; }

    Vec3i getMinPos() const
    {
        return Vec3i(
            std::min(startPos.x, endPos.x),
            std::min(startPos.y, endPos.y),
            std::min(startPos.z, endPos.z)
        );
    }

    Vec3i getMaxPos() const
    {
        return Vec3i(
            std::max(startPos.x, endPos.x),
            std::max(startPos.y, endPos.y),
            std::max(startPos.z, endPos.z)
        );
    }
};

} // namespace we
