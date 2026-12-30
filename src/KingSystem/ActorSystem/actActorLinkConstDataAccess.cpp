#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actDieInfo.h"
#include "Game/Actor/actMagneComponent.h"
#include "Game/Actor/actRideInfo.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actHeldState.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/ActorSystem/actStopTimerUtil.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Chemical/chmObjectSet.h"
#include "KingSystem/Map/mapLinkTag.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyFromShape.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Resource/Actor/resResourceDrop.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/Actor/resResourceModelList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemy.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorseTargetedInfo.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLiftable.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSystem.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"
#include "KingSystem/World/worldChemicalMgr.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::act {

MesTransceiverId ActorLinkConstDataAccess::sNullMesTransceiverId;
phys::StaticCompoundRigidBodyGroup* ActorLinkConstDataAccess::sNullFieldBodyGroup = nullptr;

/// Checks whether an actor is owned by a placement object with flag 0x20000 (or has _1a0).
static bool isOwnedByFlag20000ObjectMaybe(const Actor* actor) {
    if (actor->get1a0())
        return true;
    if (actor->getMapObject() &&
        actor->getMapObject()->getFlags0().isOn(map::Object::Flag0::_20000)) {
        return true;
    }
    return false;
}

static Actor* getActorFromProc(BaseProc* proc) {
    return proc ? sead::DynamicCast<Actor>(proc) : nullptr;
}

bool ActorLinkConstDataAccess::acquireActor(const BaseProcAccessor& other) {
    return acquire(getProcIfActor(other.mProc));
}

bool ActorLinkConstDataAccess::hasProc(BaseProc* proc) const {
    return mProc == proc;
}

bool ActorLinkConstDataAccess::hasProc(const BaseProcLink& link) const {
    return link.hasProcById(getActor());
}

bool ActorLinkConstDataAccess::linkAcquire(BaseProcLink* link) const {
    auto* proc = getActor();
    if (proc)
        return link->acquire(proc, false);

    link->reset();
    return false;
}

bool ActorLinkConstDataAccess::linkAcquireImmediately(BaseProcLink* link) const {
    auto* proc = getActor();
    if (proc)
        return link->acquire(proc, true);

    link->reset();
    return false;
}

const MesTransceiverId* ActorLinkConstDataAccess::getMessageTransceiverId() const {
    auto* actor = getActor();
    if (!actor || actor->checkFlag(Actor::ActorFlag::_2e))
        return &sNullMesTransceiverId;
    return actor->getMesTransceiverId();
}

bool ActorLinkConstDataAccess::isPlayerProfile() const {
    return act::isPlayerProfile(getActor());
}

bool ActorLinkConstDataAccess::isWeaponProfile() const {
    return act::isWeaponProfile(getActor());
}

bool ActorLinkConstDataAccess::isNPCProfile() const {
    return act::isNPCProfile(getActor());
}

bool ActorLinkConstDataAccess::isEnemyProfile() const {
    return act::isEnemyProfile(getActor());
}

const sead::SafeString& ActorLinkConstDataAccess::getProfile() const {
    auto* actor = getActor();
    return actor && actor->getParam() ? actor->getProfile() : sead::SafeString::cEmptyString;
}

void ActorLinkConstDataAccess::debugLog(s32, const sead::SafeString&) const {
    // Intentionally left empty.
}

const sead::SafeString& ActorLinkConstDataAccess::getName() const {
    auto* proc = getProcIfActor(mProc);
    if (!proc)
        return sead::SafeString::cEmptyString;
    return proc->getName();
}

const sead::SafeString& ActorLinkConstDataAccess::getLiftType() const {
    auto* actor = getActor();
    if (!actor)
        return sead::SafeString::cEmptyString;
    return actor->getParam()->getRes().mGParamList->getLiftable()->mLiftType.ref();
}

bool ActorLinkConstDataAccess::isDisableFreezeLift() const {
    auto* actor = getActor();
    if (!actor)
        return false;
    return actor->getParam()->getRes().mGParamList->getLiftable()->mDisableFreezeLift.ref();
}

bool ActorLinkConstDataAccess::isDisableBurnLift() const {
    auto* actor = getActor();
    if (!actor)
        return false;
    return actor->getParam()->getRes().mGParamList->getLiftable()->mDisableBurnLift.ref();
}

bool ActorLinkConstDataAccess::hasTag(const char* tag) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    return actor->getParam()->getRes().mActorLink->hasTag(tag);
}

bool ActorLinkConstDataAccess::hasTag(u32 tag) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    return actor->getParam()->getRes().mActorLink->hasTag(tag);
}

const char* ActorLinkConstDataAccess::getUniqueName() const {
    auto* actor = getActor();
    if (!actor)
        return nullptr;
    return actor->getUniqueName();
}

u32 ActorLinkConstDataAccess::getId() const {
    auto* proc = getActor();
    if (!proc)
        return 0xffffffff;
    return proc->getId();
}

bool ActorLinkConstDataAccess::acquireConnectedCalcParent(BaseProcAccessor* accessor) const {
    auto* proc = getActor();
    if (!proc)
        return false;

    accessor->acquire(sead::DynamicCast<Actor>(proc->getConnectedCalcParent()));
    return accessor->mProc != nullptr;
}

bool ActorLinkConstDataAccess::acquireConnectedCalcChild(BaseProcAccessor* accessor) const {
    auto* proc = getActor();
    if (!proc)
        return false;

    accessor->acquire(sead::DynamicCast<Actor>(proc->getConnectedCalcChild()));
    return accessor->mProc != nullptr;
}

bool ActorLinkConstDataAccess::hasConnectedCalcParent() const {
    auto* proc = getActor();
    return proc && sead::DynamicCast<Actor>(proc->getConnectedCalcParent()) != nullptr;
}

bool ActorLinkConstDataAccess::checkFlag2B() const {
    auto* actor = getActor();
    if (!actor)
        return false;
    return actor->checkFlag(Actor::ActorFlag::_2b);
}

bool ActorLinkConstDataAccess::deleteLater(BaseProc::DeleteReason reason) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    return actor->deleteLater(reason);
}

