#include "Game/Actor/Behavior/behaviorSetBoneControlNoSlow.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorBoneControl.h"

namespace uking::behavior {

SetBoneControlNoSlow::SetBoneControlNoSlow(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetBoneControlNoSlow::~SetBoneControlNoSlow() = default;

bool SetBoneControlNoSlow::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetBoneControlNoSlow::enter() {
    auto* bone_control = mActor->getBoneControl();
    f32 rate;
    if (!act::isSlowTimeMaybe())
        rate = 1.0f;
    else if (!(act::cSlowTimeRate > 0.001f))
        rate = 1.0f;
    else
        rate = 1.0f / act::cSlowTimeRate;
    if (bone_control)
        bone_control->setRotSpeedMaybe(rate);
}

void SetBoneControlNoSlow::calc() {}

// FIXME: implement
void SetBoneControlNoSlow::leave() {
    if (auto* bone_control = mActor->getBoneControl())
        bone_control->setRotSpeedMaybe(1.0f);
}

void SetBoneControlNoSlow::loadParams() {}

}  // namespace uking::behavior
