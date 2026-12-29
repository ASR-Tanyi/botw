#include "Game/Actor/Action/actionSwitchWindmill.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

SwitchWindmill::SwitchWindmill(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool SwitchWindmill::init_(sead::Heap* heap) {
    _130 = 0;
    mRotSpeed = 0;
    return true;
}

void SwitchWindmill::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    mBoneHandle.setName(mTargetNodeName_s);
    if (auto* model = actor->getModel()) {
        actor->addBoneHandle(&mBoneHandle, false);
        mBoneKey.search(model, mTargetNodeName_s);
    }
}

void SwitchWindmill::leave_() {
    mActor->removeBoneHandle(&mBoneHandle);
    mBoneKey.remove();
}

void SwitchWindmill::loadParams_() {
    getStaticParam(&mSwRadTh_s, "SwRadTh");
    getStaticParam(&mSwRadAllowance_s, "SwRadAllowance");
    getStaticParam(&mRotAccel_s, "RotAccel");
    getStaticParam(&mMaxRotSpeed_s, "MaxRotSpeed");
    getStaticParam(&mTargetNodeName_s, "TargetNodeName");
}

void SwitchWindmill::calc_() {
    auto* actor = mActor;
    auto* chemical = actor->getChemicalStuff();
    f32 accel;
    f32 target_speed;
    if (chemical && (accel = chemical->getWindMaybe().length()) > 0) {
        target_speed = *mMaxRotSpeed_s;
    } else {
        accel = *mRotAccel_s;
        target_speed = 0;
    }
    sead::Mathf::chase(&mRotSpeed, target_speed, accel * ksys::VFR::instance()->getDeltaFrame());

    if (auto* model = actor->getModel()) {
        sead::Matrix34f mtx = sead::Matrix34f::ident;
        sead::Vector3f scale = sead::Vector3f::ones;
        if (mBoneKey.isValid()) {
            const auto& key = mBoneKey.getKey();
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneLocalMatrix(&mtx, &scale,
                                                                                    key.bone_index);
            sead::Matrix34f rot;
            rot.makeR(mtx.getBase(1) * mRotSpeed);
            mBoneHandle.setMtx(rot);
        }
    }

    if (mRotSpeed >= *mSwRadTh_s) {
        playAS("On", true, 0, 0, -1.0f);
        actor->emitBasicSigOn();
    } else if (mRotSpeed <= *mSwRadTh_s - *mSwRadAllowance_s) {
        playAS("Off", true, 0, 0, -1.0f);
        actor->emitBasicSigOff();
    }
}

bool SwitchWindmill::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x3000003))
        mActor->emitBasicSigOff();
    return false;
}

}  // namespace uking::action
