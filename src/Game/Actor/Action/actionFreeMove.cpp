#include "Game/Actor/Action/actionFreeMove.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

FreeMove::FreeMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

FreeMove::~FreeMove() = default;

bool FreeMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void FreeMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void FreeMove::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->sub_7100F5F458(mPrevState);
}

void FreeMove::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mSpeedAddRate_s, "SpeedAddRate");
    getStaticParam(&mAngleSpeed_s, "AngleSpeed");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsIgnoreSameAS_s, "IsIgnoreSameAS");
    getStaticParam(&mAllowPitchRotation_s, "AllowPitchRotation");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

void FreeMove::calc_() {
    auto* controller = mActor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }
    if (isMoveFinished()) {
        setFinished();
        return;
    }
    if (isMoveFailed()) {
        setFailed();
        return;
    }
    ++_40;
    calcMove(controller);
}

bool FreeMove::initMove(ksys::phys::CharacterController* controller) {
    if (!controller)
        return false;
    mMoveDir = controller->getFrontDir();
    setMoveSpeedMaybe(controller->getMoveSpeed());
    return true;
}

void FreeMove::setMoveSpeedMaybe(f32 speed) {
    mMoveSpeed.value = speed;
    mMoveSpeed.prev_value = speed;
}

bool FreeMove::isMoveFinished() {
    return true;
}

bool FreeMove::isMoveFailed() {
    return false;
}

f32 FreeMove::getMoveSpeed() {
    return *mSpeed_s;
}

void FreeMove::updateMoveSpeed(f32 speed, ksys::phys::CharacterController* controller) {
    const f32 target_speed = speed * 30.0f;
    mMoveSpeed.lerp(target_speed, *mSpeedAddRate_s, target_speed, 0.005f);
    controller->setMoveSpeed(mMoveSpeed.value);
}

}  // namespace uking::action
