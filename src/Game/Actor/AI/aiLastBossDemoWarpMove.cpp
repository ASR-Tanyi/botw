#include "Game/Actor/AI/aiLastBossDemoWarpMove.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LastBossDemoWarpMove::LastBossDemoWarpMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LastBossDemoWarpMove::~LastBossDemoWarpMove() = default;

bool LastBossDemoWarpMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LastBossDemoWarpMove::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToWarpDisappear();
    clearBoneControlLookAt(mActor);
}

void LastBossDemoWarpMove::calc_() {
    auto* child = getCurrentChild();
    if (!child) {
    } else if (!child->isFinished() && !child->isFailed()) {
    } else if (isCurrentChild("ワープ消失")) {
        changeToWarpMove();
    } else if (isCurrentChild("ワープ移動"))
        setFinished();
}

void LastBossDemoWarpMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LastBossDemoWarpMove::loadParams_() {}

void LastBossDemoWarpMove::changeToWarpDisappear() {
    ksys::act::ai::InlineParamPack params;
    params.addBool(true, "IsPartsWarpEffectSync", -1);
    changeChild("ワープ消失", &params);
}

void LastBossDemoWarpMove::changeToWarpMove() {
    changeChild("ワープ移動");
}

}  // namespace uking::ai
