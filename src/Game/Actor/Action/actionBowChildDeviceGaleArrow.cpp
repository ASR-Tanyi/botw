#include "Game/Actor/Action/actionBowChildDeviceGaleArrow.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

BowChildDeviceGaleArrow::BowChildDeviceGaleArrow(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BowChildDeviceGaleArrow::~BowChildDeviceGaleArrow() = default;

bool BowChildDeviceGaleArrow::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BowChildDeviceGaleArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void BowChildDeviceGaleArrow::leave_() {
    ksys::act::ai::Action::leave_();
}

void BowChildDeviceGaleArrow::loadParams_() {
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mRotateSpeedMax_s, "RotateSpeedMax");
    getStaticParam(&mRotateAccel_s, "RotateAccel");
    getStaticParam(&mRotateOffset_s, "RotateOffset");
    getStaticParam(&mCenterOffset_s, "CenterOffset");
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mXRotateAngle_d, "XRotateAngle");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

void BowChildDeviceGaleArrow::calc_() {
    ksys::act::ai::Action::calc_();
}

bool BowChildDeviceGaleArrow::handleMessage_(const ksys::Message* message) {
    if (message && message->getBrokerId() == u32(-1)) {
        if (message->getType() == ksys::MessageType(0x8000052)) {
            _60 = 1;
            return true;
        }
        if (message->getType() == ksys::MessageType(0x8000051)) {
            _64 = true;
            return true;
        }
    }
    return false;
}

}  // namespace uking::action
