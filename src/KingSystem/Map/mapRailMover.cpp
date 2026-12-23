#include "KingSystem/Map/mapRailMover.h"
#include "KingSystem/Map/mapRail.h"

namespace ksys::map {

RailMover::RailMover() = default;

void RailMover::reset() {
    mCurrentPos.reset();
    mNextPos.reset();
    mDirection = 1;
}

bool RailMover::hasRail() const {
    return mNextPos.rail != nullptr;
}

void RailMover::getDir(sead::Vector3f* dir) const {
    *dir = mCurrentPos.dir;
    if ((mNextPos.pos - mCurrentPos.pos).dot(*dir) < 0) {
        dir->x = -dir->x;
        dir->y = -dir->y;
        dir->z = -dir->z;
    }
}

void RailMover::getNextDir(sead::Vector3f* dir) const {
    *dir = mNextPos.dir;
    if ((mNextPos.pos - mCurrentPos.pos).dot(*dir) < 0) {
        dir->x = -dir->x;
        dir->y = -dir->y;
        dir->z = -dir->z;
    }
}

void RailMover::copyFrom(const RailMover& other) {
    mCurrentPos = other.mCurrentPos;
    mNextPos = other.mNextPos;
    mDirection = other.mDirection;
}

bool RailMover::isAtEnd() const {
    if (mNextPos.progress == 0)
        return true;
    return mNextPos.progress == f32(mNextPos.rail->getNumPoints() - 1);
}

bool RailMover::isClosed() const {
    return mCurrentPos.rail->isClosed();
}

// NON_MATCHING: the comparison with -1 uses a register instead of an immediate
void RailMover::setDirection(s32 direction) {
    mDirection = direction == 1 || direction == -1 ? direction : 1;
}

}  // namespace ksys::map
