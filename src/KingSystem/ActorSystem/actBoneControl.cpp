#include "KingSystem/ActorSystem/actBoneControl.h"

namespace ksys::act {

BoneControl::BoneControl(Actor* actor) : mActor(actor), mSpine(actor), mEyeball(actor) {}

void BoneControl::reset() {
    mSpine.reset();
    mEyeball.reset();
}

void BoneControl::setLookAtPos(const sead::Vector3f& pos) {
    mSpine.setLookAtPos(pos);
    mEyeball.setLookAtPos(pos);
}

void BoneControl::startLookAt() {
    if (mEyeball.mStateFlags & BoneControlSpine::StateFlag_Valid)
        mEyeball.mStateFlags |= BoneControlSpine::StateFlag_LookAt;
    if (mSpine.mStateFlags & BoneControlSpine::StateFlag_Valid)
        mSpine.mStateFlags |= BoneControlSpine::StateFlag_LookAt;
}

void BoneControl::stopLookAt() {
    mSpine.mStateFlags &= ~0xc02;
    mEyeball.mStateFlags &= ~0xc02;
}

void BoneControl::pause() {
    mSpine.mStateFlags |= BoneControlSpine::StateFlag_Paused;
    mEyeball.mStateFlags |= BoneControlSpine::StateFlag_Paused;
}

void BoneControl::resume() {
    mSpine.mStateFlags &= ~BoneControlSpine::StateFlag_Paused;
    mEyeball.mStateFlags &= ~BoneControlSpine::StateFlag_Paused;
}

}  // namespace ksys::act
