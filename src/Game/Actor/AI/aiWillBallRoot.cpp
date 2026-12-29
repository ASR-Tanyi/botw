#include "Game/Actor/AI/aiWillBallRoot.h"
#include "Game/Actor/actMagneComponent.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

WillBallRoot::WillBallRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WillBallRoot::~WillBallRoot() = default;

bool WillBallRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WillBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void WillBallRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WillBallRoot::loadParams_() {
    getStaticParam(&mMagneLightningTime_s, "MagneLightningTime");
    getStaticParam(&mMinimizedTime_s, "MinimizedTime");
    getStaticParam(&mImmidiateLightningXZ_s, "ImmidiateLightningXZ");
    getStaticParam(&mImmidiateLightningY_s, "ImmidiateLightningY");
    getStaticParam(&mImmidiateLightningXZTarget_s, "ImmidiateLightningXZTarget");
    getStaticParam(&mImmidiateLightningYTarget_s, "ImmidiateLightningYTarget");
    getStaticParam(&mLightningTimeMinimizeDist_s, "LightningTimeMinimizeDist");
    getStaticParam(&mIsExplode_s, "IsExplode");
    getMapUnitParam(&mCount_m, "Count");
}

// NON_MATCHING: the last branch is placed differently
bool WillBallRoot::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x3000007)) {
        mActor->sleep(ksys::act::BaseProc::SleepWakeReason::_0);
        return true;
    }

    if (!isCurrentChild("待機"))
        return _120.receive(*message);
    if (_90.isReceived())
        return false;
    auto* magne = mActor->getMagneComponent();
    if (magne && magne->isMagneGrabbed())
        return false;
    if (!_90.receive(*message))
        return false;
    const s32 type = _90.mPayload.getData()._48;
    if (type == 2 || type == 3) {
        _90.reset();
        return false;
    }
    return true;
}

}  // namespace uking::ai
