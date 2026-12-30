#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actDieInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcAccessor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class BoneAccessKeyEx;
}

namespace uking::act {
struct AnimalType;
struct Gear;
}  // namespace uking::act

namespace ksys {
class MessageTransceiverBase;
struct MesTransceiverId;
enum class MessageType : u32;
}  // namespace ksys

namespace ksys::map {
class Object;
class ObjectLinkData;
}  // namespace ksys::map

namespace ksys::phys {
class Constraint;
class MaterialMask;
class NavMeshCharacter;
class StaticCompoundRigidBodyGroup;
class SystemGroupHandler;
enum class ContactLayerType;
}  // namespace ksys::phys

namespace ksys::res {
struct AttPlayerParam;
class GParamList;
class Shop;
}  // namespace ksys::res

namespace ksys::act {

class Actor;

class AwarenessSourceBase;
class Struct20Base;
enum class AttType;

/// Provides read-only access to actor data for safe, multi-threaded access.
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
    const sead::Matrix34f& getActorMtx() const;
    /// If there is no bone with that name, this looks for a bone with the same name in lower case.
    /// Outputs an identity matrix if the bone does not exist.
    bool getBoneMtx(sead::Matrix34f* mtx, const sead::SafeString& name) const;
    void getHomeMtx(sead::Matrix34f* mtx) const;
    /// Outputs the home matrix as is, or an identity matrix if there is no actor.
    void getHomeMtxLocal(sead::Matrix34f* mtx) const;
    /// Outputs the matrix of the connected calc parent.
    bool getParentMtx(sead::Matrix34f* mtx) const;
    // The following functions output the position of the actor and return false if there is no
    // actor (or no main body).
    bool getMainBodyCenterOfMass(sead::Vector3f* pos) const;
    bool sub_7100D11B14(sead::Vector3f* pos) const;
    bool getStopTimerPos(sead::Vector3f* pos) const;
    bool getStopTimerMtx(sead::Matrix34f* mtx) const;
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
    /// Checks ActorFlag2::_40.
    bool sub_7100D10FB8() const;
    bool sub_7100D11048() const;
    /// Checks whether the actor is owned by a placement object with flag 0x20000 (or _1a0).
    bool sub_7100D10F0C() const;
    bool checkFlag2B() const;

    bool deleteLater(BaseProc::DeleteReason reason) const;
    bool deleteEx(BaseProc::DeleteReason reason) const;
    /// Same as deleteEx, but also sets the die info of the actor.
    bool deleteWithDieInfo(uking::act::DieInfo::Type type) const;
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
    bool isFadeOutDeleting() const;
    bool hasSpecialJobTypeOverride(s32 type) const;
    /// @param min,max Optional
    /// @return false if the actor has no model.
    bool getAabb(sead::Vector3f* min, sead::Vector3f* max) const;
    /// Returns an undefined bounding box if the actor has no model.
    // 0x0000007100d0fd54
    const sead::BoundBox3f& getAabb() const;
    f32 getAttackTargetOffsetBack() const;

    res::GParamList* getGParamList() const;
    res::Shop* getShopData() const;

    /// If the actor is riding something, this returns the character of its mount.
    phys::NavMeshCharacter* getNavMeshCharacter() const;
    const sead::SafeString& getAttackSpHitActor() const;
    const sead::SafeString& getAttackSpHitTag() const;
    const sead::SafeString& getAttackWeakHitTag() const;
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
    void get46c(sead::Vector3f* out) const;
    /// Returns (1, 1, 1) if there is no actor.
    const sead::Vector3f& getScale() const;
    f32 getScaleX() const;
    /// Outputs the gravity of the physics system and returns false if there is no actor.
    bool getGravity(sead::Vector3f* gravity) const;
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
    bool getChemicalMtxMaybe(sead::Matrix34f* mtx) const;
    /// Returns 0 if the actor has no chemical.
    f32 getChemicalVoltage() const;
    f32 getChemical1bc() const;
    /// Returns 0 if the actor has no chemical.
    f32 getChemicalRadius() const;
    Chemical* getChemical() const;

    // The chemical of the actor is used if `idx` is negative.
    bool sub_7100D12F08(s32 idx) const;
    s32 getChemicalState(s32 idx) const;
    bool isChemicalIgnitable(s32 idx) const;
    bool isChemicalConductive(s32 idx) const;

    bool sub_7100D0FFDC(s32 idx) const;

    // The first object is used if `idx` is negative.
    bool isChemicalObjectBurningMaybe(s32 idx) const;
    s32 getChemicalObjectFireLevel(s32 idx) const;
    f32 getChemicalObjectWetRatio(s32 idx) const;
    bool sub_7100D13654(s32 idx) const;
    bool sub_7100D1370C(s32 idx) const;
    /// Returns -1 if the actor has no chemical objects.
    s32 sub_7100D137C0(const sead::SafeString& shape_name) const;

    // These forward the chemical objects of the actor to the ChemicalMgr. They always return false.
    bool sub_7100D12640(const Chemical* other, u32 a2) const;
    bool sub_7100D12758(const Chemical* other, u32 a2, s32 idx) const;

