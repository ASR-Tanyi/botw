#pragma once

#include <basis/seadTypes.h>
#include <limits>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadScopedLock.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCost.h"
#include "KingSystem/Physics/NavMesh/physNavMeshFace.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class NavMeshCharacter;
class NavMeshCutMaybe;

/// Decides which parts of the nav mesh an actor can use.
class NavCostModifier {
    SEAD_RTTI_BASE(NavCostModifier)
public:
    virtual ~NavCostModifier();
    virtual bool isTraversable(NavMeshCharacter* character, s32 material, bool a3, void* a4);
};

/// Moves an actor along a path on the nav mesh.
// TODO: incomplete
class NavMeshCharacter {
public:
    static constexpr u16 cInvalidMaterialMaybe = 23;
    static const f32 cInfinity;

    // clang-format off
    SEAD_ENUM(PathStatus, None, Found, Reached, PartiallyFound, _4, _5)
    // clang-format on

    struct InitArg {
        /// Sets the type and the parameters that depend on it.
        void setType(NavMeshCharacterType type_);

        sead::Vector3f pos = sead::Vector3f::zero;
        sead::Vector3f dir = sead::Vector3f::ez;
        f32 radius = 1.0;
        f32 height = 1.75;
        u32 avoidance_priority = 0x10;
        f32 _24 = 3.0;
        f32 max_speed = 3.0;
        f32 max_acceleration = cInfinity;
        f32 _30 = cInfinity;
        f32 max_angular_velocity = cInfinity;
        f32 _38 = 1.0;
        f32 _3c = 1.0;
        f32 _40 = 100.0;
        f32 _44 = 1.0;
        f32 _48 = 0.01;
        u32 _4c = 0;
        NavMeshCharacterType type = NavMeshCharacterType::NPC;
        s32 _54 = 0;
        bool _58 = false;
        bool _59 = false;
    };

    // 0x0000007100f752ac
    NavMeshCharacter(const sead::SafeString& name, NavCostModifier* cost_modifier);
    virtual ~NavMeshCharacter();

    // 0x0000007100f7567c
    bool init(const InitArg& arg, sead::Heap* heap, HavokAI* havok_ai);

    void cancelQuery();
    void sub_7100F75AF0();
    void sub_7100F75F3C(u8 value);

    void requestPath(const sead::Vector3f& goal);
    void setPathRadius(f32 radius);
    void sub_7100F7605C(f32 value);
    void sub_7100F7606C(s32 value);
    /// Finds the position on the nav mesh that is the closest to the specified position.
    NavMeshFace findClosestPos(sead::Vector3f* closest_pos, const sead::Vector3f& pos,
                               f32 max_distance);
    NavMeshFace sub_7100F760F0(sead::Vector3f* closest_pos, const sead::Vector3f& pos,
                               f32 max_distance);
    bool sub_7100F76168(f32 distance, bool a2, sead::Vector3f* out);
    bool sub_7100F761C8(const sead::Vector3f& pos, f32 distance, bool a3, sead::Vector3f* out);

    bool canTraverse(s32 material) {
        if (mCostModifier)
            return mCostModifier->isTraversable(this, material, false, nullptr);
        return isNavMeshMaterialTraversable(NavMeshCharacterType(mType), material);
    }

    bool checkLineOfSight(const NavMeshLineOfSightQuery& query, NavMeshLineOfSightResult* result) {
        return getHavokAI()->checkLineOfSight(this, query, result);
    }

    void checkLinesOfSight(const NavMeshLineOfSightQuery* queries, size_t num_queries,
                           NavMeshLineOfSightResult* results) {
        getHavokAI()->checkLinesOfSight(this, queries, nullptr, queries, num_queries, results,
                                        nullptr);
    }

    /// Moves without following a path.
    void sub_7100F76260(const sead::Vector3f& velocity);
    void sub_7100F76314();
    void setAvoidCharacters(bool avoid);
    /// All parameters are ignored if they are NaN.
    void sub_7100F76380(const sead::Vector3f& pos, const sead::Vector3f& front_dir,
                        const sead::Vector3f& pos2, const sead::Vector3f& front_dir2);
    void setPosition(const sead::Vector3f& pos);
    void setFrontDir(const sead::Vector3f& dir);
    void stopMaybe();
    void resumeMaybe();