bool ActorLinkConstDataAccess::deleteEx(BaseProc::DeleteReason reason) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    return actor->deleteEx(Actor::DeleteType::_1, reason);
}

bool ActorLinkConstDataAccess::sleep(BaseProc::SleepWakeReason reason) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    actor->sleep(reason);
    return true;
}

bool ActorLinkConstDataAccess::wakeUp(BaseProc::SleepWakeReason reason) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    actor->wakeUp(reason);
    return true;
}

bool ActorLinkConstDataAccess::setProperties(int x, const sead::Matrix34f& mtx,
                                             const sead::Vector3f* vel,
                                             const sead::Vector3f* ang_vel,
                                             const sead::Vector3f* scale, bool is_life_infinite,
                                             int i, int life) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    actor->setProperties(x, mtx, vel, ang_vel, scale, is_life_infinite, i, life);
    return true;
}

bool ActorLinkConstDataAccess::setProperties(const sead::Matrix34f& mtx, const sead::Vector3f* vel,
                                             const sead::Vector3f* ang_vel,
                                             const sead::Vector3f* scale, bool is_life_infinite,
                                             int i, int life) const {
    return setProperties(0, mtx, vel, ang_vel, scale, is_life_infinite, i, life);
}

bool ActorLinkConstDataAccess::isStateSleep() const {
    auto* actor = getActor();
    return actor && actor->isSleep();
}

bool ActorLinkConstDataAccess::isStateCalc() const {
    auto* actor = getActor();
    return actor && actor->isCalc();
}

bool ActorLinkConstDataAccess::isNoDrawMaybe() const {
    auto* actor = getActor();
    return actor && actor->get4f8() > 0.0f;
}

bool ActorLinkConstDataAccess::isDeletedOrDeleting() const {
    auto* actor = getActor();
    return actor && actor->isDeletedOrDeleting();
}

AwarenessSourceBase* ActorLinkConstDataAccess::getAwarenessSource() const {
    auto* actor = getActor();
    if (!actor || !actor->getAwarenessSourceHolder() ||
        !actor->getAwarenessSourceHolder()->getSource()) {
        return nullptr;
    }
    return actor->getAwarenessSourceHolder()->getSource();
}

res::GParamList* ActorLinkConstDataAccess::getGParamList() const {
    auto* actor = getActor();
    if (!actor)
        return nullptr;
    return actor->getParam()->getRes().mGParamList;
}

res::Shop* ActorLinkConstDataAccess::getShopData() const {
    auto* actor = getActor();
    if (!actor)
        return nullptr;
    return actor->getParam()->getRes().mShopData;
}

phys::NavMeshCharacter* ActorLinkConstDataAccess::getNavMeshCharacter() const {
    auto* actor = getActor();
    if (!actor)
        return nullptr;
    auto* ride_info = actor->getRideInfo();
    if (ride_info && ride_info->mNavMeshCharacter)
        return ride_info->mNavMeshCharacter;
    return actor->getNavMeshCharacter();
}

const sead::SafeString& ActorLinkConstDataAccess::getAttackSpHitActor() const {
    auto* actor = getActor();
    if (!actor)
        return sead::SafeString::cEmptyString;
    return actor->getParam()->getRes().mGParamList->getAttack()->mSpHitActor.ref();
}

const sead::SafeString& ActorLinkConstDataAccess::getAttackSpHitTag() const {
    auto* actor = getActor();
    if (!actor)
        return sead::SafeString::cEmptyString;
    return actor->getParam()->getRes().mGParamList->getAttack()->mSpHitTag.ref();
}

const sead::SafeString& ActorLinkConstDataAccess::getAttackWeakHitTag() const {
    auto* actor = getActor();
    if (!actor)
        return sead::SafeString::cEmptyString;
    return actor->getParam()->getRes().mGParamList->getAttack()->mSpWeakHitActor.ref();
}

f32 ActorLinkConstDataAccess::getAttackSpHitRatio() const {
    auto* actor = getActor();
    if (!actor)
        return 1.0f;
    return actor->getParam()->getRes().mGParamList->getAttack()->mSpHitRatio.ref();
}

s32 ActorLinkConstDataAccess::getAttackPower() const {
    auto* actor = getActor();
    if (!actor)
        return 0;
    return actor->getParam()->getRes().mGParamList->getAttack()->mPower.ref();
}

map::ObjectLinkData* ActorLinkConstDataAccess::getMapObjectLinkData() const {
    auto* actor = getActor();
    if (!actor)
        return nullptr;

    auto* object = actor->getMapObject();
    if (!object)
        return nullptr;

    return object->getLinkData();
}

map::Object* ActorLinkConstDataAccess::getMapObject() const {
    auto* actor = getActor();
    if (!actor)
        return nullptr;
    return actor->getMapObject();
}

s32 ActorLinkConstDataAccess::getEnemyRank() const {
    auto* actor = getActor();
    if (!actor)
        return 0;

    auto* gparam = actor->getParam()->getRes().mGParamList;
    if (!gparam || !gparam->getEnemy())
        return 0;

    return gparam->getEnemy()->mRank.ref();
}

bool ActorLinkConstDataAccess::getSameGroupActorName(sead::SafeString* name) const {
    auto* actor = getActor();
    if (!actor) {
        *name = sead::SafeString::cEmptyString;
        return false;
    }

    auto* gparam = actor->getParam()->getRes().mGParamList;
    if (!gparam || !gparam->getSystem()) {
        *name = actor->getName();
        return false;
    }

    const auto& group_name = gparam->getSystem()->mSameGroupActorName.ref();
    if (group_name.isEmpty()) {
        *name = actor->getName();
        return false;
    }

    *name = group_name;
    return true;
}

bool ActorLinkConstDataAccess::checkFlag18() const {
    auto* actor = getActor();
    return actor && actor->checkFlag(Actor::ActorFlag::_18);
}

