#include "KingSystem/ActorSystem/actActorBoneControl.h"

namespace ksys::act {

ActorBoneControl::ActorBoneControl() = default;

void ActorBoneControl::finalize() {
    if (!mControl)
        return;

    mControl->finalize();
    delete mControl;
    mControl = nullptr;
}

void ActorBoneControl::initBones() {
    if (mControl)
        mControl->initBones();
}

void ActorBoneControl::calc() {
    if (mControl)
        mControl->calc();
}

void ActorBoneControl::pause() {
    if (mControl)
        mControl->pause();
}

void ActorBoneControl::resume() {
    if (mControl)
        mControl->resume();
}

void ActorBoneControl::pauseAndReset(bool reset_angles) {
    if (mControl)
        mControl->pauseAndReset(reset_angles);
}

void ActorBoneControl::setRotSpeedMaybe(f32 speed) {
    if (mControl)
        mControl->setRotSpeedMaybe(speed);
}

BoneControlSpine* getBoneControlSpine(ActorBoneControl* control) {
    if (!control)
        return nullptr;
    return control->getControl() ? &control->getControl()->getSpine() : nullptr;
}

bool getNeckBaseOffset(sead::Vector3f* offset, const ActorBoneControl* control) {
    if (!control)
        return false;

    auto* bone_control = control->getControl();
    if (!bone_control)
        return false;

    bone_control->getSpine().getNeckBaseOffset(offset);
    return true;
}

}  // namespace ksys::act
