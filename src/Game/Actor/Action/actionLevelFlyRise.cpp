#include "Game/Actor/Action/actionLevelFlyRise.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

LevelFlyRise::LevelFlyRise(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool LevelFlyRise::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LevelFlyRise::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;

    mCCAccessor.changeMotionType(controller, ksys::act::MotionType::Hover);
    auto* actor = mActor;
    mSpeed.value = actor->getVelocity().y;
    mSpeed.prev_value = actor->getVelocity().y;
    act::initActorRotationMatrix(&mRotMtx, actor);
    actor->getMtx().getTranslation(mStartPos);
    mTimer.reset(8.0f);
    mPrevHeightMaybe = mStartPos.y;
    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
}

void LevelFlyRise::leave_() {
    mCCAccessor.resetMotionType(mActor->getCharacterController());
}

void LevelFlyRise::loadParams_() {
    getStaticParam(&mHeight_s, "Height");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
}

void LevelFlyRise::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
