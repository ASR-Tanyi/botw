#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcAccessor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
struct MesTransceiverId;
}  // namespace ksys

namespace ksys::map {
class Object;
class ObjectLinkData;
}  // namespace ksys::map

namespace ksys::phys {
class NavMeshCharacter;
class SystemGroupHandler;
enum class ContactLayerType;
}  // namespace ksys::phys

namespace ksys::res {
class GParamList;
class Shop;
}  // namespace ksys::res

namespace ksys::act {

class Actor;

/// Provides read-only access to actor data for safe, multi-threaded access.
class AwarenessSourceBase;

class ActorLinkConstDataAccess : public BaseProcAccessor {
public:
    ActorLinkConstDataAccess() = default;
    explicit ActorLinkConstDataAccess(BaseProc* proc) : BaseProcAccessor(proc) {}

    bool acquireActor(const BaseProcAccessor& other);

    bool hasProc() const { return BaseProcAccessor::hasProc(); }

    /// Checks whether the acquired BaseProc is `proc`.
    bool hasProc(BaseProc* proc) const;

    /// Checks whether the acquired BaseProc and the BaseProcLink's actor are the same
    /// by comparing the IDs.
    bool hasProc(const BaseProcLink& link) const;

    template <typename T>
    bool isDerivedFrom() const {
        return sead::IsDerivedFrom<T>(mProc);
    }

    BaseProc* getProc() const { return mProc; }

    const MesTransceiverId* getMessageTransceiverId() const;
    const sead::Matrix34f& getActorMtx();
    void getHomeMtx(sead::Matrix34f* mtx) const;
    // These get the actor matrix (and return false) if the body does not exist.
    bool getMainBodyMtx(sead::Matrix34f* mtx) const;
    bool getBodyMtx(sead::Matrix34f* mtx, const sead::SafeString& name) const;

    bool linkAcquire(BaseProcLink* link) const;
    bool linkAcquireImmediately(BaseProcLink* link) const;

    void debugLog(s32, const sead::SafeString& method_name) const;

    bool isPlayerProfile() const;
    bool isWeaponProfile() const;
    bool isNPCProfile() const;
    bool isEnemyProfile() const;

    const sead::SafeString& getProfile() const;
    const sead::SafeString& getName() const;

    const sead::SafeString& getLiftType() const;
    bool isDisableFreezeLift() const;
    bool isDisableBurnLift() const;

    bool hasTag(const char* tag) const;
    bool hasTag(u32 tag) const;
    const char* getUniqueName() const;
    u32 getId() const;
    bool acquireConnectedCalcParent(BaseProcAccessor* accessor) const;
    bool acquireConnectedCalcChild(BaseProcAccessor* accessor) const;
    bool hasConnectedCalcParent() const;
    bool sub_7100D10FB8() const;
    bool checkFlag2B() const;

    bool deleteLater(BaseProc::DeleteReason reason) const;
    bool deleteEx(BaseProc::DeleteReason reason) const;
    bool sleep(BaseProc::SleepWakeReason reason) const;
    bool wakeUp(BaseProc::SleepWakeReason reason) const;
    /// @param vel,ang_vel,scale Optional
    bool setProperties(int x, const sead::Matrix34f& mtx, const sead::Vector3f* vel,
                       const sead::Vector3f* ang_vel, const sead::Vector3f* scale,
                       bool is_life_infinite, int i, int life) const;
    bool setProperties(const sead::Matrix34f& mtx, const sead::Vector3f* vel,
                       const sead::Vector3f* ang_vel, const sead::Vector3f* scale,
                       bool is_life_infinite, int i, int life) const;
    bool isStateSleep() const;
    bool isStateCalc() const;
    bool isDeletedOrDeleting() const;

    res::GParamList* getGParamList() const;
    res::Shop* getShopData() const;

    /// If the actor is riding something, this returns the character of its mount.
    phys::NavMeshCharacter* getNavMeshCharacter() const;
    const sead::SafeString& getAttackSpHitActor() const;
    const sead::SafeString& getAttackSpHitTag() const;
    const sead::SafeString& getAttackWeakHitTag() const;
    // 0x0000007100d14114
    f32 getMass() const;
    f32 getAttackSpHitRatio() const;
    s32 getAttackPower() const;