    /// Lets the character ignore another character.
    void setIgnoredCharacterMaybe(NavMeshCharacter* other);
    void clearIgnoredCharacterMaybe();
    struct IgnoredCutIndex {
        explicit IgnoredCutIndex(s32 value_) : value(value_) {}
        bool isValid() const { return value >= 0; }
        s32 value;
    };

    /// Lets the character ignore a navmesh cut.
    /// @return an invalid index if there are already too many ignored cuts.
    IgnoredCutIndex addIgnoredCutMaybe(const NavMeshCutMaybe* cut);
    void setFlag1000000(bool on) { on ? setFlags(0x1000000) : resetFlags(0x1000000); }

    const sead::Vector3f& get248() const { return _248; }
    bool hasHavokAI() const { return mHavokAI != nullptr; }
    NavCostModifier* getCostModifier() const { return mCostModifier; }
    u8 getType() const { return mType; }
    u16 getMaterial() const { return mMaterial.load(); }
    /// Gets the last known position on the nav mesh. The position is not set if there is none.
    void getNavMeshPosMaybe(sead::Vector3f* pos) {
        sead::ScopedLock<sead::CriticalSection> lock(&mCS);
        if (getMaterial() != cInvalidMaterialMaybe)
            *pos = _298;
    }
    f32 getRadius() const { return mRadius * mScale; }
    const sead::Vector3f& getGoal() const { return mGoal; }

    bool isPathRequested() const { return mFlags & 0x41000; }

    PathStatus getPathStatus() {
        auto lock = sead::makeScopedLock(mCS);
        return PathStatus(mPathStatus);
    }

    bool isStoppedMaybe() {
        auto lock = sead::makeScopedLock(mCS);
        return mPathStatus == PathStatus::_4 || mPathStatus == PathStatus::_5;
    }

    PathStatus get296() {
        auto lock = sead::makeScopedLock(mCS);
        return PathStatus(_296);
    }

    /// @return the position on the nav mesh plus the rotated offset.
    sead::Vector3f getPosition() {
        auto lock = sead::makeScopedLock(mCS);
        if (_284.x == 0 && _284.y == 0 && _284.z == 0)
            return mPosition;
        sead::Matrix33f mtx{_278.z, 0, _278.x, 0, 1, 0, -_278.x, 0, _278.z};
        sead::Vector3f offset;
        offset.setMul(mtx, _284);
        return mPosition + offset;
    }

    sead::Vector3f getGoalLocked() {
        auto lock = sead::makeScopedLock(mCS);
        return mGoal;
    }

    sead::Vector3f get1a0() {
        auto lock = sead::makeScopedLock(mCS);
        return _1a0;
    }

    sead::Vector3f get1ac() {
        auto lock = sead::makeScopedLock(mCS);
        return _1ac;
    }

    f32 getRemainingDistance() {
        auto lock = sead::makeScopedLock(mCS);
        return mRemainingDistance;
    }

    void getMoveVelocity(sead::Vector3f* velocity) {
        auto lock = sead::makeScopedLock(mCS);
        velocity->set(mMoveVelocity);
    }

    void getMoveDirMaybe(sead::Vector3f* dir) {
        auto lock = sead::makeScopedLock(mCS);
        dir->set(_248);
    }

    void clearPath() {
        auto lock = sead::makeScopedLock(mCS);
        changeFlags(0x10000, 0x10000);
        resetFlags(0x201000);
        mPathStatus = 0;
        mGoal = sead::Vector3f(std::numeric_limits<f32>::quiet_NaN(),
                               std::numeric_limits<f32>::quiet_NaN(),
                               std::numeric_limits<f32>::quiet_NaN());
        _1a0 = sead::Vector3f(std::numeric_limits<f32>::quiet_NaN(),
                              std::numeric_limits<f32>::quiet_NaN(),
                              std::numeric_limits<f32>::quiet_NaN());
        mMoveVelocity = {0, 0, 0};
        mRemainingDistance = 0;
        _1db = false;
    }

private:
    /// See hkaiCharacter::AvoidanceEnabledMaskBits.
    // clang-format off
    SEAD_ENUM(AvoidanceBit, Boundaries, Characters, Obstacles)
    // clang-format on