bool ActorLinkConstDataAccess::isPlayerTheConnectedParent() const {
    auto* actor = getActor();
    if (!actor)
        return false;

    auto* parent = sead::DynamicCast<Actor>(actor->getConnectedCalcParent());
    if (!parent)
        return false;

    return parent->getProfile() == "Player";
}

void ActorLinkConstDataAccess::setThisActorAsParent(BaseProc* child, bool delete_parent_on_delete) {
    auto* actor = getActor();
    if (!actor)
        return;
    child->setConnectedCalcParent(actor, delete_parent_on_delete);
}

void ActorLinkConstDataAccess::setThisActorAsChild(BaseProc* parent, bool delete_child_on_delete) {
    auto* actor = getActor();
    if (!actor)
        return;
    parent->setConnectedCalcChild(actor, delete_child_on_delete);
}

bool ActorLinkConstDataAccess::isAttClientEnabled(const sead::SafeString& client) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    return act::isAttClientEnabled(actor, client);
}

bool ActorLinkConstDataAccess::isFlyingBalloon() const {
    auto* actor = getActor();
    if (!actor)
        return false;
    bool* value;
    return actor->getRootAi()->getAITreeVariable(&value, "IsFlyingBalloon") && *value;
}

u32 ActorLinkConstDataAccess::getBalloonHungActorBaseProcID() const {
    auto* actor = getActor();
    if (!actor)
        return -1;
    int* value;
    if (!actor->getRootAi()->getAITreeVariable(&value, "BalloonHungActorBaseProcID"))
        return -1;
    return *value;
}

bool ActorLinkConstDataAccess::checkFlag25() const {
    auto* actor = getActor();
    return actor && actor->checkFlag(Actor::ActorFlag::_25);
}

f32 ActorLinkConstDataAccess::getHorseMoveRadius() const {
    auto* actor = getActor();
    if (!actor)
        return -1.0;
    return actor->getParam()->getRes().mGParamList->getHorseTargetedInfo()->mHorseMoveRadius.ref();
}

f32 ActorLinkConstDataAccess::getHorseAvoidOffset() const {
    auto* actor = getActor();
    if (!actor)
        return -1.0;
    return actor->getParam()->getRes().mGParamList->getHorseTargetedInfo()->mHorseAvoidOffset.ref();
}

bool ActorLinkConstDataAccess::horseTargetedIsCircularMoveAlways() const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* gparam = actor->getParam()->getRes().mGParamList;
    return gparam->getHorseTargetedInfo()->mIsCircularMoveAlways.ref();
}

const sead::Matrix34f& ActorLinkConstDataAccess::getActorMtx() const {
    const Actor* actor = mProc ? sead::DynamicCast<Actor>(mProc) : nullptr;
    if (actor)
        return actor->getMtx();
    return sead::Matrix34f::ident;
}

void ActorLinkConstDataAccess::getHomeMtx(sead::Matrix34f* mtx) const {
    if (auto* actor = getActor())
        actor->getHomeMtx(mtx);
    else
        mtx->makeIdentity();
}

// NON_MATCHING: tail call
bool ActorLinkConstDataAccess::getMainBodyMtx(sead::Matrix34f* mtx) const {
    if (auto* actor = getActorFromProc(mProc)) {
        if (auto* body = actor->getMainBody()) {
            body->getRigidBodyAccessor().getTransform(mtx);
            return true;
        }
    }
    auto* actor = getActorFromProc(mProc);
    *mtx = actor ? actor->getMtx() : sead::Matrix34f::ident;
    return false;
}

bool ActorLinkConstDataAccess::getBodyMtx(sead::Matrix34f* mtx,
                                          const sead::SafeString& name) const {
    if (auto* actor = getActorFromProc(mProc)) {
        if (auto* body = actor->findPhysicsBody("Body", name.cstr())) {
            body->getRigidBodyAccessor().getTransform(mtx);
            return true;
        }
    }
    auto* actor = getActorFromProc(mProc);
    *mtx = actor ? actor->getMtx() : sead::Matrix34f::ident;
    return false;
}

xlink::XLink* ActorLinkConstDataAccess::getXLink() const {
    auto* actor = getActorFromProc(mProc);
    return actor ? actor->getXLink() : nullptr;
}

bool ActorLinkConstDataAccess::isMagneGrabbed() const {
    auto* actor = getActorFromProc(mProc);
    if (!actor)
        return false;
    auto* magne = actor->getMagneComponent();
    return magne && magne->isMagneGrabbed();
}

bool ActorLinkConstDataAccess::isMagneGrabBlockedByContact() const {
    auto* actor = getActorFromProc(mProc);
    if (!actor)
        return false;
    auto* magne = actor->getMagneComponent();
    return magne && magne->isMagneGrabBlockedByContact();
}

uking::act::Rideable* ActorLinkConstDataAccess::getRideable() const {
    auto* actor = getActor();
    return actor ? actor->getRideable() : nullptr;
}

// NON_MATCHING: tail call
uking::act::RideableProcLink* ActorLinkConstDataAccess::getRiderLink() const {
    auto* actor = getActor();
    return actor ? actor->getRiderLink() : nullptr;
}

Schedule* ActorLinkConstDataAccess::getSchedule() const {
    auto* actor = getActor();
    return actor ? actor->getSchedule() : nullptr;
}

bool ActorLinkConstDataAccess::isInWaterMaybe() const {
    auto* actor = getActor();
    return actor && actor->get68f();
}

const sead::Vector3f& ActorLinkConstDataAccess::getPreviousPos() const {
    auto* actor = getActor();
    return actor ? actor->getPreviousPos() : sead::Vector3f::zero;
}

const sead::Vector3f& ActorLinkConstDataAccess::getPreviousPos2() const {
    auto* actor = getActorFromProc(mProc);
    return actor ? actor->getPreviousPos2() : sead::Vector3f::zero;
}

const sead::Vector3f& ActorLinkConstDataAccess::get448() const {
    auto* actor = getActorFromProc(mProc);
    return actor ? actor->get448() : sead::Vector3f::zero;
}

const sead::Vector3f& ActorLinkConstDataAccess::get484() const {
    auto* actor = getActorFromProc(mProc);
    return actor ? actor->getPreviousPos3() : sead::Vector3f::zero;
}

