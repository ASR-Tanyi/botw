#include "Game/Actor/AI/aiLeaderDistanceSelector.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LeaderDistanceSelector::LeaderDistanceSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LeaderDistanceSelector::~LeaderDistanceSelector() = default;

bool LeaderDistanceSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LeaderDistanceSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void LeaderDistanceSelector::changeToInsideChild() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mLeaderActor_d, &accessor);
    const auto& actor_mtx = accessor.getActorMtx();
    sead::Vector3f pos;
    actor_mtx.getTranslation(pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    params.addFloat(*mBoundaryDistance_s, "KeepTargetRange", -1);
    changeChild("内側", &params);
}

void LeaderDistanceSelector::changeToOutsideChild() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mLeaderActor_d, &accessor);
    const auto& actor_mtx = accessor.getActorMtx();
    sead::Vector3f pos;
    actor_mtx.getTranslation(pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("外側", &params);
}

void LeaderDistanceSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LeaderDistanceSelector::loadParams_() {
    getStaticParam(&mBoundaryDistance_s, "BoundaryDistance");
    getStaticParam(&mOverlapDistance_s, "OverlapDistance");
    getDynamicParam(&mLeaderActor_d, "LeaderActor");
}

}  // namespace uking::ai
