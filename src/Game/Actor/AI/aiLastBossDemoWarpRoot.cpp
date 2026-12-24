#include "Game/Actor/AI/aiLastBossDemoWarpRoot.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LastBossDemoWarpRoot::LastBossDemoWarpRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LastBossDemoWarpRoot::~LastBossDemoWarpRoot() = default;

bool LastBossDemoWarpRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LastBossDemoWarpRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToPreWarp();
    clearBoneControlLookAt(mActor);
}

void LastBossDemoWarpRoot::calc_() {
    auto* child = getCurrentChild();
    if (!child) {
    } else if (!child->isFinished() && !child->isFailed()) {
    } else if (isCurrentChild("ワープ前")) {
        changeToWarp();
    } else if (isCurrentChild("ワープ")) {
        changeToPostWarp();
    } else if (!isCurrentChild("ワープ後")) {
    } else if (child->isFinished()) {
        setFinished();
    } else {
        setFailed();
    }
}

void LastBossDemoWarpRoot::leave_() {
    restoreAfterWarp();
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_20);
}

void LastBossDemoWarpRoot::loadParams_() {
    getStaticParam(&mIsPartsActorTgOn_s, "IsPartsActorTgOn");
}

void LastBossDemoWarpRoot::changeToPreWarp() {
    ksys::act::ai::InlineParamPack params;
    params.addBool(true, "IsPartsWarpEffectSync", -1);
    changeChild("ワープ前", &params);
}

void LastBossDemoWarpRoot::changeToWarp() {
    changeChild("ワープ");
}

void LastBossDemoWarpRoot::changeToPostWarp() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(sead::Vector3f::zero, "TargetPos", -1);
    params.addBool(false, "IsKeepDisableDraw", -1);
    params.addBool(*mIsPartsActorTgOn_s, "IsPartsActorTgOn", -1);
    params.addBool(true, "IsPartsWarpEffectSync", -1);
    changeChild("ワープ後", &params);
}

}  // namespace uking::ai