const sead::Vector3f& ActorLinkConstDataAccess::get454() const {
    auto* actor = getActorFromProc(mProc);
    return actor ? actor->get454() : sead::Vector3f::zero;
}

const sead::Vector3f& ActorLinkConstDataAccess::get460() const {
    auto* actor = getActorFromProc(mProc);
    return actor ? actor->get460() : sead::Vector3f::zero;
}

const sead::Vector3f& ActorLinkConstDataAccess::get478() const {
    auto* actor = getActorFromProc(mProc);
    return actor ? actor->get478() : sead::Vector3f::zero;
}

const sead::Vector3f& ActorLinkConstDataAccess::getVelocity() const {
    auto* actor = getActorFromProc(mProc);
    return actor ? actor->getVelocity() : sead::Vector3f::zero;
}

const sead::Vector3f& ActorLinkConstDataAccess::getAngVelocity() const {
    auto* actor = getActorFromProc(mProc);
    return actor ? actor->getAngVelocity() : sead::Vector3f::zero;
}

f32 ActorLinkConstDataAccess::getMass() const {
    auto* actor = getActor();
    return actor ? actor->getMass() : 0;
}

f32 ActorLinkConstDataAccess::get490() const {
    auto* actor = getActor();
    return actor ? actor->get490() : 0;
}

f32 ActorLinkConstDataAccess::getWaterDepthMaybe() const {
    auto* actor = getActor();
    if (!actor || !actor->get68f())
        return 0;
    const f32 y = actor->getMtx().getTranslation().y;
    return actor->get6f0() - y;
}

bool ActorLinkConstDataAccess::checkFlagBit(s32 bit) const {
    auto* actor = getActor();
    return actor && actor->getActorFlags2Prev().isOn(Actor::ActorFlag2(1 << bit));
}

// NON_MATCHING: the original uses a branch for the last condition
bool ActorLinkConstDataAccess::hasMainBodyOrController() const {
    auto* actor = getActor();
    if (!actor)
        return false;
    if (!actor->getMainBody() && !actor->getCharacterController())
        return false;
    return true;
}

f32 ActorLinkConstDataAccess::getChemicalVoltage() const {
    auto* actor = getActor();
    if (!actor)
        return 0;
    auto* chemical = actor->getChemicalStuff();
    return chemical ? chemical->getVoltage() : 0;
}

f32 ActorLinkConstDataAccess::getChemical1bc() const {
    auto* actor = getActor();
    if (!actor)
        return 0;
    auto* chemical = actor->getChemicalStuff();
    return chemical ? chemical->get1bc() : 0;
}

bool ActorLinkConstDataAccess::isRidingMaybe() const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* info = actor->getRideInfo();
    return info && info->isRidingMaybe();
}

void ActorLinkConstDataAccess::getHomeMtxLocal(sead::Matrix34f* mtx) const {
    if (auto* actor = getActor())
        *mtx = actor->getHomeMtxLocal();
    else
        mtx->makeIdentity();
}

phys::StaticCompoundRigidBodyGroup* const& ActorLinkConstDataAccess::getFieldBodyGroup() const {
    auto* actor = getActorFromProc(mProc);
    return actor ? actor->getFieldBodyGroup() : sNullFieldBodyGroup;
}

phys::SystemGroupHandler*
ActorLinkConstDataAccess::getGroupHandler(phys::ContactLayerType type) const {
    auto* actor = getActor();
    if (!actor || !actor->getPhysics())
        return nullptr;
    return actor->getPhysics()->getGroupHandler(type);
}

phys::SystemGroupHandler*
ActorLinkConstDataAccess::getOwnGroupHandler(phys::ContactLayerType type) const {
    auto* actor = getActor();
    if (!actor || !actor->getPhysics())
        return nullptr;
    return actor->getPhysics()->getOwnGroupHandler(type);
}

void ActorLinkConstDataAccess::get46c(sead::Vector3f* out) const {
    if (!out)
        return;

    if (auto* actor = getActor())
        *out = actor->get46c();
    else
        *out = sead::Vector3f::zero;
}

bool ActorLinkConstDataAccess::sub_7100D10F0C() const {
    auto* actor = getActor();
    return actor && isOwnedByFlag20000ObjectMaybe(actor);
}

bool ActorLinkConstDataAccess::sub_7100D10FB8() const {
    auto* actor = getActor();
    return actor && actor->getActorFlags2().isOn(Actor::ActorFlag2::_40);
}

bool ActorLinkConstDataAccess::sub_7100D11048() const {
    auto* actor = getActor();
    if (!actor)
        return false;
    return actor->m57();
}

bool ActorLinkConstDataAccess::getChemicalMtxMaybe(sead::Matrix34f* mtx) const {
    auto* actor = getActor();
    if (actor) {
        if (auto* chemical = actor->getChemicalStuff()) {
            chemical->getMtx(mtx);
            return true;
        }
    }
    mtx->makeIdentity();
    return false;
}

f32 ActorLinkConstDataAccess::getChemicalRadius() const {
    auto* actor = getActor();
    if (!actor)
        return 0.0f;
    auto* chemical = actor->getChemicalStuff();
    return chemical ? chemical->getRadius() : 0.0f;
}

// NON_MATCHING: extra null check for the parent
bool ActorLinkConstDataAccess::getParentMtx(sead::Matrix34f* mtx) const {
    auto* actor = getActor();
    if (actor && sead::DynamicCast<Actor>(actor->getConnectedCalcParent())) {
        *mtx = sead::DynamicCast<Actor>(actor->getConnectedCalcParent())->getMtx();
        return true;
    }
    mtx->makeIdentity();
    return false;
}

bool ActorLinkConstDataAccess::getMainBodyCenterOfMass(sead::Vector3f* pos) const {
    auto* actor = getActor();
    if (actor) {
        if (auto* body = actor->getMainBody()) {
            body->getCenterOfMassInWorld(pos);
            return true;
        }
    }
    getActorMtx().getTranslation(*pos);
    return false;
}

