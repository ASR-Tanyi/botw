#include "Game/Actor/AI/aiDgnObj_DLC_CogWheel_Physics_Ctr.h"
#include "Game/GearMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

DgnObj_DLC_CogWheel_Physics_Ctr::DgnObj_DLC_CogWheel_Physics_Ctr(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

DgnObj_DLC_CogWheel_Physics_Ctr::~DgnObj_DLC_CogWheel_Physics_Ctr() = default;

bool DgnObj_DLC_CogWheel_Physics_Ctr::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DgnObj_DLC_CogWheel_Physics_Ctr::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void DgnObj_DLC_CogWheel_Physics_Ctr::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DgnObj_DLC_CogWheel_Physics_Ctr::loadParams_() {
    getStaticParam(&mStateRot_s, "StateRot");
}

bool DgnObj_DLC_CogWheel_Physics_Ctr::handleMessage_(const ksys::Message* message) {
    if (!message)
        return false;
    if (!GearMgr::instance())
        return false;

    if (message->getType() == ksys::MessageType(0x3000003)) {
        if (!isCurrentChild("無効")) {
            mActor->emitBasicSigOff();
            changeChild("無効");
        }
    } else if (message->getType() == ksys::MessageType(0x3000004)) {
        if (!isCurrentChild("atk有効")) {
            mActor->emitBasicSigOn();
            changeChild("atk有効");
        }
        return true;
    }
    return false;
}

}  // namespace uking::ai
