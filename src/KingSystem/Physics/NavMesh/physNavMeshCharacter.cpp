#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace ksys::phys {

sead::Atomic<u32> NavMeshCharacter::sNextRequestId;

void NavMeshCharacter::cancelQuery() {
    if (!mQuery)
        return;
    HavokAI::instance()->destroyQuery(mQuery);
    mQuery = nullptr;
}

void NavMeshCharacter::sub_7100F75AF0() {
    if (mQuery)
        HavokAI::instance()->sub_7100F83A9C(mQuery);
}

void NavMeshCharacter::sub_7100F75F3C(u8 value) {
    auto lock = sead::makeScopedLock(mCS);
    _1d9 = value;
    setFlags(8);
}

void NavMeshCharacter::requestPath(const sead::Vector3f& goal) {
    auto lock = sead::makeScopedLock(mCS);
    if (goal.isNan())
        return;

    mRequestedGoal = goal;
    _1da = true;
    const u32 old_flags =
        sead::detail::atomicReadModifyWrite(&mFlags, [](u32 x) { return x | 0x1000; });
    if (!(old_flags & 0x1000))
        mRequestId = sNextRequestId.increment();
}

void NavMeshCharacter::setPathRadius(f32 radius) {
    mHkCharacter->avoidance_properties->_1c = radius;
}

void NavMeshCharacter::sub_7100F7605C(f32 value) {
    mHkCharacter->avoidance_properties->_18 = value;
}

void NavMeshCharacter::sub_7100F7606C(s32 value) {
    mHkCharacter->_16c = value;
}

NavMeshFace NavMeshCharacter::findClosestPos(sead::Vector3f* closest_pos, const sead::Vector3f& pos,
                                             f32 max_distance) {
    if (pos.isNan())
        return {};
    return getHavokAI()->findClosestPosForCharacter(this, closest_pos, pos, max_distance);
}

NavMeshFace NavMeshCharacter::sub_7100F760F0(sead::Vector3f* closest_pos, const sead::Vector3f& pos,
                                             f32 max_distance) {
    if (pos.isNan())
        return {};
    return getHavokAI()->sub_7100F88FD0(this, closest_pos, pos, max_distance);
}

bool NavMeshCharacter::sub_7100F76168(f32 distance, bool a2, sead::Vector3f* out) {
    if (sead::Mathf::isNan(distance))
        return false;
    return getHavokAI()->sub_7100F87594(this, nullptr, getRadius(), distance, a2, out);
}

bool NavMeshCharacter::sub_7100F761C8(const sead::Vector3f& pos, f32 distance, bool a3,
                                      sead::Vector3f* out) {
    if (pos.isNan() || sead::Mathf::isNan(distance))
        return false;
    return getHavokAI()->sub_7100F87594(this, &pos, getRadius(), distance, a3, out);
}

void NavMeshCharacter::sub_7100F76260(const sead::Vector3f& velocity) {
    auto lock = sead::makeScopedLock(mCS);
    if (velocity.isNan())
        return;

    mManualVelocity = velocity;
    changeFlags(0x2000, 0x2000);
    resetFlags(0x20000);
}

void NavMeshCharacter::sub_7100F76314() {
    setFlags(0x20000);
    resetFlags(0x2000);
}

void NavMeshCharacter::setAvoidCharacters(bool avoid) {
    mHkCharacter->avoidance_flags.changeBit(AvoidanceBit(AvoidanceBit::Characters), avoid);
}

void NavMeshCharacter::sub_7100F76380(const sead::Vector3f& pos, const sead::Vector3f& front_dir,
                                      const sead::Vector3f& pos2,
                                      const sead::Vector3f& front_dir2) {
    setPosition(pos);

    if (!front_dir.isNan()) {
        sead::Vector3f dir{front_dir.x, 0, front_dir.z};
        if (dir.normalize() != 0)
            mFrontDir = dir;
    }

    if (!pos2.isNan())
        _26c = pos2;

    if (!front_dir2.isNan()) {
        sead::Vector3f dir{front_dir2.x, 0, front_dir2.z};
        if (dir.normalize() != 0)
            _278 = dir;
    }
}

void NavMeshCharacter::setPosition(const sead::Vector3f& pos) {
    if (pos.isNan())
        return;

    auto lock = sead::makeScopedLock(mCS);
    mPosition = pos;
    setFlags(4);
}

void NavMeshCharacter::setFrontDir(const sead::Vector3f& dir) {
    if (dir.isNan())
        return;

    sead::Vector3f horizontal_dir{dir.x, 0, dir.z};
    if (horizontal_dir.normalize() != 0) {
        mFrontDir = horizontal_dir;
        _248 = horizontal_dir;
    }
}

void NavMeshCharacter::stopMaybe() {
    setFlags(0x4000);
}

void NavMeshCharacter::resumeMaybe() {
    setFlags(0x8000);
}

void NavMeshCharacter::setIgnoredCharacterMaybe(NavMeshCharacter* other) {
    mIgnoredIdsMaybe[0] = other->_8->_98;
    mNumIgnoredIdsMaybe = 1;
}

// NON_MATCHING: the first return is merged with the last one
NavMeshCharacter::IgnoredCutIndex NavMeshCharacter::addIgnoredCutMaybe(const NavMeshCutMaybe* cut) {
    const s32 idx = mNumIgnoredIdsMaybe;
    if (idx >= mIgnoredIdsMaybe.size())
        return IgnoredCutIndex(-1);

    mIgnoredIdsMaybe[idx] = cut->getIdMaybe();
    if (!mNumIgnoredIdsMaybe.compareExchange(idx, idx + 1))
        return IgnoredCutIndex(-1);
    return IgnoredCutIndex(idx);
}

void NavMeshCharacter::clearIgnoredCharacterMaybe() {
    mNumIgnoredIdsMaybe = 0;
}

}  // namespace ksys::phys