    bool checkLinkTagActivated(bool a, bool b);
    map::ObjectLinkData* getMapObjectLinkData() const;
    map::Object* getMapObject() const;

    s32 getEnemyRank() const;

    bool getSameGroupActorName(sead::SafeString* name) const;

    bool checkFlag18() const;
    bool isPlayerTheConnectedParent() const;

    const sead::Vector3f& getPreviousPos() const;
    const sead::Vector3f& getPreviousPos2() const;
    const sead::Vector3f& get448() const;
    const sead::Vector3f& get484() const;
    f32 get490() const;
    const sead::Vector3f& get454() const;
    const sead::Vector3f& get460() const;
    const sead::Vector3f& get478() const;
    const sead::Vector3f& getVelocity() const;
    const sead::Vector3f& getAngVelocity() const;

    /// Returns null if the actor cannot be ridden.
    uking::act::Rideable* getRideable() const;
    uking::act::RideableProcLink* getRiderLink() const;
    Schedule* getSchedule() const;
    bool isInWaterMaybe() const;
    /// Returns 0 if the actor is not in water.
    f32 getWaterDepthMaybe() const;
    /// Outputs an identity matrix if the actor has no chemical.
    // 0x0000007100d11188
    bool getChemicalMtxMaybe(sead::Matrix34f* mtx) const;
    /// Returns 0 if the actor has no chemical.
    f32 getChemicalVoltage() const;
    f32 getChemical1bc() const;
    // FIXME: figure out what this is. The chemical of the actor is used if `idx` is negative.
    // 0x0000007100d131d0
    s32 sub_7100D131D0(s32 idx) const;
    // 0x0000007100d13448
    bool isChemicalObjectBurningMaybe(s32 idx) const;
    // 0x0000007100d1463c
    bool sub_7100D1463C() const;
    // 0x0000007100d13654
    bool sub_7100D13654(s32 idx) const;
    bool isMagneGrabbed() const;
    bool isMagneGrabBlockedByContact() const;
    // 0x0000007100d12fcc
    bool sub_7100D12FCC(Chemical* chemical) const;
    bool isRidingMaybe() const;
    // 0x0000007100d13fd0
    s32 actorGetLife() const;
    // 0x0000007100d14078
    s32 actorGetMaxLife() const;

    void setThisActorAsParent(BaseProc* child, bool delete_parent_on_delete);
    void setThisActorAsChild(BaseProc* parent, bool delete_child_on_delete);

    bool isAttClientEnabled(const sead::SafeString& client) const;

    bool isFlyingBalloon() const;
    u32 getBalloonHungActorBaseProcID() const;

    bool checkFlag25() const;
    /// @param bit Index of an ActorFlag2 bit
    bool checkFlagBit(s32 bit) const;
    bool hasMainBodyOrController() const;

    phys::SystemGroupHandler* getGroupHandler(phys::ContactLayerType type) const;

    f32 getHorseMoveRadius() const;
    f32 getHorseAvoidOffset() const;
    bool horseTargetedIsCircularMoveAlways() const;

    xlink::XLink* getXLink() const;

    /// Checks Actor::_4f8.
    // 0x0000007100d0f048
    bool isNoDrawMaybe() const;
    // 0x0000007100d0fdf8
    AwarenessSourceBase* getAwarenessSource() const;

    Actor* getActor() const;

private:
    u8 _10 = 0;
};
KSYS_CHECK_SIZE_NX150(ActorLinkConstDataAccess, 0x18);

inline BaseProc* getProcIfActor(BaseProc* proc) {
    if (proc && sead::IsDerivedFrom<Actor>(proc))
        return proc;
    return nullptr;
}

inline Actor* ActorLinkConstDataAccess::getActor() const {
    return static_cast<Actor*>(getProcIfActor(mProc));
}

inline bool acquireActor(BaseProcLink* link, ActorLinkConstDataAccess* accessor) {
    return link->getProcInContext([accessor](BaseProc* proc, bool valid) {
        if (!proc) {
            if (!valid)
                accessor->acquire(nullptr);
            return false;
        }
        return accessor->acquire(sead::DynamicCast<Actor>(proc));
    });
}

}  // namespace ksys::act
