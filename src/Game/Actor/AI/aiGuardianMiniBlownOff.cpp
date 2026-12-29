#include "Game/Actor/AI/aiGuardianMiniBlownOff.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

GuardianMiniBlownOff::GuardianMiniBlownOff(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GuardianMiniBlownOff::~GuardianMiniBlownOff() {
    if (mMessageSender) {
        delete mMessageSender;
        mMessageSender = nullptr;
    }
}

bool GuardianMiniBlownOff::init_(sead::Heap* heap) {
    mMessageSender = new (heap) act::MessageSenderBlowOffSpin(mActor);
    return mMessageSender != nullptr;
}

void GuardianMiniBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    startBlowOffSpin(1.0f);
    changeChild("ふっとび", params);
}

void GuardianMiniBlownOff::calc_() {}

void GuardianMiniBlownOff::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GuardianMiniBlownOff::loadParams_() {
    getStaticParam(&mRotNeckAngle_s, "RotNeckAngle");
    getStaticParam(&mRotNeckSpeed_s, "RotNeckSpeed");
}

// NON_MATCHING: the order of the operands when the direction is rotated
void GuardianMiniBlownOff::startBlowOffSpin(f32 speed_ratio) {
    if (!mActor)
        return;

    sead::Vector3f axis = sead::Vector3f::ey;
    axis *= *mRotNeckAngle_s;
    if (auto* damage_mgr = act::getDamageManager(mActor)) {
        sead::Vector3f dir;
        sead::Matrix34f mtx;
        if (damage_mgr->getDamageDir(&dir) && damage_mgr->getAttackSourceMtx(&mtx)) {
            dir.y = 0;
            dir.normalize();
            dir.set(dir.dot(mtx.getBase(0)), dir.dot(mtx.getBase(1)), dir.dot(mtx.getBase(2)));
            sead::Vector3f rot_axis;
            f32 angle;
            ksys::util::calcRotationAxisAndAngle(&rot_axis, &angle, dir, sead::Vector3f::ez,
                                                 sead::Vector3f::ey);
            if (rot_axis.y < 0)
                axis = -axis;
        }
    }

    act::MessageBlowOffSpinData data;
    data._0 = axis;
    data._c = *mRotNeckSpeed_s * speed_ratio;
    data._10 = false;
    mMessageSender->mPayload.set(data);
    mMessageSender->sendMessage(*mActor->getMesTransceiverId(), true);
}

bool GuardianMiniBlownOff::handleMessage_(const ksys::Message* message) {
    if (mMessageReceiver.receive(*message) && mMessageReceiver.mPayload.getData()._10) {
        setFinished();
        return true;
    }
    return false;
}

}  // namespace uking::ai