    bool sub_7100D1463C() const;
    bool isMagneGrabbed() const;
    bool isMagneGrabBlockedByContact() const;
    bool isPlayerStandingOnActorMaybe() const;
    bool getMagneGrabPos(sead::Vector3f* pos) const;
    /// Starts the magne grab unless the actor is sleeping or about to sleep.
    bool startMagneGrab() const;
    bool isElectrifiableBy(Chemical* chemical) const;
    bool isRidingMaybe() const;
    bool hasRiderMaybe() const;
    /// Returns 1 if the actor cannot be ridden.
    uking::act::AnimalType getRiddenAnimalType() const;
    uking::act::Gear getRideableGear() const;
    uking::act::Gear getRideableCurrentGearMaybe() const;
    /// Gets the gear of the animal that this actor is riding.
    uking::act::Gear getMountCurrentGearMaybe() const;
    /// Returns 1 if the actor has no life.
    s32 actorGetLife() const;
    s32 actorGetMaxLife() const;
    f32 getMainBodyVolume() const;
    bool isHeldByActor() const;
    bool sub_7100D13F38() const;
    bool isDoNotDeleteFlagSet() const;
    bool isAwarenessSourceDisabled() const;

    void setThisActorAsParent(BaseProc* child, bool delete_parent_on_delete);
    void setThisActorAsChild(BaseProc* parent, bool delete_child_on_delete);

    s32 getNumAttClients() const;
    bool isAttClientEnabled(const sead::SafeString& client) const;
    bool isAttClientEnabled(s32 idx) const;
    /// Returns AttType::Invalid if there is no such client.
    AttType getAttType(s32 idx) const;
    bool checkAttClient(const sead::SafeString& client, Actor* player,
                        const res::AttPlayerParam* player_param, bool x) const;

    bool isFlyingBalloon() const;
    u32 getBalloonHungActorBaseProcID() const;

    bool checkFlag25() const;
    /// @param bit Index of an ActorFlag2 bit
    bool checkFlagBit(s32 bit) const;
    bool hasMainBodyOrController() const;

    phys::SystemGroupHandler* getGroupHandler(phys::ContactLayerType type) const;
    phys::SystemGroupHandler* getOwnGroupHandler(phys::ContactLayerType type) const;
    phys::StaticCompoundRigidBodyGroup* const& getFieldBodyGroup() const;
    /// Outputs a null vector if there is no main body.
    bool getMainBodyCenterOfMassInLocal(sead::Vector3f* pos) const;
    bool getMainBodyMaterialMask(phys::MaterialMask* mask) const;
    bool getMainBodyContactLayer(phys::ContactLayer* layer) const;
    /// Checks whether another actor can reach this actor on the nav mesh.
    /// @param max_distance Maximum distance between this actor and the nav mesh. Ignored if it is
    /// negative.
    /// @param max_distance_static Used instead of max_distance if it is positive and this actor is
    /// not moving.
    bool isReachableOnNavMeshMaybe(Actor* other, f32 max_distance, f32 max_distance_static) const;
    /// Lets a navmesh character ignore the navmesh cut of this actor.
    bool addIgnoredNavMeshCut(phys::NavMeshCharacter* character) const;
    /// Connects the main body of the actor to a constraint.
    bool setConstraintBodyB(phys::Constraint* constraint) const;
    bool isInSwimmingFormMaybe() const;
    /// Returns -1 if there is no character controller.
    f32 getCharacterFormRadiusMaybe() const;
    void searchBone(gsys::BoneAccessKeyEx* key, const sead::SafeString& name) const;

    f32 getHorseMoveRadius() const;
    f32 getHorseAvoidOffset() const;
    bool horseTargetedIsCircularMoveAlways() const;

    xlink::XLink* getXLink() const;

    /// Sets the matrix of the actor if it is sleeping.
    bool setMtxIfSleeping(const sead::Matrix34f& mtx) const;
    void combineDamageStruct20(Struct20Base* data) const;
    void sub_7100D15038(Actor* other) const;
    void sub_7100D150E8(Actor* other) const;
    void sub_7100D15198(const sead::Vector3f& a1, const sead::Vector3f& a2, f32 a3) const;
    /// Prevents the actor from being created again?
    void set687() const;
    void setWarpEffectValueMaybe(f32 value) const;
    void increment720() const;
    void decrement720() const;
    void set68dTo1() const;
    void set68dTo2() const;
    void set68dTo3() const;
    void set68dTo4() const;

    /// @param type Only used for actors. For link tags, this only affects which flag is checked.
    bool isSignalOn(s32 type) const;
    void triggerLink() const;
    /// Sends a message to every actor that is linked to this one.
    void sendMessageToLinkedActors(s32 list_idx, MessageTransceiverBase* sender, u32 link_arrays,
                                   u32 directions, MessageType type, void* user_data,
                                   const sead::SafeString* name) const;

    /// Returns -1 if there is no such parameter.
    s32 getEquipStandSlot() const;
    /// Returns -1 if there is no such parameter.
    s32 getArmorDyeColor() const;
    /// Returns -2 if there is no such parameter.
    s32 getShopSellType() const;
    const sead::SafeString& getRandomDrop(const sead::SafeString& table) const;

    /// Checks Actor::_4f8.
    // 0x0000007100d0f048
    bool isNoDrawMaybe() const;
    // 0x0000007100d0fdf8
    AwarenessSourceBase* getAwarenessSource() const;

    Actor* getActor() const;

private:
    static MesTransceiverId sNullMesTransceiverId;
    static phys::StaticCompoundRigidBodyGroup* sNullFieldBodyGroup;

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
