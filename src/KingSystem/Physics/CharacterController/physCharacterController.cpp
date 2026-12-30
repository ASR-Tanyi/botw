#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include <Havok/Physics2012/Collide/Shape/Convex/Capsule/hkpCapsuleShape.h>
#include <Havok/Physics2012/Dynamics/Entity/hkpRigidBody.h>
#include <Havok/Physics2012/Utilities/CharacterControl/CharacterRigidBody/hkpCharacterRigidBody.h>
#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/hkpCharacterContext.h>
#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/hkpCharacterStateManager.h>
#include <cmath>
#include "KingSystem/Physics/CharacterController/physCharacterControllerContactListener.h"
#include "KingSystem/Physics/CharacterController/physCharacterFormSet.h"
#include "KingSystem/Physics/CharacterController/physCharacterRigidBody.h"
#include "KingSystem/Physics/CharacterController/physCharacterRigidBodyListener.h"
#include "KingSystem/Physics/CharacterController/physCharacterStateFlying.h"
#include "KingSystem/Physics/CharacterController/physCharacterStateInAir.h"
#include "KingSystem/Physics/CharacterController/physCharacterStateOnGround.h"
#include "KingSystem/Physics/RigidBody/Shape/physCharacterPrismShape.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Physics/physConversions.h"
#include "KingSystem/System/VFR.h"

