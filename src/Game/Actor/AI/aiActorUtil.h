#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::ai {

void callDeleteAndCreateDropAndEmit(ksys::act::Actor* actor, s32 emit_type);
void stopThrownPhysics(ksys::act::Actor* actor);

void clearBoneControlLookAt(ksys::act::Actor* actor);
void clearBoneControlLookAnglesMaybe(ksys::act::Actor* actor);
void resumeActorBoneControl(ksys::act::Actor* actor);

}  // namespace uking::ai
