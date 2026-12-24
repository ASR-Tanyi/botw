#include "Game/Actor/AI/aiForestGiantRecognizeTarget.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

ForestGiantRecognizeTarget::ForestGiantRecognizeTarget(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

ForestGiantRecognizeTarget::~ForestGiantRecognizeTarget() = default;

bool ForestGiantRecognizeTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ForestGiantRecognizeTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000)) {
        ksys::act::ai::InlineParamPack params;
        params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("気づき", &params);
    } else {
        changeToFound();
    }
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_2000000);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
}

void ForestGiantRecognizeTarget::changeToFound() {
    clearBoneControlLookAt(mActor);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("発見", &params);
}

void ForestGiantRecognizeTarget::leave_() {
    clearBoneControlLookAt(mActor);
}

void ForestGiantRecognizeTarget::loadParams_() {}

}  // namespace uking::ai