bool ActorLinkConstDataAccess::getMainBodyCenterOfMassInLocal(sead::Vector3f* pos) const {
    if (!pos)
        return false;

    auto* actor = getActor();
    if (actor) {
        if (auto* body = actor->getMainBody()) {
            body->getCenterOfMassInLocal(pos);
            return true;
        }
    }
    *pos = sead::Vector3f::zero;
    return false;
}

bool ActorLinkConstDataAccess::getMainBodyMaterialMask(phys::MaterialMask* mask) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* body = sead::DynamicCast<phys::RigidBodyFromShape>(actor->getMainBody());
    if (!body)
        return false;
    *mask = *body->tryGetMaterialMask();
    return true;
}

bool ActorLinkConstDataAccess::getMainBodyContactLayer(phys::ContactLayer* layer) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* body = actor->getMainBody();
    if (!body)
        return false;
    *layer = body->getContactLayer();
    return true;
}

bool ActorLinkConstDataAccess::sub_7100D11B14(sead::Vector3f* pos) const {
    if (auto* actor = getActor())
        return actor->x_18(pos);
    getActorMtx().getTranslation(*pos);
    return false;
}

bool ActorLinkConstDataAccess::getMagneGrabPos(sead::Vector3f* pos) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* magne = actor->getMagneComponent();
    if (!magne)
        return false;
    magne->getMagneGrabPos(pos, nullptr);
    return true;
}

bool ActorLinkConstDataAccess::getStopTimerPos(sead::Vector3f* pos) const {
    if (auto* actor = getActor()) {
        act::getStopTimerPos(pos, actor);
        return true;
    }
    getActorMtx().getTranslation(*pos);
    return false;
}

bool ActorLinkConstDataAccess::getStopTimerMtx(sead::Matrix34f* mtx) const {
    if (auto* actor = getActor()) {
        act::getStopTimerMtx(mtx, actor);
        return true;
    }
    mtx->makeIdentity();
    return false;
}

bool ActorLinkConstDataAccess::hasRiderMaybe() const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* link = actor->getRiderLink();
    return link && link->getRiderType();
}

const sead::Vector3f& ActorLinkConstDataAccess::getScale() const {
    auto* actor = getActorFromProc(mProc);
    return actor ? actor->getScale() : sead::Vector3f::ones;
}

f32 ActorLinkConstDataAccess::getScaleX() const {
    auto* actor = getActor();
    return actor ? actor->getScale().x : 1.0f;
}

bool ActorLinkConstDataAccess::addIgnoredNavMeshCut(phys::NavMeshCharacter* character) const {
    auto* actor = getActor();
    if (!actor || !actor->getPhysics())
        return false;
    auto* cuts = actor->getPhysics()->getNavMeshCuts();
    if (!cuts || !cuts->isBufferReady())
        return false;
    return character->addIgnoredCutMaybe(cuts->getBufferPtr()).isValid();
}

bool ActorLinkConstDataAccess::isReachableOnNavMeshMaybe(Actor* other, f32 max_distance,
                                                         f32 max_distance_static) const {
    auto* other_character = other->getNavMeshCharacter();
    if (!other_character)
        return false;

    auto* actor = getActor();
    if (!actor)
        return false;

    auto* ride_info = actor->getRideInfo();
    if (ride_info && ride_info->isRidingMaybe()) {
        ActorLinkConstDataAccess mount;
        act::acquireActor(&ride_info->getMountLink(), &mount);
        return mount.isReachableOnNavMeshMaybe(other, -1.0f, -1.0f);
    }

    auto* character = actor->getNavMeshCharacter();
    if (!character)
        return false;

    if (max_distance >= 0.0f) {
        sead::Vector3f pos;
        character->getNavMeshPosMaybe(&pos);

        sead::Vector3f actor_pos;
        actor->getMtx().getTranslation(actor_pos);
        if (max_distance_static > 0.0f &&
            sead::Mathf::equalsEpsilon(actor->getVelocity().squaredLength(), 0.0f)) {
            const f32 dx = actor_pos.x - pos.x;
            const f32 dz = actor_pos.z - pos.z;
            if (dx * dx + dz * dz > max_distance_static * max_distance_static)
                return false;
        } else {
            const f32 dx = actor_pos.x - pos.x;
            const f32 dz = actor_pos.z - pos.z;
            if (dx * dx + dz * dz > max_distance * max_distance)
                return false;
        }
    }

    return other_character->canTraverse(character->getMaterial());
}

bool ActorLinkConstDataAccess::sub_7100D12640(const Chemical* other, u32 a2) const {
    auto* actor = getActor();
    if (!actor || !actor->getChemical())
        return false;

    const s32 num = actor->getChemical()->getNumObjects();
    for (s32 i = 0; i < num; ++i)
        world::Manager::instance()->getChemicalMgr()->sub_71010CBDCC(actor->x_4(i), other, a2);
    return false;
}

bool ActorLinkConstDataAccess::sub_7100D12758(const Chemical* other, u32 a2, s32 idx) const {
    auto* actor = getActor();
    if (!actor || !actor->getChemical())
        return false;

    const s32 num = actor->getChemical()->getNumObjects();
    if (num < 1)
        return false;

    const bool use_actor_chemical = idx < 0 || num < idx;
    auto* mgr = world::Manager::instance()->getChemicalMgr();
    mgr->sub_71010CBDCC(use_actor_chemical ? actor->getChemicalStuff() : actor->x_4(idx), other,
                        a2);
    return false;
}

void ActorLinkConstDataAccess::searchBone(gsys::BoneAccessKeyEx* key,
                                          const sead::SafeString& name) const {
    auto* actor = getActor();
    if (!actor) {
        key->getKey() = {};
        return;
    }
    if (!actor->getModel()) {
        key->getKey() = {};
        return;
    }
    key->search(actor->getModel(), name);
}

