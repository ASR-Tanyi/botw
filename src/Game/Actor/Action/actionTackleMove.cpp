#include "Game/Actor/Action/actionTackleMove.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

TackleMove::TackleMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

TackleMove::~TackleMove() = default;

bool TackleMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TackleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    auto* controller = actor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }

    sead::Vector3f front_dir;
    actor->getMtx().getBase(front_dir, 2);
    front_dir.normalize();
    act::setCharacterControllerFrontDir(controller, front_dir);
    act::initActorRotationMatrix(&mRotMtx, actor);
    _58 = 0;
    _5c = 0;
    _60 = 1.0f;
}

void TackleMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void TackleMove::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFailAngle_s, "FailAngle");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void TackleMove::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
