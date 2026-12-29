#include "Game/Actor/AI/aiTreasureBoxRoot.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

TreasureBoxRoot::TreasureBoxRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TreasureBoxRoot::~TreasureBoxRoot() = default;

bool TreasureBoxRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TreasureBoxRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void TreasureBoxRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TreasureBoxRoot::loadParams_() {
    getStaticParam(&mInGroundOffsetY_s, "InGroundOffsetY");
    getStaticParam(&mInGroundScale_s, "InGroundScale");
    getStaticParam(&mOnGroundOffsetY_s, "OnGroundOffsetY");
    getStaticParam(&mOnGroundScale_s, "OnGroundScale");
    getStaticParam(&mJumpPower_s, "JumpPower");
    getStaticParam(&mDebugDraw_s, "DebugDraw");
    getMapUnitParam(&mIsInGround_m, "IsInGround");
    getMapUnitParam(&mEnableRevival_m, "EnableRevival");
}

bool TreasureBoxRoot::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x3000007)) {
        const bool* become_pre_actor = mEnableRevival_m;
        auto* actor = mActor;
        if (*become_pre_actor)
            actor->becomePreActor(true, false);
        else
            actor->sleep(ksys::act::BaseProc::SleepWakeReason::_0);
        return true;
    }
    return false;
}

}  // namespace uking::ai
