#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

namespace ksys::act {

class Actor;
class ActorLinkConstDataAccess;

/// Gets the position of the StopTimerPos locator (or the position of the actor by default).
void getStopTimerPos(sead::Vector3f* pos, Actor* actor);
/// @return false if there is no actor.
bool getStopTimerPos(sead::Vector3f* pos, const ActorLinkConstDataAccess& accessor);
/// Gets a matrix that is located at the StopTimerPos locator and only scaled by the actor's scale.
void getStopTimerMtx(sead::Matrix34f* mtx, Actor* actor);

}  // namespace ksys::act
