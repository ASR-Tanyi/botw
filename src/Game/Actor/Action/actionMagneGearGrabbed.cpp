#include "Game/Actor/Action/actionMagneGearGrabbed.h"
#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

MagneGearGrabbed::MagneGearGrabbed(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MagneGearGrabbed::~MagneGearGrabbed() = default;

bool MagneGearGrabbed::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MagneGearGrabbed::enter_(ksys::act::ai::InlineParamPack* params) {
    _34 = false;
    mTimer.reset(60.0f);
    if (mMagneGearAcceptorStateMaybe) {
        if (auto* body = mActor->getMainBody())
            body->changeMotionType(ksys::phys::MotionType::Dynamic);
        mMagneGearAcceptorStateMaybe = 0;
    }
    mFlags.set(Flag::Changeable);
}

void MagneGearGrabbed::leave_() {
    ksys::act::ai::Action::leave_();
}

void MagneGearGrabbed::loadParams_() {
    getStaticParam(&mConnectDistance_s, "ConnectDistance");
}

void MagneGearGrabbed::calc_() {
    if (!(mTimer.value <= sead::Mathf::epsilon()))
        mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon()) {
        findNearestMagneGearAcceptor();
        updateGrabbedTransform();
    }
}

}  // namespace uking::action
