#pragma once

#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::map {

class Rail;

/// A position on a rail.
struct RailPos {
    RailPos() = default;
    RailPos(const RailPos&) = default;

    RailPos& operator=(const RailPos& other) {
        progress = other.progress;
        rail = other.rail;
        pos = other.pos;
        dir = other.dir;
        return *this;
    }

    sead::Vector3f pos{0, 0, 0};
    sead::Vector3f dir{0, 0, 0};
    f32 progress = 0.0f;
    const Rail* rail = nullptr;

    void reset() {
        progress = 0.0f;
        rail = nullptr;
        pos = sead::Vector3f::zero;
        dir = sead::Vector3f::zero;
    }
};
KSYS_CHECK_SIZE_NX150(RailPos, 0x28);

/// Moves a position along a rail.
class RailMover {
public:
    RailMover();
    virtual ~RailMover() = default;
    virtual void reset();
    virtual bool isAtEnd() const;
    /// @param pos  Set to the new position
    /// @param point_idx  Optional. Set to the index of the rail point that was reached
    virtual void move(f32 distance, sead::Vector3f* pos, s32* point_idx);

    void setRail(const Rail* rail, f32 progress);
    bool hasRail() const;
    /// Get the direction of the current position. It points towards the next position.
    void getDir(sead::Vector3f* dir) const;
    void getNextDir(sead::Vector3f* dir) const;
    void copyFrom(const RailMover& other);
    bool isClosed() const;
    /// @param direction  1 (forwards) or -1 (backwards)
    void setDirection(s32 direction);

    const RailPos& getCurrentPos() const { return mCurrentPos; }
    const RailPos& getNextPos() const { return mNextPos; }

protected:
    RailPos mCurrentPos;
    RailPos mNextPos;
    s8 mDirection = 1;
};
KSYS_CHECK_SIZE_NX150(RailMover, 0x60);

}  // namespace ksys::map