namespace ksys::phys {

void CharacterController::clearNoCharStandingOn(bool clear) {
    mRigidBody->setNoCharStandingOn(!clear);
}

void CharacterController::sub_7100F5E754(bool on) {
    mOnGroundState->set50(on);
}

void CharacterController::clearEntityMotionFlag10(bool clear) {
    mRigidBody->clearEntityMotionFlag10(clear);
    if (mFlags.isOn(0x2000)) {
        for (s32 i = 0; i < mFormBodies.size(); ++i) {
            if (auto* body = mFormBodies[i])
                body->clearEntityMotionFlag10(clear);
        }
    }
}

void CharacterController::setMoveSpeed(f32 speed) {
    mMoveSpeed = speed;
    if (speed != 0.0f)
        mFlags.set(0x20);
    mOnGroundState->setSpeed(speed);
    mInAirState->setSpeed(speed);
    mFlyingState->mSpeed = speed;
}

void CharacterController::sub_7100F5E850(f32 value) {
    if (value <= 0.0f)
        return;
    mCharacterRigidBody->_88 = value;
}

void CharacterController::sub_7100F5E864(bool a1) {
    const int deactivation_class = a1 ? 2 : 1;
    mCharacterRigidBody->getRigidBody()->getMotion()->setDeactivationClass(deactivation_class);
}

void CharacterController::updateFormFlags() {
    const s32 idx = mFormIdxMaybe;
    mFlags.change(0x400, mFormSet->getForm(idx).has_radius);
    mFlags.change(0x800, mFormSet->getForm(idx).is_centered);
    mFlags.change(0x1000, mFormSet->getForm(idx).has_foot_pos);
}

void CharacterController::sub_7100F5E938(bool on) {
    _118.change(0x8000, on);
}

bool CharacterController::isAddedToWorld() const {
    return mRigidBody->isAddedToWorld();
}

void CharacterController::setScale(f32 scale) {
    mScaleMaybe *= scale / mRigidBody->getScale();
    mRigidBody->setScale(scale);
    mRigidBody->updateShape();
    if (mFormBody) {
        mFormBody->setScale(scale);
        mFormBody->updateShape();
    }
}

void CharacterController::destroy() {
    if (mContactNoneCallback)
        mContactNoneCallback = nullptr;
    if (mWarpCallback)
        mWarpCallback = nullptr;

    if (_118.isOn(0x1000))
        System::instance()->unregisterCharacterController(this);

    mOnGroundState->mContactListener = nullptr;

    for (s32 i = 0; i < mFormBodies.size(); ++i) {
        if (mFormBodies[i]->isAddedToWorld())
            mFormBodies[i]->removeFromWorldImmediately();
    }
    mFormBody = nullptr;
    if (mRigidBody->isAddedToWorld())
        mRigidBody->removeFromWorldImmediately();

    mCharacterRigidBody->removeReference();
    delete mRigidBody;
    mContext->removeReference();
    delete mContactListener;
    mFormSet->releaseHavokShapes();
    delete mFormSet;
    for (s32 i = 0; i < mFormBodies.size(); ++i)
        delete mFormBodies[i];
    mFormBodies.freeBuffer();
    delete this;
}

void CharacterController::addToWorld() {
    if (_118.isOn(0x10000))
        return;
    mRigidBody->addToWorld();
}

void CharacterController::removeFromWorld() {
    _118.reset(0x10000);
    mFormBody = nullptr;
    for (s32 i = 0; i < mFormBodies.size(); ++i) {
        if (auto* body = mFormBodies[i])
            body->removeFromWorld();
    }
    mRigidBody->removeFromWorld();
}

bool CharacterController::removeFromWorldAndResetLinks() {
    for (s32 i = 0; i < mFormBodies.size(); ++i) {
        if (auto* body = mFormBodies[i]) {
            if (!body->removeFromWorldAndResetLinks())
                return false;
        }
    }
    return mRigidBody->removeFromWorldAndResetLinks();
}

void CharacterController::setUserTag(UserTag* tag) {
    mRigidBody->setUserTag(tag);
    if (mFlags.isOn(0x2000)) {
        for (s32 i = 0; i < mFormBodies.size(); ++i) {
            if (auto* body = mFormBodies[i])
                body->setUserTag(tag);
        }
    }
}

UserTag* CharacterController::getUserTag() const {
    return mRigidBody->getUserTag();
}

void CharacterController::setSystemGroupHandler(SystemGroupHandler* handler) {
    mRigidBody->setSystemGroupHandler(handler);
}

void CharacterController::setFrontDir(const sead::Vector3f& dir) {
    mFrontDir = dir;
}

void CharacterController::sub_7100F5EDD8(f32 value) {
    _fc = value;
}

void CharacterController::sub_7100F5EDE0(f32 value) {
    _100 = value;
}

void CharacterController::setUpDir(const sead::Vector3f& dir) {
    loadFromVec3(&mCharacterRigidBody->m_up, dir);
}

sead::Vector3f CharacterController::getHavokUpDir() const {
    sead::Vector3f dir;
    storeToVec3(&dir, mCharacterRigidBody->m_up);
    return dir;
}

void CharacterController::setGravity(const sead::Vector3f& gravity) {
    if (mFlags.isOn(4))
        return;

    mGravity = gravity;
    const f32 length = mGravity.length();
    if (length > 0.0f)
        mGravityDir.setScale(mGravity, 1.0f / length);
}

void CharacterController::setGravityFactor(f32 factor) {
    mFlags.set(0x20);
    mGravityFactor = factor;
}

void CharacterController::setMaxFallSpeedMaybe(f32 speed) {
    mMaxFallSpeedMaybe = speed;
}

void CharacterController::setMaxForce(f32 force) {
    mCharacterRigidBody->m_maxForce = force;
}

void CharacterController::sub_7100F5EEE0(f32 value) {
    _220 = value;
}

f32 CharacterController::sub_7100F5EEE8() const {
    return _130;
}

void CharacterController::setTimeScaleMaybe(f32 scale) {
    mTimeScaleMaybe = scale;
}

f32 CharacterController::getTimeScaleMaybe() const {
    return mTimeScaleMaybe;
}

f32 CharacterController::getMoveSpeed() const {
    return mMoveSpeed;
}

void CharacterController::sub_7100F5EF08(bool on) {
    _118.change(1, on);
    mFlags.set(0x20);
}

void CharacterController::sub_7100F5EF30(f32 scale) {
    const f32 max = (scale > 1.0f ? 5.0f : 1.0f) * scale * 100.0f;
    mRigidBody->setMaxLinearVelocity(max);
    mCharacterRigidBody->m_maxSpeedForSimplexSolver = max;
}

f32 CharacterController::getRadius1() const {
    return mFormSet->getForm(mFormIdxMaybe).radius;
}

f32 CharacterController::getRadius2() const {
    return mFormSet->getForm(mFormIdxMaybe).radius;
}

f32 CharacterController::sub_7100F5EFD8() const {
    return mFormSet->getForm(mFormIdxMaybe)._18;
}

f32 CharacterController::sub_7100F5F000() const {
    return mFormSet->getForm(mFormIdxMaybe)._1c;
}

const sead::Vector3f& CharacterController::getFootPos() const {
    return mFormSet->getForm(mFormIdxMaybe).foot_pos;
}

f32 CharacterController::sub_7100F5F050() const {
    return 0.0f;
}

f32 CharacterController::sub_7100F5F058() const {
    return 1.0f;
}

void CharacterController::sub_7100F5F060(const sead::Vector3f& value) {
    _ec = value;
}

void CharacterController::sub_7100F5F07C(f32 value) {
    mOnGroundState->getParam1()._0 = value;
}

bool CharacterController::isSlidingMaybe() const {
    return mContext->getState() == HK_CHARACTER_ON_GROUND && mOnGroundState->_54 == 1;
}

CharacterState CharacterController::getState() const {
    return CharacterState(mContext->getState());
}

f32 CharacterController::sub_7100F5F100() const {
    return mFormSet->getForm(mFormIdxMaybe)._18;
}

bool CharacterController::sub_7100F5F128() const {
    return mFlags2.isOn(1);
}

const sead::Vector3f& CharacterController::sub_7100F5F134() const {
    return mListener->_1c;
}

const sead::Vector3f& CharacterController::sub_7100F5F140() const {
    return mListener->_28;
}

bool CharacterController::sub_7100F5F14C() const {
    if (mContext->getState() == HK_CHARACTER_CLIMBING ||
        mContext->getState() == HK_CHARACTER_IN_AIR) {
        sead::Vector3f normal;
        if (!getGroundNormal(&normal))
            return false;
        if (mContactListener->_68) {
            const f32 dot = sead::Vector3f::ey.dot(normal);
            const f32 cos = mCharacterRigidBody->m_maxSlopeCosine;
            if (dot < sead::Mathf::sqrt(1.0f - cos * cos))
                return true;
        }
    } else if (mContext->getState() == HK_CHARACTER_ON_GROUND) {
        return mContactListener->_68;
    }
    return false;
}

bool CharacterController::getGroundNormal(sead::Vector3f* normal) const {
    if (mInput->m_surfaceInfo.m_supportedState == hkpSurfaceInfo::UNSUPPORTED)
        return false;
    if (normal)
        storeToVec3(normal, mInput->m_surfaceInfo.m_surfaceNormal);
    return true;
}

bool CharacterController::sub_7100F5F264() const {
    return mContactListener->_69;
}

// NON_MATCHING: the block that switches to another body is placed differently
bool CharacterController::changeFormMaybe(s32 form) {
    bool force = false;
    if (_118.isOn(0x10000)) {
        if (mFormIdxMaybe != form && mFormBodies.size() > form) {
            auto* body = mFormBodies[form];
            auto* current_body = mFormBody;
            if (body && body != current_body && current_body) {
                sead::Matrix34f mtx;
                current_body->getTransform(&mtx);
                mFormBody->removeFromWorld();
                mFormIdxMaybe = form;
                mFormBody = body;
                body->setTransform(mtx);
                mFormBody->addToWorld();
            }
        }
        force = true;
    }
    return changeForm(form, force);
}

bool CharacterController::changeForm(s32 form, bool force) {
    if (!force && mFormIdxMaybe == form)
        return false;

    bool changed = false;
    if (form < mFormSet->getNumForms() && mFormSet->getForm(form).hk_shape) {
        mFormIdxMaybe = form;
        mRigidBody->updateShape();
        changed = true;
    }
    updateFormFlags();
    return changed;
}

void CharacterController::changeState(CharacterState state) {
    const auto current_state = mContext->getState();
    switch (state.value()) {
    case CharacterState::OnGround:
    case CharacterState::Jumping:
        switch (current_state) {
        case HK_CHARACTER_IN_AIR:
        case HK_CHARACTER_CLIMBING: {
            sead::Vector3f velocity;
            mRigidBody->getLinearVelocity(&velocity);
            velocity.y = 0.0f;
            const f32 speed = velocity.normalize();
            if (speed >= 0.0001f)
                mFrontDir = velocity;
            setMoveSpeed(speed);
            break;
        }
        default:
            break;
        }
        break;
    default:
        break;
    }

    hkpCharacterOutput output;
    mContext->setState(hkpCharacterStateType(state.value()), *mInput, output);
    _120 = {0, 0, 0};
    mFlags.set(0x20);
}

void CharacterController::getLinearVelocity(sead::Vector3f* velocity) const {
    mRigidBody->getLinearVelocity(velocity);
}

// NON_MATCHING: the last flag mask is not loaded into a register
void CharacterController::updateMotionTypeRelatedFlags() {
    if (mFlags.isOn(0x3c0))
        return;

    bool on_ground = false;
    bool jumping = false;
    bool in_air = false;
    bool climbing = false;
    switch (getState()) {
    case CharacterState::OnGround:
        on_ground = true;
        break;
    case CharacterState::Jumping:
        jumping = true;
        break;
    case CharacterState::InAir:
        in_air = true;
        break;
    case CharacterState::Climbing:
        climbing = true;
        break;
    default:
        break;
    }

    mFlags.change(0x40, on_ground);
    mFlags.change(0x80, jumping);
    mFlags.change(0x100, in_air);
    mFlags.change(0x200, climbing);
}

void CharacterController::triggerScheduledMotionTypeChange() {
    if (mFlags.isOff(0x3c0))
        return;

    if (mFlags.isOn(0x40))
        changeState(CharacterState::OnGround);
    else if (mFlags.isOn(0x80))
        changeState(CharacterState::Jumping);
    else if (mFlags.isOn(0x100))
        changeState(CharacterState::InAir);
    else if (mFlags.isOn(0x200))
        changeState(CharacterState::Climbing);

    mFlags.reset(0x3c0);
}

void CharacterController::getPosition(sead::Vector3f* pos) const {
    getActiveBody()->getPosition(pos);
}

void CharacterController::setLinearVelocity(const sead::Vector3f& velocity) {
    setLinearVelocity(velocity, true, false);
    if (_118.isOn(0x10000))
        mFormBody->setLinearVelocity(velocity);
    if (velocity.x != 0.0f || velocity.y != 0.0f || velocity.z != 0.0f)
        mFlags.set(0x20);
}

void CharacterController::setLinearVelocity(const sead::Vector3f& velocity, bool update_front_dir,
                                            bool scale) {
    hkVector4f acceleration;
    loadFromVec3(&acceleration, velocity);
    const f32 inv_delta = 1.0f / System::instance()->get64();
    acceleration = toHkVec4(toVec3(acceleration) * inv_delta);
    mCharacterRigidBody->setLinearAccelerationToMassModifier(acceleration);

    sead::Vector3f scaled_velocity = velocity;
    if (scale)
        scaled_velocity *= mTimeScaleMaybe;
    mRigidBody->setLinearVelocity(scaled_velocity);

    if (update_front_dir) {
        sead::Vector3f dir = velocity;
        if (mContext->getState() == HK_CHARACTER_ON_GROUND ||
            mContext->getState() == HK_CHARACTER_JUMPING) {
            dir.y = 0.0f;
        }
        const f32 speed = dir.normalize();
        if (speed >= 0.0001f)
            mFrontDir = dir;
        setMoveSpeed(speed);
    }
}

void CharacterController::changePositionAndRotation(const sead::Matrix34f& mtx) {
    for (f32 x : mtx.a) {
        if (std::isnan(x))
            return;
    }

    sead::Vector3f linear_velocity, angular_velocity;
    computeVelocities(&linear_velocity, &angular_velocity, mtx);
    setLinearVelocity(linear_velocity);
    setAngularVelocity(angular_velocity);
}

void CharacterController::setAngularVelocity(const sead::Vector3f& velocity) {
    mRigidBody->setAngularVelocity(velocity);
    if (_118.isOn(0x10000))
        mFormBody->setAngularVelocity(velocity);
    if (velocity.x != 0.0f || velocity.y != 0.0f || velocity.z != 0.0f)
        mFlags.set(0x20);
}

void CharacterController::computeLinearVelocity(sead::Vector3f* velocity,
                                                const sead::Vector3f& target_pos) const {
    if (_118.isOn(0x10000)) {
        mFormBody->computeLinearVelocity(velocity, target_pos,
                                         TakeAngularVelocityIntoAccount{false});
    } else {
        mRigidBody->computeLinearVelocity(velocity, target_pos,
                                          TakeAngularVelocityIntoAccount{false});
    }
}

void CharacterController::computeVelocities(sead::Vector3f* linear_velocity,
                                            sead::Vector3f* angular_velocity,
                                            const sead::Matrix34f& mtx) const {
    if (_118.isOn(0x10000))
        mFormBody->computeVelocities(linear_velocity, angular_velocity, mtx);
    else
        mRigidBody->computeVelocities(linear_velocity, angular_velocity, mtx);
}

void CharacterController::changePosition(const sead::Vector3f& pos) {
    sead::Vector3f velocity;
    computeLinearVelocity(&velocity, pos);
    setLinearVelocity(velocity);
}

void CharacterController::changeRotation(const sead::Matrix34f& mtx) {
    sead::Vector3f linear_velocity, angular_velocity;
    computeVelocities(&linear_velocity, &angular_velocity, mtx);
    setAngularVelocity(angular_velocity);
}

void CharacterController::changeRotation(const sead::Quatf& rotation) {
    sead::Vector3f velocity;
    if (_118.isOn(0x10000))
        mFormBody->computeAngularVelocity(&velocity, rotation);
    else
        mRigidBody->computeAngularVelocity(&velocity, rotation);
    setAngularVelocity(velocity);
}

void CharacterController::changeRotation(const sead::Vector3f& front_dir) {
    sead::Vector3f linear_velocity, angular_velocity;
    sead::Matrix34f current_mtx;
    mRigidBody->getTransform(&current_mtx);

    sead::Vector3f side;
    side.setCross(sead::Vector3f::ey, front_dir);
    side.y = 0.0f;
    side.normalize();
    sead::Vector3f up;
    up.setCross(front_dir, side);
    up.normalize();

    sead::Matrix34f mtx;
    mtx.setBase(0, side);
    mtx.setBase(1, up);
    mtx.setBase(2, front_dir);
    mtx.setBase(3, sead::Vector3f::zero);
    computeVelocities(&linear_velocity, &angular_velocity, mtx);
    setAngularVelocity(angular_velocity);
}

void CharacterController::changeRotationFromUpDir(const sead::Vector3f& up_dir,
                                                  bool use_front_dir) {
    sead::Vector3f velocity;
    computeAngularVelocityFromUpDir(&velocity, up_dir, use_front_dir);
    setAngularVelocity(velocity);
}

void CharacterController::computeAngularVelocityFromUpDir(sead::Vector3f* velocity,
                                                          const sead::Vector3f& up_dir,
                                                          bool use_front_dir) const {
    sead::Vector3f linear_velocity;
    sead::Matrix34f current_mtx;
    mRigidBody->getTransform(&current_mtx);

    sead::Vector3f front;
    if (use_front_dir)
        front = mFrontDir;
    else
        current_mtx.getBase(front, 2);

    sead::Vector3f side;
    side.setCross(up_dir, front);
    side.normalize();
    front.setCross(side, up_dir);
    front.normalize();

    sead::Matrix34f mtx;
    mtx.setBase(0, side);
    mtx.setBase(1, up_dir);
    mtx.setBase(2, front);
    mtx.setBase(3, sead::Vector3f::zero);
    computeVelocities(&linear_velocity, velocity, mtx);
}

void CharacterController::addLinearVelocityInAir(const sead::Vector3f& velocity) {
    if (int(getState()) != CharacterState::Climbing && int(getState()) != CharacterState::InAir)
        return;

    sead::Vector3f new_velocity;
    mRigidBody->getLinearVelocity(&new_velocity);
    new_velocity += velocity;
    setLinearVelocity(new_velocity);
}

void CharacterController::setMassDirectly(f32 mass) {
    mRigidBody->setMass(mass);
}

f32 CharacterController::getMassDirectly() const {
    return mRigidBody->getMass();
}

void CharacterController::setMass(f32 mass) {
    mMass = mass;
    mRigidBody->setMass(mass / _130);
}

f32 CharacterController::getMass() const {
    return mMass;
}

void CharacterController::sub_7100F60398(const sead::Vector3f& impulse) {
    if (impulse.x != 0.0f || impulse.y != 0.0f || impulse.z != 0.0f)
        mFlags.set(0x20);
    _88 += impulse;
}

void CharacterController::sub_7100F603F8(const sead::Vector3f& impulse) {
    if (impulse.x != 0.0f || impulse.y != 0.0f || impulse.z != 0.0f)
        mFlags.set(0x20);
    _94 += impulse;
}

void CharacterController::sub_7100F60458() {
    _94 = {0, 0, 0};
}

void CharacterController::resetSurfaceNormal() {
    if (mInput->m_surfaceInfo.m_supportedState != hkpSurfaceInfo::UNSUPPORTED)
        mInput->m_surfaceInfo.m_surfaceNormal = toHkVec4(-mGravityDir);
}

void CharacterController::setPosition(const sead::Vector3f& pos) {
    if (_118.isOn(0x10000)) {
        mFormBody->setPosition(pos);
    } else {
        mRigidBody->setPosition(pos);
        resetSurfaceNormal();
    }
    if (mWarpCallback)
        mWarpCallback->invoke(this);
}

void CharacterController::setTransform(const sead::Matrix34f& mtx) {
    if (_118.isOn(0x10000)) {
        mFormBody->setTransform(mtx);
    } else {
        mRigidBody->setTransform(mtx);
        resetSurfaceNormal();
    }
    if (mWarpCallback)
        mWarpCallback->invoke(this);
}

// NON_MATCHING: the order of the stores is different
void CharacterController::sub_7100F6059C() {
    mFlags2.reset(0x1c1c);
    _144 = 1.0f;
    _148 = 0.0f;
    _15c = 0;
    _160 = 0.0f;
    _164 = 0.0f;
    _168 = 0.0f;
    _16c = 0.0f;
    mDepthInWater = 0.0f;
    _214 = 0.0f;
}

void CharacterController::setTransformOffset(const sead::Vector3f& offset) {
    mTransformOffset.setTranslation(offset);
}

void CharacterController::enableContactLayer(ContactLayer layer) {
    mRigidBody->enableContactLayer(layer);
}

void CharacterController::setContactAll() {
    mRigidBody->setContactAll();
}

void CharacterController::disableContactLayer(ContactLayer layer) {
    mRigidBody->disableContactLayer(layer);
}

void CharacterController::setContactNone() {
    mRigidBody->setContactNone();
    if (mContactNoneCallback)
        mContactNoneCallback->invoke(this);
}

void CharacterController::setFixedAndPreserveImpulse(
    Fixed fixed, MarkLinearVelAsDirty mark_linear_vel_as_dirty) {
    if (bool(fixed) && int(getState()) != CharacterState::Climbing) {
        sead::Vector3f velocity;
        mRigidBody->getLinearVelocity(&velocity);
        if (velocity.y > 0.0f)
            velocity.y = 0.0f;
        setLinearVelocity(velocity);
    }

    mRigidBody->setFixedAndPreserveImpulse(fixed, mark_linear_vel_as_dirty);
    if (mFlags.isOn(0x2000)) {
        for (s32 i = 0; i < mFormBodies.size(); ++i) {
            if (auto* body = mFormBodies[i])
                body->setFixedAndPreserveImpulse(fixed, mark_linear_vel_as_dirty);
        }
    }

    if (!bool(fixed))
        mFlags.set(0x20);
}

void CharacterController::resetFrozenState() {
    mRigidBody->resetFrozenState();
    if (mFormBody)
        mFormBody->resetFrozenState();
}

void CharacterController::setUseSystemTimeFactor(bool use) {
    mRigidBody->setUseSystemTimeFactor(use);
    if (mFormBody)
        mFormBody->setUseSystemTimeFactor(use);
}

bool CharacterController::isUsingSystemTimeFactor() const {
    return mRigidBody->hasFlag(RigidBody::Flag::UseSystemTimeFactor);
}

void CharacterController::clearFlag400000(bool clear) {
    mRigidBody->clearFlag400000(clear);
    if (mFlags.isOn(0x2000)) {
        for (s32 i = 0; i < mFormBodies.size(); ++i) {
            if (auto* body = mFormBodies[i])
                body->clearFlag400000(clear);
        }
    }
}

void CharacterController::setEntityMotionFlag200(bool set) {
    mRigidBody->setEntityMotionFlag200(set);
    if (mFlags.isOn(0x2000)) {
        for (s32 i = 0; i < mFormBodies.size(); ++i) {
            if (auto* body = mFormBodies[i])
                body->setEntityMotionFlag200(set);
        }
    }
}

const sead::Vector3f& CharacterController::sub_7100F609C0() const {
    return mContactListener->_54;
}

const MaterialMask& CharacterController::getGroundMaterialMaskMaybe() const {
    return mContactListener->mMaterialMask1;
}

u32 CharacterController::sub_7100F609D8() const {
    return mContactListener->_64;
}

void CharacterController::setFixed(Fixed fixed, PreserveVelocities preserve_velocities) {
    if (!bool(fixed) && _118.isOn(4))
        return;

    mRigidBody->setFixed(fixed, preserve_velocities);
    if (mFlags.isOn(0x2000)) {
        for (s32 i = 0; i < mFormBodies.size(); ++i) {
            if (auto* body = mFormBodies[i])
                body->setFixed(fixed, preserve_velocities);
        }
    }

    if (bool(fixed)) {
        mFlags.set(2);
        if (!bool(preserve_velocities))
            setMoveSpeed(0.0f);
    } else {
        mFlags.reset(2);
    }
}

// NON_MATCHING: the order of the stores is different
void CharacterController::sub_7100F60AE0() {
    setFrontDir(sead::Vector3f::ez);
    setGravity(System::instance()->getGravity());
    _10c = 1000.0f;
    _fc = 1.0f;
    _100 = 0.0f;
    _118.reset(1);
    mFlags.reset(0x21);
    _120 = {0, 0, 0};
    _12c = false;
    _130 = 1.0f;
    mOnGroundState->_58 = 1.0f;
    mInAirState->_1c = 1.0f;
    mRigidBody->setMass(mMass);
    _170 = sead::Vector3f::zero;
    _228 = {0, 0, 0};
    _ec = {0, 0, 0};
    mSlideSpeedMaybe = 0.0f;
    mSlideDirMaybe = {0, 0, 0};
    _e0 = {0, 0, 0};
    updateInput(mInput, nullptr);
    sub_7100F60E80(false);
    _238 = 0;
}

void CharacterController::sub_7100F60E80(bool on) {
    mInAirState->_38 = on;
    mOnGroundState->_94 = on;
}

RigidBody* CharacterController::getRigidBody() const {
    return mRigidBody;
}

void CharacterController::sub_7100F624AC(const hkpSurfaceInfo& surface_info) {
    if (_118.isOn(0x40)) {
        mSlideSpeedMaybe = 0.0f;
        return;
    }

    if (mContactListener->_6d && surface_info.m_supportedState == hkpSurfaceInfo::UNSUPPORTED) {
        sead::Vector3f dir = mContactListener->_98;
        dir.y = 0.0f;
        if (dir.normalize() < sead::Mathf::epsilon())
            dir = sead::Vector3f::ez;
        mSlideSpeedMaybe = _118.isOn(0x80000) ? 0.3f : 3.0f;
        mSlideDirMaybe = dir;
        sub_7100F5F14C();
        return;
    }

    mSlideSpeedMaybe *= std::pow(0.8f, VFR::instance()->getDeltaFrame());
    if (sub_7100F5F14C())
        mSlideSpeedMaybe = 0.0f;
}

void CharacterController::calcJumpVelocity(sead::Vector3f* velocity, f32 height) const {
    const f32 gravity = mGravity.length() * mGravityFactor;
    velocity->set(0.0f, sead::Mathf::sqrt(2.0f * gravity * height), 0.0f);
}

void CharacterController::getTransform(sead::Matrix34f* mtx) const {
    getActiveBody()->getTransform(mtx);
}

void CharacterController::getTransformWithOffset(sead::Matrix34f* mtx) const {
    getTransform(mtx);
    mtx->setMul(*mtx, mTransformOffset);
}

void CharacterController::sub_7100F62B70(f32 value) {
    _11c = value;
}

f32 CharacterController::sub_7100F62B78() const {
    return _11c;
}

const sead::Vector3f& CharacterController::sub_7100F62B80() const {
    return _120;
}

void CharacterController::sub_7100F62B88(const sead::Vector3f& value) {
    _120 = value;
}

void CharacterController::sub_7100F62BA4(f32 value) {
    mInAirState->_18 = value;
}

bool CharacterController::sub_7100F62BB0() {
    return changeFormMaybe(1);
}

bool CharacterController::sub_7100F62BB8() {
    return changeFormMaybe(0);
}

void CharacterController::sub_7100F62BC0(bool fixed) {
    if (!fixed && mFlags.isOn(2))
        return;
    mRigidBody->setFixed(Fixed{fixed}, PreserveVelocities{false});
    _118.change(4, fixed);
}

void CharacterController::setMaxImpulse(f32 max) {
    mRigidBody->setMaxImpulse(max);
    if (mFlags.isOn(0x2000)) {
        for (s32 i = 0; i < mFormBodies.size(); ++i) {
            if (auto* body = mFormBodies[i])
                body->setMaxImpulse(max);
        }
    }
}

f32 CharacterController::getMaxImpulse() const {
    return mRigidBody->getMaxImpulse();
}

void CharacterController::clearEntityMotionFlag4(bool clear) {
    mRigidBody->clearEntityMotionFlag4(clear);
    if (mFlags.isOn(0x2000)) {
        for (s32 i = 0; i < mFormBodies.size(); ++i) {
            if (auto* body = mFormBodies[i])
                body->clearEntityMotionFlag4(clear);
        }
    }
}

bool CharacterController::isEntityMotionFlag4Off() const {
    return mRigidBody->isEntityMotionFlag4Off();
}

void CharacterController::setEntityMotionFlag8(bool set) {
    mRigidBody->setEntityMotionFlag8(set);
    if (mFlags.isOn(0x2000)) {
        for (s32 i = 0; i < mFormBodies.size(); ++i) {
            if (auto* body = mFormBodies[i])
                body->setEntityMotionFlag8(set);
        }
    }
}

bool CharacterController::isEntityMotionFlag10Off() const {
    return mRigidBody->isEntityMotionFlag10Off();
}

void CharacterController::setColImpulseScale(f32 scale) {
    mRigidBody->setColImpulseScale(scale);
    if (mFlags.isOn(0x2000)) {
        for (s32 i = 0; i < mFormBodies.size(); ++i) {
            if (auto* body = mFormBodies[i])
                body->setColImpulseScale(scale);
        }
    }
}

f32 CharacterController::getColImpulseScale() const {
    return mRigidBody->getColImpulseScale();
}

void CharacterController::setCenterOfMassInLocal(const sead::Vector3f& center) {
    mRigidBody->setCenterOfMassInLocal(center);
}

void CharacterController::getCenterOfMassInLocal(sead::Vector3f* center) const {
    mRigidBody->getCenterOfMassInLocal(center);
}

bool CharacterController::getFormRadiusMaybe(f32* radius, s32 form_idx) const {
    const auto& form = mFormSet->getForm(form_idx);
    if (!form.shape)
        return false;
    if (!form.has_radius)
        return false;
    *radius = form.radius;
    return true;
}

bool CharacterController::sub_7100F62EC0(f32* value, s32 form_idx) const {
    const auto& form = mFormSet->getForm(form_idx);
    if (!form.shape)
        return false;
    *value = form._18;
    return true;
}

bool CharacterController::getFormFootPos(sead::Vector3f* pos, s32 form_idx) const {
    const auto& form = mFormSet->getForm(form_idx);
    if (!form.shape)
        return false;
    if (!form.has_foot_pos)
        return false;
    *pos = form.foot_pos;
    return true;
}

f32 CharacterController::getScaleMaybe() const {
    return mScaleMaybe;
}

bool CharacterController::getFormCapsuleInfo(f32* radius, f32* max_y, s32 form_idx) const {
    const auto* shape = mFormSet->getForm(form_idx).hk_shape;
    if (shape->getType() != hkcdShapeType::CAPSULE)
        return false;

    const auto* capsule = static_cast<const hkpCapsuleShape*>(shape);
    const hkVector4f a = capsule->getVertex<0>();
    const hkVector4f b = capsule->getVertex<1>();
    *radius = a.getW();
    *max_y = f32(a.getW()) + sead::Mathf::max(a.getY(), b.getY());
    return true;
}

bool CharacterController::getFormCapsuleVertices(f32* radius, sead::Vector3f* vertex_a,
                                                 sead::Vector3f* vertex_b, s32 form_idx) const {
    const auto* shape = mFormSet->getForm(form_idx).hk_shape;
    if (shape->getType() != hkcdShapeType::CAPSULE)
        return false;

    const auto* capsule = static_cast<const hkpCapsuleShape*>(shape);
    const hkVector4f a = capsule->getVertex<0>();
    const hkVector4f b = capsule->getVertex<1>();
    storeToVec3(vertex_b, b);
    *radius = a.getW();
    vertex_a->set(a.getX(), a.getY(), a.getZ());
    return true;
}

bool CharacterController::getFormPrismInfo(f32* radius, f32* end_vertex_distance,
                                           f32* ring1_distance, f32* ring0_distance,
                                           sead::Vector3f* offset, s32 form_idx) const {
    auto* shape = mFormSet->getForm(form_idx).shape;
    if (!shape)
        return false;
    auto* prism = sead::DynamicCast<CharacterPrismShape>(shape);
    if (!prism)
        return false;

    if (radius)
        *radius = prism->getRadius();
    if (end_vertex_distance)
        *end_vertex_distance = prism->getEndVertexDistance();
    if (ring1_distance)
        *ring1_distance = prism->getRing1Distance();
    if (ring0_distance)
        *ring0_distance = prism->getRing0Distance();
    if (end_vertex_distance)
        *end_vertex_distance = prism->getEndVertexDistance();
    if (offset)
        offset->e = prism->getOffset().e;
    return true;
}

void CharacterController::registerOnGroundState(CharacterStateOnGround* state) {
    mStateManager->registerState(state, HK_CHARACTER_ON_GROUND);
    state->mContactListener = mContactListener;
    mOnGroundState = state;
}

void CharacterController::setWallPlane(const sead::Vector3f& point, const sead::Vector3f& normal) {
    auto* listener = mListener;
    listener->mHasWallPlane = true;
    listener->mWallPlanePoint = point;
    listener->mWallPlaneNormal = normal;
}

void CharacterController::sub_7100F631B8(bool on) {
    mContactListener->_10 = on;
    mContactListener->set6a(on);
}

bool CharacterController::sub_7100F631CC() const {
    return mContactListener->_10 == 1;
}

void CharacterController::sub_7100F631E0(bool on) {
    mContactListener->set6a(on);
}

bool CharacterController::sub_7100F631EC() const {
    return mContactListener->get6b();
}

void CharacterController::sub_7100F631F4(bool on) {
    _118.change(0x100, on);
}

bool CharacterController::sub_7100F63210() const {
    return mContactListener->_70;
}

void CharacterController::sub_7100F6321C(bool on) {
    _118.change(0x200, on);
    mListener->set50(sead::Vector3f::zero);
    const f32 angle = on ? sead::Mathf::piHalf() / 2 : sead::Mathf::deg2rad(mMaxSlopeAngle);
    mCharacterRigidBody->m_maxSlopeCosine = std::cos(angle);
    mListener->mMaxSlopeAngle = angle;
}

void CharacterController::sub_7100F632AC(const sead::Vector3f& value) {
    mListener->set50(value);
    if (value.x != 0.0f || value.y != 0.0f || value.z != 0.0f)
        mFlags.set(0x20);
}

const sead::Vector3f& CharacterController::sub_7100F63304() const {
    return mListener->_50;
}

void CharacterController::setRegistered(bool registered) {
    if (registered == _118.isOn(0x1000))
        return;

    if (registered) {
        System::instance()->registerCharacterController(this);
        _118.set(0x1000);
    } else {
        System::instance()->unregisterCharacterController(this);
        _118.reset(0x1000);
    }
}

bool CharacterController::sub_7100F63370() const {
    return mContactListener->_6c;
}

bool CharacterController::sub_7100F6337C() const {
    return mContactListener->_6e;
}

// NON_MATCHING: the return value is stored in a different register
bool CharacterController::sub_7100F63388(bool a1, s32 form) {
    if (_118.isOff(0x10000) && mRigidBody->isRemovingBodyFromWorld())
        return false;

    if (a1 ? _118.isOn(0x10000) : _118.isOff(0x10000)) {
        if (form < 0 || mFormIdxMaybe == form)
            return false;
    }

    if (form < 0)
        form = mFormIdxMaybe;
    if (form >= mFormSet->getNumForms())
        return false;

    if (a1) {
        if (mFormIdxMaybe != form)
            changeForm(form, false);
        mFormBody = mFormBodies[form];
        sead::Matrix34f mtx;
        getActiveBody()->getTransform(&mtx);
        mRigidBody->removeFromWorld();
        mFormBody->setTransform(mtx);
        mFormBody->addToWorld();
        _118.set(0x10000);
    } else {
        if (mFormIdxMaybe != form)
            changeForm(form, false);
        if (!mFormBody)
            return false;
        sead::Matrix34f mtx;
        mFormBody->getTransform(&mtx);
        mRigidBody->setTransform(mtx);
        resetSurfaceNormal();
        mRigidBody->addToWorld();
        mFormBody->removeFromWorld();
        mFormBody = nullptr;
        _118.reset(0x10000);
    }
    return true;
}

void CharacterController::getSurfaceVelocity(sead::Vector3f* velocity) const {
    storeToVec3(velocity, mInput->m_surfaceInfo.m_surfaceVelocity);
}

void CharacterController::sub_7100F63554(bool a1) {
    mRigidBody->clearFlag1000000(a1);
}

bool CharacterController::sub_7100F63590() const {
    return !mRigidBody->hasFlag(RigidBody::Flag::_1000000) &&
           !mRigidBody->hasFlag(RigidBody::Flag::FixedWithImpulsePreserved);
}

bool CharacterController::isAddingBodyToWorld() const {
    return mRigidBody->isAddingBodyToWorld();
}

void CharacterController::getAngularVelocity(sead::Vector3f* velocity) const {
    mRigidBody->getAngularVelocity(velocity);
}

const RigidBodyAccessor& CharacterController::getRigidBodyAccessor() const {
    return mRigidBody->getRigidBodyAccessor();
}

void CharacterController::setContactPointInfo(ContactPointInfo* info) {
    mRigidBody->setContactPointInfo(info);
}

ContactPointInfo* CharacterController::getContactPointInfo1() const {
    return mRigidBody->getContactPointInfo();
}

ContactPointInfo* CharacterController::getContactPointInfo() const {
    return mRigidBody->getContactPointInfo();
}

void CharacterController::setCollisionInfo(CollisionInfo* info) {
    mRigidBody->setCollisionInfo(info);
}

CollisionInfo* CharacterController::getCollisionInfo() const {
    return mRigidBody->getCollisionInfo();
}

void CharacterController::setFormBodyCollisionInfo(CollisionInfo* info) {
    if (mFlags.isOn(0x2000)) {
        for (s32 i = 0; i < mFormBodies.size(); ++i)
            mFormBodies[i]->setCollisionInfo(info);
    }
}

CollisionInfo* CharacterController::getFormBodyCollisionInfo() const {
    if (mFlags.isOff(0x2000))
        return nullptr;
    auto* body = mFormBodies.front();
    return body ? body->getCollisionInfo() : nullptr;
}

void CharacterController::setMagneMassScalingFactor(f32 factor) {
    mRigidBody->setMagneMassScalingFactor(factor);
}

void CharacterController::sub_7100F636B0(bool a1) {
    mRigidBody->clearFlag200(a1);
}

bool CharacterController::sub_7100F636EC() const {
    return !mRigidBody->hasFlag(RigidBody::Flag::_200);
}

void CharacterController::sub_7100F63700(bool off) {
    _118.change(0x40, !off);
}

}  // namespace ksys::phys
