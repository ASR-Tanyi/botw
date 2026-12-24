#include "Game/Actor/Camera/actCameraControlBlock.h"
#include <cmath>
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::act {

bool CameraControlSnapshot::isValid() const {
    return state >= 0 && state < 2;
}

void CameraControlBlock::resetFocusDists() {
    mFocusDists[0] = -1.0f;
    mFocusDists[1] = -1.0f;
}

f32 CameraControlBlock::getNearClip() const {
    const u32 mask = CameraControlFlags::NearClipOverridden | CameraControlFlags::_4000;
    if ((mFlags.flags & mask) == CameraControlFlags::NearClipOverridden)
        return mNearClip;
    return getDefaultCameraNearClip();
}

bool CameraControlBlock::isNearClipOverridden() const {
    return (mFlags.flags & CameraControlFlags::NearClipOverridden) != 0;
}

bool CameraControlFlags::isOffAll(u32 mask) const {
    return (flags & mask) == 0;
}

void CameraControlBlock::setNearClip(f32 clip) {
    if (ksys::util::isNanOrInf(clip) || clip <= 0.0f)
        return;
    mNearClip = clip;
    mFlags.flags |= CameraControlFlags::NearClipOverridden;
}

void CameraControlFlags::set(u32 mask) {
    flags |= mask;
}

void CameraControlBlock::clearNearClipOverride() {
    mFlags.flags &= ~CameraControlFlags::NearClipOverridden;
}

void CameraControlFlags::reset(u32 mask) {
    flags &= ~mask;
}

bool CameraControlFlags::isOn(u32 mask) const {
    return (flags & mask) != 0;
}

void CameraControlBlock::setFarClip(f32 clip) {
    if (ksys::util::isNanOrInf(clip) || clip <= 0.0f)
        return;
    mFarClip = clip;
    mFlags.flags |= CameraControlFlags::FarClipOverridden;
}

void CameraControlBlock::clearFarClipOverride() {
    mFlags.flags &= ~CameraControlFlags::FarClipOverridden;
}

void CameraControlBlock::resetStateOffsets() {
    _1a0 = {0.0f, 0.0f, 0.0f};
    mLatOffset = normalizeAngleDeg(0.0f);
    mLngOffset = normalizeAngleDeg(0.0f);
    _1c0 = {0.0f, 0.0f};
    _1d0.setProgress(1.0f);
}

void CameraControlBlock::updateAttentionTargetLink() {
    mAttentionTarget.reset();
    if (auto* attention = ksys::act::Attention::instance())
        attention->getActionTarget(&mAttentionTarget);
}

void CameraStateFlags::set(u32 mask) {
    flags |= mask;
}

bool CameraControlBlock::isFlagTriggered(u32 mask) const {
    if ((mPrevStateFlags.flags & mask) != 0)
        return false;
    return (mStateFlags.flags & mask) != 0;
}

void CameraControlBlock::clearInterpolationFlags() {
    _170 = false;
    _180 = false;
}

void CameraControlBlock::clearLatchedActorTarget() {
    mLatchedActorTarget.reset();
    mFlags.flags &= ~CameraControlFlags::LatchedActorTarget;
}

void CameraControlBlock::setFlag20() {
    mStateFlags.flags |= CameraStateFlags::_20;
}

void CameraControlBlock::setRate190(f32 rate) {
    _190 = sead::Mathf::clamp(rate, 0.0f, 1.0f);
}

void CameraControlBlock::resetRate190() {
    _190 = -1.0f;
}

bool CameraControlBlock::isRate190Valid() const {
    return 0.0f <= _190 && _190 <= 1.0f;
}

void CameraControlBlock::resetSunazarashiTurnParam() {
    mSunazarashiTurnParam = {0.0f, 0.0f, 0.0f};
}

void CameraControlBlock::invalidateSnapshot() {
    mSnapshot.state = 2;
}

void CameraControlBlock::invalidateSoundListenerParam() {
    mSoundListenerParam.valid = false;
}

bool CameraControlBlock::hasReservedConnectTime() const {
    return mReservedConnectTime != -1.0f;
}

void CameraControlBlock::setReservedConnectTime(f32 time) {
    if (ksys::util::isNanOrInf(time) || time < 0.0f)
        return;
    mReservedConnectTime = time;
}

f32 CameraControlBlock::getReservedConnectTime() const {
    return mReservedConnectTime;
}

void CameraControlBlock::resetReservedConnectTime() {
    mReservedConnectTime = -1.0f;
}

bool CameraControlBlock::hasConnectRateOverride() const {
    return mConnectRateOverride != -1.0f;
}

void CameraControlBlock::setConnectRateOverride(f32 rate) {
    if (rate < 0.0f || std::isnan(rate))
        return;
    mConnectRateOverride = rate;
}

void CameraControlBlock::resetConnectRateOverride() {
    mConnectRateOverride = -1.0f;
}

bool CameraStateFlags::isOffAll(u32 mask) const {
    return (flags & mask) == 0;
}

// NON_MATCHING: regalloc
void CameraControlBlock::updateFlag10000() {
    const bool is_valid = (mStateFlags.flags & CameraStateFlags::GroundSlopePitchValid) != 0;
    if (is_valid)
        mFlags.flags |= CameraControlFlags::_10000;
    else
        mFlags.flags &= ~CameraControlFlags::_10000;
}

bool CameraStateFlags::isOn(u32 mask) const {
    return (flags & mask) != 0;
}

void CameraControlBlock::setFocusDist(s32 idx, f32 dist) {
    mFocusDists[idx] = dist;
}

bool CameraControlBlock::getFocusDist(f32* dist) const {
    for (const f32& focus_dist : mFocusDists) {
        if (focus_dist >= 0.0f) {
            *dist = focus_dist;
            return true;
        }
    }
    return false;
}

bool CameraControlBlock::isOnFlags80c(u8 mask) const {
    return _80c.isOn(mask);
}

bool CameraControlBlock::isOffFlags80c(u8 mask) const {
    return _80c.isOff(mask);
}

void CameraControlBlock::setFlags80c(u8 mask) {
    _80c.set(mask);
}

void CameraControlBlock::changeFlags80c(u8 mask, bool on) {
    _80c.change(mask, on);
}

void CameraControlBlock::resetFlags80c() {
    _80c.makeAllZero();
}

bool CameraControlBlock::isControlFlagTriggered(u32 mask) const {
    if ((mPrevFlags.flags & mask) != 0)
        return false;
    return (mFlags.flags & mask) != 0;
}

void CameraStateFlags::reset() {
    flags = 0;
}

void CameraStateFlags::copy(const CameraStateFlags& other) {
    flags = other.flags;
}

void CameraControlFlags::copy(const CameraControlFlags& other) {
    flags = other.flags;
}

}  // namespace uking::act