bool ActorLinkConstDataAccess::getBoneMtx(sead::Matrix34f* mtx,
                                          const sead::SafeString& name) const {
    auto* actor = getActor();
    if (actor) {
        isRope(actor);

        if (auto* model = actor->getModel()) {
            auto key = model->searchBone(name);
            if (!key.isValid()) {
                sead::FixedSafeString<128> lower_name;
                // The terminator is copied as well.
                sead::SafeString::iterator end = name.end();
                ++end;
                for (auto it = name.begin(); end != it; ++it) {
                    if ('A' <= *it && *it <= 'Z')
                        lower_name.append(*it + ('a' - 'A'));
                    else
                        lower_name.append(*it);
                }
                key = model->searchBone(lower_name);
            }

            if (key.isValid()) {
                model->getUnits()
                    .unsafeAt(key.model_unit_index)
                    ->mModelUnit->getBoneWorldMatrix(mtx, key.bone_index);
                return true;
            }
        }
    }
    mtx->makeIdentity();
    return false;
}

static const Chemical* getChemicalByIdx(Actor* actor, s32 idx) {
    if (idx < 0)
        return actor->getChemicalStuff();
    const chm::ObjectSet* objects = actor->getChemical();
    if (!objects)
        return nullptr;
    return objects->getObject(idx);
}

static const Chemical* getChemicalObject(const chm::ObjectSet* objects, s32 idx) {
    return objects->getObject(sead::Mathi::clampMin(idx, 0));
}

bool ActorLinkConstDataAccess::sub_7100D12F08(s32 idx) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* chemical = getChemicalByIdx(actor, idx);
    if (!chemical)
        return false;
    return chemical->sub_7100D9108C();
}

bool ActorLinkConstDataAccess::isElectrifiableBy(Chemical* other) const {
    auto* actor = getActor();
    if (!other)
        return false;
    if (!actor)
        return false;
    auto* chemical = actor->getChemicalStuff();
    if (!chemical)
        return false;
    return chemical->isElectrifiableBy(other);
}

s32 ActorLinkConstDataAccess::getChemicalState(s32 idx) const {
    auto* actor = getActor();
    if (!actor)
        return Chemical::Neutral;
    auto* chemical = getChemicalByIdx(actor, idx);
    if (!chemical)
        return Chemical::Neutral;
    return chemical->getC0();
}

bool ActorLinkConstDataAccess::isChemicalIgnitable(s32 idx) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* chemical = getChemicalByIdx(actor, idx);
    return chemical && chemical->isIgnitable();
}

bool ActorLinkConstDataAccess::isChemicalConductive(s32 idx) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* chemical = getChemicalByIdx(actor, idx);
    return chemical && chemical->isConductiveMaybe();
}

bool ActorLinkConstDataAccess::isChemicalObjectBurningMaybe(s32 idx) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* objects = actor->getChemical();
    if (!objects)
        return false;
    auto* chemical = getChemicalObject(objects, idx);
    if (chemical && chemical->getC0() == Chemical::Burn)
        return true;
    return false;
}

s32 ActorLinkConstDataAccess::getChemicalObjectFireLevel(s32 idx) const {
    auto* actor = getActor();
    if (!actor)
        return 0;
    auto* objects = actor->getChemical();
    if (!objects)
        return 0;
    auto* chemical = getChemicalObject(objects, idx);
    if (!chemical)
        return 0;
    return chemical->getFireLevel();
}

f32 ActorLinkConstDataAccess::getChemicalObjectWetRatio(s32 idx) const {
    auto* actor = getActor();
    if (!actor)
        return 0.0f;
    auto* objects = actor->getChemical();
    if (!objects)
        return 0.0f;
    auto* chemical = getChemicalObject(objects, idx);
    if (!chemical)
        return 0.0f;
    return chemical->getWetRatioMaybe();
}

bool ActorLinkConstDataAccess::sub_7100D13654(s32 idx) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* objects = actor->getChemical();
    if (!objects)
        return false;
    auto* chemical = getChemicalObject(objects, idx);
    if (chemical && chemical->getC0() == Chemical::Burn && chemical->sub_7100D913A8())
        return true;
    return false;
}

bool ActorLinkConstDataAccess::sub_7100D1370C(s32 idx) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* objects = actor->getChemical();
    if (!objects)
        return false;
    auto* chemical = getChemicalObject(objects, idx);
    return chemical && chemical->isAttribute8000Enabled();
}

s32 ActorLinkConstDataAccess::sub_7100D137C0(const sead::SafeString& shape_name) const {
    auto* actor = getActor();
    if (!actor || !actor->getChemical())
        return -1;
    return actor->getChemical()->findObjectIdx(shape_name);
}

s32 ActorLinkConstDataAccess::getNumAttClients() const {
    auto* actor = getActor();
    if (!actor || !actor->getAttention())
        return 0;
    return actor->getAttention()->getNumClients();
}

bool ActorLinkConstDataAccess::isAttClientEnabled(s32 idx) const {
    auto* actor = getActor();
    if (!actor || !actor->getAttention())
        return false;
    const ActorAttention* attention = actor->getAttention();
    auto* client = attention->getClient(idx);
    if (!client)
        return false;
    return client->isEnabled();
}

AttType ActorLinkConstDataAccess::getAttType(s32 idx) const {
    auto* actor = getActor();
    if (!actor || !actor->getAttention())
        return AttType::Invalid;
    const ActorAttention* attention = actor->getAttention();
    auto* client = attention->getClient(idx);
    if (!client)
        return AttType::Invalid;
    return client->getAttType();
}

bool ActorLinkConstDataAccess::checkAttClient(const sead::SafeString& name, Actor* player,
                                              const res::AttPlayerParam* player_param,
                                              bool x) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* client = getAttClientByName(static_cast<const Actor*>(actor), name);
    if (!client)
        return false;
    return client->check(player, player_param, x);
}

bool ActorLinkConstDataAccess::isPlayerStandingOnActorMaybe() const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* magne = actor->getMagneComponent();
    if (!magne)
        return false;
    return magne->isPlayerStandingOnActorMaybe();
}