    /// Part of hkaiCharacter.
    struct HkCharacter {
        struct AvoidanceProperties {
            u8 _0[0x18];
            f32 _18;
            f32 _1c;
        };

        u8 _0[0x78];
        AvoidanceProperties* avoidance_properties;
        u8 _80[0x16c - 0x80];
        s32 _16c;
        sead::BitFlag16 avoidance_flags;
    };

    // FIXME: figure out what this is
    struct _8Object {
        u8 _0[0x98];
        u32 _98;
    };

    HavokAI* getHavokAI() const { return mHavokAI ? mHavokAI : HavokAI::instance(); }

    void setFlags(u32 flags) {
        sead::detail::atomicReadModifyWrite(&mFlags, [=](u32 x) { return x | flags; });
    }

    void resetFlags(u32 flags) {
        sead::detail::atomicReadModifyWrite(&mFlags, [=](u32 x) { return x & ~flags; });
    }

    void changeFlags(u32 mask, u32 value) {
        sead::detail::atomicReadModifyWrite(&mFlags, [=](u32 x) { return (x & ~mask) | value; });
    }

    static sead::Atomic<u32> sNextRequestId;

    /* 0x008 */ _8Object* _8;
    /* 0x010 */ HkCharacter* mHkCharacter;
    /* 0x018 */ HavokAI* mHavokAI;
    u8 _20[0x58 - 0x20];
    /* 0x058 */ NavCostModifier* mCostModifier;
    /* 0x060 */ void* _60;
    /* 0x068 */ sead::CriticalSection _68;
    /* 0x0a8 */ sead::SafeArray<u32, 10> mIgnoredIdsMaybe;
    /* 0x0d0 */ sead::Atomic<s32> mNumIgnoredIdsMaybe;
    /* 0x0d4 */ sead::Vector3f mRequestedGoal;
    u8 _e0[0x194 - 0xe0];
    /* 0x194 */ sead::Vector3f mGoal;
    /* 0x1a0 */ sead::Vector3f _1a0;
    /* 0x1ac */ sead::Vector3f _1ac;
    /* 0x1b8 */ sead::Vector3f mManualVelocity;
    u8 _1c4[0x1d8 - 0x1c4];
    /* 0x1d8 */ u8 mType;
    /* 0x1d9 */ u8 _1d9;
    /* 0x1da */ bool _1da;
    /* 0x1db */ bool _1db;
    /* 0x1e0 */ sead::CriticalSection mCS;
    /* 0x220 */ volatile u32 mFlags;
    /* 0x224 */ sead::Vector3f _224;
    /* 0x230 */ sead::Vector3f _230;
    /* 0x23c */ sead::Vector3f mMoveVelocity;
    /* 0x248 */ sead::Vector3f _248;
    /* 0x254 */ sead::Vector3f mPosition;
    /* 0x260 */ sead::Vector3f mFrontDir;
    /* 0x26c */ sead::Vector3f _26c;
    /* 0x278 */ sead::Vector3f _278;
    /* 0x284 */ sead::Vector3f _284;
    /* 0x290 */ u32 mRequestId;
    /* 0x294 */ u8 mPathStatus;
    /* 0x295 */ u8 _295;
    /* 0x296 */ u8 _296;
    /* 0x298 */ sead::Vector3f _298;
    /* 0x2a4 */ sead::Atomic<u32> mMaterial;
    /* 0x2a8 */ f32 mRadius;
    /* 0x2ac */ f32 mScale;
    u8 _2b0[0x2cc - 0x2b0];
    /* 0x2cc */ f32 mRemainingDistance;
    u8 _2d0[0x2e0 - 0x2d0];
    /* 0x2e0 */ void* mQuery;
};
KSYS_CHECK_SIZE_NX150(NavMeshCharacter, 0x2e8);

}  // namespace ksys::phys
