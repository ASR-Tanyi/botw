#include "Game/Actor/Action/actionLevelFlyLook.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

LevelFlyLook::LevelFlyLook(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LevelFlyLook::~LevelFlyLook() = default;

bool LevelFlyLook::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LevelFlyLook::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;

    controller->sub_7100F5F458(ksys::phys::CharacterState::Climbing);
    auto* actor = mActor;
    mSpeedY = actor->getVelocity().y;
    mRotSpeedY = actor->getAngVelocity().y;
    act::initActorRotationMatrix2(&mRotMtx, actor);
    actor->getMtx().getTranslation(mStartPos);
    mTimer.reset(8.0f);
    _a4 = mStartPos.y;
    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
}

void LevelFlyLook::leave_() {
    ksys::act::ai::Action::leave_();
}

void LevelFlyLook::loadParams_() {
    getStaticParam(&mHeight_s, "Height");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void LevelFlyLook::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