bool ActorLinkConstDataAccess::isInSwimmingFormMaybe() const {
    if (auto* actor = getActor()) {
        auto* controller = actor->getCharacterController();
        if (controller && actor->getPhysics()) {
            const s32 idx = actor->getPhysics()->findCharacterFormIndexMaybe("Swimming");
            if (idx >= 0 && controller->getFormIdxMaybe() == idx)
                return true;
        }
    }
    return false;
}

bool ActorLinkConstDataAccess::isAwarenessSourceDisabled() const {
    auto* actor = getActor();
    if (!actor || !actor->getAwarenessSourceHolder())
        return false;
    return actor->getAwarenessSourceHolder()->isDisabled();
}

bool ActorLinkConstDataAccess::sub_7100D13F38() const {
    auto* actor = getActor();
    if (!actor || !actor->get598())
        return false;
    return actor->get598()->_8.isOnBit(7);
}

s32 ActorLinkConstDataAccess::actorGetLife() const {
    auto* actor = getActor();
    if (!actor)
        return 0;
    auto* life = actor->getLife();
    return life ? *life : 1;
}

s32 ActorLinkConstDataAccess::actorGetMaxLife() const {
    auto* actor = getActor();
    if (!actor)
        return 0;
    return actor->getMaxLife();
}

f32 ActorLinkConstDataAccess::getMainBodyVolume() const {
    auto* actor = getActor();
    if (!actor)
        return 0.0f;
    auto* body = actor->getMainBody();
    if (!body)
        return 0.0f;
    return body->getVolume();
}

bool ActorLinkConstDataAccess::isDoNotDeleteFlagSet() const {
    auto* actor = getActor();
    return actor && actor->isDoNotDeleteFlagSet();
}

uking::act::Gear ActorLinkConstDataAccess::getMountCurrentGearMaybe() const {
    auto* actor = getActor();
    if (!actor)
        return uking::act::Gear(0);
    auto* info = actor->getRideInfo();
    if (!info)
        return uking::act::Gear(0);

    ActorLinkConstDataAccess mount;
    act::acquireActor(&info->getMountLink(), &mount);
    return mount.getRideableCurrentGearMaybe();
}

uking::act::Gear ActorLinkConstDataAccess::getRideableCurrentGearMaybe() const {
    auto* actor = getActor();
    if (!actor)
        return uking::act::Gear(0);
    auto* rideable = actor->getRideableUnchecked();
    if (!rideable)
        return uking::act::Gear(0);
    return rideable->getASController().getCurrentGearMaybe();
}

uking::act::Gear ActorLinkConstDataAccess::getRideableGear() const {
    auto* actor = getActor();
    if (!actor)
        return uking::act::Gear(0);
    auto* rideable = actor->getRideable();
    if (!rideable)
        return uking::act::Gear(0);
    return rideable->m23();
}

uking::act::AnimalType ActorLinkConstDataAccess::getRiddenAnimalType() const {
    auto* actor = getActor();
    if (!actor)
        return uking::act::AnimalType(1);
    auto* link = actor->getRiderLink();
    if (!link)
        return uking::act::AnimalType(1);
    return link->getRiddenAnimalType();
}

bool ActorLinkConstDataAccess::sub_7100D1463C() const {
    auto* actor = getActor();
    if (!actor)
        return false;
    return actor->m140();
}

bool ActorLinkConstDataAccess::isHeldByActor() const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* state = actor->getHeldState();
    return state && state->getType() == HeldState::Type::Held;
}

f32 ActorLinkConstDataAccess::getCharacterFormRadiusMaybe() const {
    auto* actor = getActor();
    f32 radius;
    if (actor) {
        if (auto* controller = actor->getCharacterController()) {
            radius = 0.0f;
            const bool ok = controller->getFormRadiusMaybe(&radius, controller->getFormIdxMaybe());
            return ok ? radius : -1.0f;
        }
    }
    return -1.0f;
}

bool ActorLinkConstDataAccess::getGravity(sead::Vector3f* gravity) const {
    if (auto* actor = getActor()) {
        act::getGravity(gravity, actor);
        return true;
    }
    *gravity = phys::System::instance()->getGravity();
    return false;
}

bool ActorLinkConstDataAccess::setMtxIfSleeping(const sead::Matrix34f& mtx) const {
    auto* actor = getActor();
    if (!actor || !actor->isSleep())
        return false;
    actor->setMtx(mtx, true, true);
    actor->nullsub_4648();
    return true;
}

// NON_MATCHING: tail call
Chemical* ActorLinkConstDataAccess::getChemical() const {
    auto* actor = getActor();
    return actor ? actor->getChemicalStuff() : nullptr;
}

void ActorLinkConstDataAccess::combineDamageStruct20(Struct20Base* data) const {
    auto* actor = getActor();
    if (!actor)
        return;
    if (auto* damage_mgr = actor->getDamageMgr())
        damage_mgr->combineStruct20(data);
}

void ActorLinkConstDataAccess::sub_7100D15038(Actor* other) const {
    auto* actor = getActor();
    if (actor && isOwnedByFlag20000ObjectMaybe(other))
        actor->sub_71011C9964(other);
}

void ActorLinkConstDataAccess::sub_7100D150E8(Actor* other) const {
    auto* actor = getActor();
    if (actor && isOwnedByFlag20000ObjectMaybe(other))
        actor->sub_71011D7650(other);
}

void ActorLinkConstDataAccess::sub_7100D15198(const sead::Vector3f& a1, const sead::Vector3f& a2,
                                              f32 a3) const {
    auto* actor = getActor();
    if (actor && actor->getRootAi())
        actor->getRootAi()->sub_7100D66B48(a1, a2, a3);
}

void ActorLinkConstDataAccess::set687() const {
    if (auto* actor = getActor())
        actor->set687();
}

bool ActorLinkConstDataAccess::startMagneGrab() const {
    auto* actor = getActor();
    if (!actor || actor->isSleep() || actor->isSleepRequested())
        return false;
    auto* magne = actor->getMagneComponent();
    if (!magne)
        return false;
    magne->startMagneGrab();
    return true;
}

void ActorLinkConstDataAccess::setWarpEffectValueMaybe(f32 value) const {
    if (auto* actor = getActor())
        actor->setWarpEffectValueMaybe(value);
}

