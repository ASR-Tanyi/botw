#include "Game/Actor/Action/actionGearRotate.h"
#include <cmath>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Sound/sndUtil.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::action {

GearRotate::GearRotate(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GearRotate::~GearRotate() {
    if (mSLinkHandle) {
        delete mSLinkHandle;
        mSLinkHandle = nullptr;
    }
}

bool GearRotate::init_(sead::Heap* heap) {
    mSLinkHandle = new (heap) xlink2::HandleSLink;
    return true;
}

void GearRotate::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (*mIsTwoWayGear_s) {
        if (auto* body = actor->getMainBody()) {
            sead::Vector3f velocity = body->getAngularVelocity();
            f32 speed = velocity.length();
            velocity.normalize();
            sead::Vector3f axis = actor->getMtx().getBase(2);
            axis.normalize();
            if (velocity.dot(axis) < 0)
                speed = -speed;
            mSpeed.value = speed;
            mSpeed.prev_value = speed;
        }
        mTargetSpeed = *mRotateSpeed_m;
        if (*mDgnRotDir_m == 0)
            mTargetSpeed = -mTargetSpeed;
        if (*mIsReverse_s)
            mTargetSpeed = -mTargetSpeed;
    } else {
        f32 speed = *mRotateSpeed_m;
        if (*mDgnRotDir_m == 0)
            speed = -speed;
        if (*mIsReverse_s)
            speed = -speed;
        mSpeed.value = speed;
        mSpeed.prev_value = speed;
        mTargetSpeed = speed;
    }
    actor->emitBasicSigOn();
    actor->getMtx().getBase(mPrevSideDir, 0);
    updateStopCheckAngle();
}

void GearRotate::leave_() {
    if (mSLinkHandle)
        ksys::xlink::fadeHandle(*mSLinkHandle);
}

void GearRotate::loadParams_() {
    getStaticParam(&mStopCheckSpdRate_s, "StopCheckSpdRate");
    getStaticParam(&mCheckSpdIdlingRate_s, "CheckSpdIdlingRate");
    getStaticParam(&mIsReverse_s, "IsReverse");
    getStaticParam(&mIsTwoWayGear_s, "IsTwoWayGear");
    getMapUnitParam(&mDgnRotDir_m, "DgnRotDir");
    getMapUnitParam(&mRotateSpeed_m, "RotateSpeed");
}

// NON_MATCHING: regalloc, and the condition for emitting the signal is compiled differently
void GearRotate::calc_() {
    auto* actor = mActor;
    mSpeed.chase(mTargetSpeed, *mRotateSpeed_m * 0.04f);
    mSpeed.updateStats();

    if (auto* body = actor->getMainBody()) {
        sead::Vector3f velocity = actor->getMtx().getBase(2);
        velocity.normalize();
        velocity *= mSpeed.value;
        body->setAngularVelocity(velocity, sead::Mathf::epsilon());
    }

    if (*mIsTwoWayGear_s) {
        if (!actor->checkLinkBasicSig())
            actor->emitBasicSigOn();
    } else {
        const f32 dot = actor->getMtx().getBase(0).dot(mPrevSideDir);
        const f32 threshold = std::cos(mStopCheckAngle);
        updateStopCheckAngle();
        if (!actor->checkLinkBasicSig() && !(dot >= threshold))
            actor->emitBasicSigOn();
        else if (actor->checkLinkBasicSig() && dot >= threshold)
            actor->emitBasicSigOff();
    }
    actor->getMtx().getBase(mPrevSideDir, 0);

    if (mSLinkHandle) {
        if (sead::Mathf::abs(mSpeed.value) > 0) {
            if (!ksys::xlink::isHandleActive(*mSLinkHandle))
                ksys::snd::searchAndEmitSLink(actor, "Roll", mSLinkHandle);
        } else {
            ksys::xlink::fadeHandle(*mSLinkHandle);
        }
    }
}

void GearRotate::updateStopCheckAngle() {
    mStopCheckAngle =
        *mRotateSpeed_m * *mStopCheckSpdRate_s * ksys::VFR::instance()->getDeltaFrame() / 30.0f;
}

bool GearRotate::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x3000003))
        mActor->emitBasicSigOff();
    return false;
}

}  // namespace uking::action
