#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actMagneComponent.h"
#include "Game/Actor/actRideInfo.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemy.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorseTargetedInfo.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLiftable.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSystem.h"

namespace ksys::act {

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

const sead::Matrix34f& ActorLinkConstDataAccess::getActorMtx() {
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
    return actor && (actor->getMainBody() || actor->getCharacterController());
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

}  // namespace ksys::act