void ActorLinkConstDataAccess::increment720() const {
    if (auto* actor = getActor())
        actor->increment720();
}

void ActorLinkConstDataAccess::decrement720() const {
    if (auto* actor = getActor())
        actor->decrement720();
}

void ActorLinkConstDataAccess::set68dTo1() const {
    if (auto* actor = getActor())
        actor->set68d(1);
}

void ActorLinkConstDataAccess::set68dTo2() const {
    if (auto* actor = getActor())
        actor->set68d(2);
}

void ActorLinkConstDataAccess::set68dTo3() const {
    if (auto* actor = getActor())
        actor->set68d(3);
}

void ActorLinkConstDataAccess::set68dTo4() const {
    if (auto* actor = getActor())
        actor->set68d(4);
}

bool ActorLinkConstDataAccess::checkLinkTagActivated(bool a, bool b) {
    auto* proc = mProc;
    if (!proc)
        return false;
    auto* tag = sead::DynamicCast<map::LinkTag>(proc);
    if (!tag)
        return false;
    if (a)
        return tag->isFlag8On();
    return tag->isTriggered(b);
}

bool ActorLinkConstDataAccess::isSignalOn(s32 type) const {
    auto* proc = mProc;
    if (!proc)
        return false;
    if (auto* tag = sead::DynamicCast<map::LinkTag>(proc))
        return tag->isTriggered(type == s32(map::MapLinkDefType::BasicSigOnOnly));
    if (auto* actor = sead::DynamicCast<Actor>(proc))
        return actor->isSignalOn(type);
    return false;
}

void ActorLinkConstDataAccess::sendMessageToLinkedActors(s32 list_idx,
                                                         MessageTransceiverBase* sender,
                                                         u32 link_arrays, u32 directions,
                                                         MessageType type, void* user_data,
                                                         const sead::SafeString* name) const {
    auto* proc = mProc;
    if (!proc)
        return;

    if (auto* tag = sead::DynamicCast<map::LinkTag>(proc)) {
        if (!addProcToMessageListMaybe(tag, list_idx))
            return;
        if (tag->getMapObject() && tag->getMapObject()->getLinkData()) {
            tag->getMapObject()->getLinkData()->sendMessageToLinkedActors(
                list_idx, sender, link_arrays, directions, type, user_data, name);
        }
        return;
    }

    if (auto* actor = sead::DynamicCast<Actor>(proc)) {
        actor->sendMessageToLinkedActors(list_idx, sender, link_arrays, directions, type, user_data,
                                         name);
    }
}

void ActorLinkConstDataAccess::triggerLink() const {
    auto* proc = mProc;
    if (!proc)
        return;
    if (auto* tag = sead::DynamicCast<map::LinkTag>(proc))
        tag->trigger();
    else if (auto* actor = sead::DynamicCast<Actor>(proc))
        actor->m107();
}

bool ActorLinkConstDataAccess::setConstraintBodyB(phys::Constraint* constraint) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* body = actor->getPhysicsMainBody();
    if (!body)
        return false;
    constraint->setBodyB(body);
    return true;
}

s32 ActorLinkConstDataAccess::getEquipStandSlot() const {
    auto* actor = getActor();
    const s32* value;
    if (actor && actor->getRootAi() &&
        actor->getRootAi()->getMapUnitParam(&value, "EquipStandSlot")) {
        return *value;
    }
    return -1;
}

s32 ActorLinkConstDataAccess::getArmorDyeColor() const {
    auto* actor = getActor();
    const s32* value;
    if (actor && actor->getRootAi() &&
        actor->getRootAi()->getMapUnitParam(&value, "ArmorDyeColor")) {
        return *value;
    }
    return -1;
}

s32 ActorLinkConstDataAccess::getShopSellType() const {
    auto* actor = getActor();
    const s32* value;
    if (actor && actor->getRootAi() &&
        actor->getRootAi()->getMapUnitParam(&value, "ShopSellType")) {
        return *value;
    }
    return -2;
}

const sead::SafeString&
ActorLinkConstDataAccess::getRandomDrop(const sead::SafeString& table) const {
    auto* actor = getActor();
    if (!actor || !actor->getParam()->getRes().mDropTable)
        return sead::SafeString::cEmptyString;
    return actor->getParam()->getRes().mDropTable->getRandomDropFromTable(table);
}

f32 ActorLinkConstDataAccess::getAttackTargetOffsetBack() const {
    auto* actor = getActor();
    if (!actor || !actor->getParam()->getRes().mModelList)
        return 0.0f;
    return actor->getParam()->getRes().mModelList->getAttention().mAttackTargetOffsetBack.ref();
}

bool ActorLinkConstDataAccess::deleteWithDieInfo(uking::act::DieInfo::Type type) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    if (auto* info = actor->getDieInfo())
        info->mType = type;
    return actor->deleteEx(Actor::DeleteType::_4, BaseProc::DeleteReason::_0);
}

bool ActorLinkConstDataAccess::hasSpecialJobTypeOverride(s32 type) const {
    auto* actor = getActor();
    return actor && actor->getSpecialJobTypesMaskOverride().isOnBit(type);
}

bool ActorLinkConstDataAccess::isFadeOutDeleting() const {
    auto* actor = getActor();
    return actor && actor->isFadeOutDeleting();
}

bool ActorLinkConstDataAccess::getAabb(sead::Vector3f* min, sead::Vector3f* max) const {
    auto* actor = getActor();
    if (!actor || !actor->getModel())
        return false;
    if (min)
        *min = actor->getAabb().getMin();
    if (max)
        *max = actor->getAabb().getMax();
    return true;
}

bool ActorLinkConstDataAccess::sub_7100D0FFDC(s32 idx) const {
    auto* actor = getActor();
    if (!actor)
        return false;
    auto* chemical = getChemicalByIdx(actor, idx);
    return chemical && chemical->getFlagsC().isOnBit(27);
}

bool isStruckByLightning(const ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    return actor->isStruckByLightning();
}

}  // namespace ksys::act
