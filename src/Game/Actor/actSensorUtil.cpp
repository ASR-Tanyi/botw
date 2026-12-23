#include "Game/Actor/actSensorUtil.h"
#include "Game/Actor/Damage/actTgtHitFilter.h"
#include "Game/Actor/actActorAtk.h"
#include "Game/Actor/actActorContactCollector.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSensorUserTag.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySetParam.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourcePhysics.h"

namespace uking::act {

namespace {

ActorAtk* getActorAtk(ksys::act::Actor* actor) {
    return sead::DynamicCast<ActorAtk>(actor->getAtk());
}

ActorContactCollector* getActorContactCollector(ksys::act::Actor* actor) {
    return sead::DynamicCast<ActorContactCollector>(actor->getContactCollector());
}

/// Checks whether the actor is touching the actor that created it.
bool isStandingOnParent(ksys::act::Actor* actor, ActorContactCollector* collector) {
    auto& parent = actor->getCreateArgLink();
    return parent.hasProc() && parent == collector->getOnGroundContact(0)->actor_link;
}

}  // namespace

const sead::SafeString& getStr_Atk() {
    return ksys::act::getStr_Atk();
}

const sead::SafeString& getStr_Tgt() {
    return ksys::act::getStr_Tgt();
}

const sead::SafeString& getStr_Body() {
    return ksys::act::getStr_Body();
}

const sead::SafeString& getStr_Chemical() {
    return ksys::act::getStr_Chemical();
}

const sead::SafeString& getStr_EntitySensor() {
    return ksys::act::getStr_EntitySensor();
}

const sead::SafeString& getStr_Secure() {
    return ksys::act::getStr_Secure();
}

const sead::SafeString& getStr_Lod() {
    return ksys::act::getStr_Lod();
}

const sead::SafeString& getStr_GeneralSensor() {
    return ksys::act::getStr_GeneralSensor();
}

const SensorAttackInfo* getSensorAttackInfo(ksys::act::Actor* actor, s32 idx) {
    auto* atk = getActorAtk(actor);
    return atk ? atk->getSensorAttackInfo(idx) : nullptr;
}

bool hasSensorAttackInfo(ksys::act::Actor* actor) {
    auto* atk = getActorAtk(actor);
    return atk ? atk->hasSensorAttackInfo() : false;
}

s32 getNumSensorAttackInfo(ksys::act::Actor* actor) {
    auto* atk = getActorAtk(actor);
    return atk ? atk->getNumSensorAttackInfo() : 0;
}

bool hasSensorAttackOfType(ksys::act::Actor* actor) {
    auto* atk = getActorAtk(actor);
    if (!atk || !atk->hasSensorAttackInfo())
        return false;

    const s32 num = atk->getNumSensorAttackInfo();
    for (s32 i = 0; i < num; ++i) {
        if (atk->getSensorAttackInfo(i)->hasAttackType(0x1f81f))
            return true;
    }
    return false;
}

TgtSensor* getActorTgtSensor(ksys::act::Actor* actor) {
    auto* atk = getActorAtk(actor);
    return atk ? atk->getTgtSensor() : nullptr;
}

const AttackInfo* getAttackInfo(ksys::act::Actor* actor, s32 idx) {
    auto* atk = getActorAtk(actor);
    return atk ? atk->getAttackInfo(idx) : nullptr;
}

bool hasAttackInfo(ksys::act::Actor* actor) {
    auto* atk = getActorAtk(actor);
    return atk ? atk->hasAttackInfo() : false;
}

s32 getNumAttackInfo(ksys::act::Actor* actor) {
    auto* atk = getActorAtk(actor);
    return atk ? atk->getNumAttackInfo() : 0;
}

AtkSensor* getActorAttackSensor(ksys::act::Actor* actor) {
    auto* atk = getActorAtk(actor);
    return atk ? atk->getAtkSensor() : nullptr;
}

void addAttackRigidBodyToWorld(ksys::phys::RigidBody* body, const sead::Matrix34f* mtx) {
    if (!body)
        return;

    if (mtx)
        body->setTransform(*mtx, ksys::phys::PropagateToLinkedMotions{true});
    addRigidBodyToWorldIfNeeded(body);
    if (auto* sensor = sead::DynamicCast<AtkSensor>(body->getUserTag()))
        sensor->startNewAttackMaybe();
}

void addAtkBodyToWorldByName(ksys::act::Actor* actor, const sead::SafeString& name,
                             const sead::Matrix34f* mtx) {
    if (auto* bodies = actor->getRigidBody(ksys::act::getStr_Atk().cstr()))
        addAttackRigidBodyToWorld(bodies->findBodyByHavokName(name), mtx);
}

void addAtkRigidBodiesToWorld(ksys::act::Actor* actor) {
    auto* bodies = actor->getRigidBody(ksys::act::getStr_Atk().cstr());
    if (!bodies)
        return;

    const s32 num = bodies->getRigidBodies().size();
    for (s32 i = 0; i < num; ++i)
        addAttackRigidBodyToWorld(bodies->getRigidBody(i), nullptr);
}

void removeAttackRigidBodyFromWorld(ksys::phys::RigidBody* body) {
    if (body && (body->isAddedToWorld() || body->isAddingBodyToWorld()))
        body->removeFromWorld();
}

void removeAtkBodyFromWorldByName(ksys::act::Actor* actor, const sead::SafeString& name) {
    if (auto* bodies = actor->getRigidBody(ksys::act::getStr_Atk().cstr()))
        removeAttackRigidBodyFromWorld(bodies->findBodyByHavokName(name));
}

void removeAtkRigidBodiesFromWorld(ksys::act::Actor* actor) {
    auto* bodies = actor->getRigidBody(ksys::act::getStr_Atk().cstr());
    if (!bodies)
        return;

    const s32 num = bodies->getRigidBodies().size();
    for (s32 i = 0; i < num; ++i)
        removeAttackRigidBodyFromWorld(bodies->getRigidBody(i));
}

void resetAttackRigidBodyContactLayer(ksys::phys::RigidBody* body, ksys::act::Actor* other_actor,
                                      ksys::phys::SystemGroupHandler* handler) {
    if (!body)
        return;
    auto* sensor = sead::DynamicCast<AtkSensor>(body->getUserTag());
    if (!sensor)
        return;

    if (auto* actor = sensor->getActor(nullptr, other_actor)) {
        const s32 set_idx = actor->getPhysics()->findRigidBodySetIdx(ksys::act::getStr_Atk());
        auto* bodies = actor->getPhysics()->getRigidBodySet(set_idx);
        const s32 body_idx = bodies->findBodyIndexByHavokName(body->getHkBodyName());
        auto& set_param =
            actor->getParam()->getRes().mPhysics->getParamSet().getRigidBodySet(set_idx);
        auto& param = set_param.rigid_bodies[body_idx];
        body->setContactLayerAndGroundHitAndHandler(param.getContactLayer(), param.getGroundHit(),
                                                    handler);
    }
    sensor->startNewAttackMaybe();
}

void enableAtkSensorBodyByName(ksys::act::Actor* actor, const sead::SafeString& name,
                               ksys::phys::SystemGroupHandler* handler) {
    auto* physics = actor->getPhysics();
    if (!physics)
        return;
    auto* bodies = physics->findRigidBodySet(ksys::act::getStr_Atk().cstr());
    if (!bodies)
        return;
    auto* body = bodies->findBodyByHavokName(name);
    if (!body)
        return;
    auto* sensor = sead::DynamicCast<AtkSensor>(body->getUserTag());
    if (!sensor)
        return;

    physics->resetBodyFromParam(body);
    body->setSystemGroupHandler(handler);
    sensor->startNewAttackMaybe();
}

void enableAtkSensorBodiesWithGroupHandler(ksys::act::Actor* actor,
                                           ksys::phys::SystemGroupHandler* handler) {
    auto* physics = actor->getPhysics();
    if (!physics)
        return;
    auto* bodies = physics->findRigidBodySet(ksys::act::getStr_Atk().cstr());
    if (!bodies || bodies->getRigidBodies().size() < 1)
        return;
    auto* sensor = sead::DynamicCast<AtkSensor>(bodies->getRigidBody(0)->getUserTag());
    if (!sensor)
        return;

    sensor->startNewAttackMaybe();
    physics->resetBodySetFromParam(bodies);
    bodies->setSystemGroupHandler(handler);
}

void setBodyContactLayerSensorNoHit(ksys::phys::RigidBody* body,
                                    ksys::phys::SystemGroupHandler* handler) {
    if (body)
        body->setContactLayerAndHandler(ksys::phys::ContactLayer::SensorNoHit, handler);
}

void setAtkBodyNoHitByName(ksys::act::Actor* actor, const sead::SafeString& name,
                           ksys::phys::SystemGroupHandler* handler) {
    if (auto* bodies = actor->getRigidBody(ksys::act::getStr_Atk().cstr()))
        setBodyContactLayerSensorNoHit(bodies->findBodyByHavokName(name), handler);
}

void setAtkBodiesNoHit(ksys::act::Actor* actor, ksys::phys::SystemGroupHandler* handler) {
    auto* bodies = actor->getRigidBody(ksys::act::getStr_Atk().cstr());
    if (!bodies)
        return;

    const s32 num = bodies->getRigidBodies().size();
    for (s32 i = 0; i < num; ++i)
        setBodyContactLayerSensorNoHit(bodies->getRigidBody(i), handler);
}

void activateAtkSensorBodyByName(ksys::act::Actor* actor, const sead::SafeString& name) {
    if (!actor)
        return;
    auto* body = actor->findPhysicsBody(ksys::act::getStr_Atk().cstr(), name.cstr());
    if (!body)
        return;
    if (auto* sensor = sead::DynamicCast<AtkSensor>(body->getUserTag()))
        sensor->startNewAttackMaybe();
}

void addRigidBodyToWorldIfNeeded(ksys::phys::RigidBody* body) {
    if (body && (!body->isAddedToWorld() || body->isRemovingBodyFromWorld()))
        body->addToWorld();
}

void addTgtBodyToWorldByName(ksys::act::Actor* actor, const sead::SafeString& name) {
    if (auto* bodies = actor->getRigidBody(ksys::act::getStr_Tgt().cstr()))
        addRigidBodyToWorldIfNeeded(bodies->findBodyByHavokName(name));
}

void addTgtRigidBodiesToWorld(ksys::act::Actor* actor) {
    auto* bodies = actor->getRigidBody(ksys::act::getStr_Tgt().cstr());
    if (!bodies)
        return;

    const s32 num = bodies->getRigidBodies().size();
    for (s32 i = 0; i < num; ++i)
        addRigidBodyToWorldIfNeeded(bodies->getRigidBody(i));
}

void removeRigidBodyFromWorldIfNeeded(ksys::phys::RigidBody* body) {
    if (body && (body->isAddedToWorld() || body->isAddingBodyToWorld()))
        body->removeFromWorld();
}

void removeTgtBodyFromWorldByName(ksys::act::Actor* actor, const sead::SafeString& name) {
    if (auto* bodies = actor->getRigidBody(ksys::act::getStr_Tgt().cstr()))
        removeRigidBodyFromWorldIfNeeded(bodies->findBodyByHavokName(name));
}

void removeTgtRigidBodiesFromWorld(ksys::act::Actor* actor) {
    auto* bodies = actor->getRigidBody(ksys::act::getStr_Tgt().cstr());
    if (!bodies)
        return;

    const s32 num = bodies->getRigidBodies().size();
    for (s32 i = 0; i < num; ++i)
        removeRigidBodyFromWorldIfNeeded(bodies->getRigidBody(i));
}

void resetActorRigidBodyFromParam(ksys::act::Actor* actor, ksys::phys::RigidBody* body) {
    if (auto* physics = actor->getPhysics())
        physics->resetBodyFromParam(body);
}

void resetTgtBodyFromParamByName(ksys::act::Actor* actor, const sead::SafeString& name) {
    auto* physics = actor->getPhysics();
    if (!physics)
        return;
    auto* bodies = physics->findRigidBodySet(ksys::act::getStr_Tgt().cstr());
    if (!bodies)
        return;
    if (auto* body = bodies->findBodyByHavokName(name))
        physics->resetBodyFromParam(body);
}

void restoreTgtBodyContactLayer(ksys::act::Actor* actor) {
    auto* physics = actor->getPhysics();
    if (!physics)
        return;
    auto* bodies = physics->findRigidBodySet(ksys::act::getStr_Tgt().cstr());
    if (!bodies)
        return;
    auto* atk = getActorAtk(actor);
    if (!atk || !atk->getTgtSensor())
        return;

    atk->getTgtSensor()->reset38();
    physics->resetBodySetFromParam(bodies);
}

void setRigidBodySensorQueryOnly(ksys::phys::RigidBody* body) {
    if (body)
        body->setContactLayer(ksys::phys::ContactLayer::SensorQueryOnly);
}

void setTgtRigidBodyQueryOnlyByName(ksys::act::Actor* actor, const sead::SafeString& name) {
    if (auto* bodies = actor->getRigidBody(ksys::act::getStr_Tgt().cstr()))
        setRigidBodySensorQueryOnly(bodies->findBodyByHavokName(name));
}

void setTgtBodyContactLayerSensorQueryOnly(ksys::act::Actor* actor) {
    auto* bodies = actor->getRigidBody(ksys::act::getStr_Tgt().cstr());
    if (!bodies)
        return;
    if (!getActorAtk(actor))
        return;

    const s32 num = bodies->getRigidBodies().size();
    for (s32 i = 0; i < num; ++i)
        setRigidBodySensorQueryOnly(bodies->getRigidBody(i));
}

AttackDirType parseAttackDirType(const sead::SafeString* name) {
    if (!name || name->isEmpty())
        return AttackDirType::Invalid;

    if (*name == "ShakeOff")
        return AttackDirType::ShakeOff;
    if (*name == "Stab")
        return AttackDirType::Stab;
    if (*name == "Toss")
        return AttackDirType::Toss;
    if (*name == "Clap")
        return AttackDirType::Clap;
    if (*name == "Rush")
        return AttackDirType::Rush;
    if (*name == "Upper")
        return AttackDirType::Upper;
    if (*name == "Lower")
        return AttackDirType::Lower;
    if (*name == "Left")
        return AttackDirType::Left;
    if (*name == "Right")
        return AttackDirType::Right;
    if (*name == "Dive")
        return AttackDirType::Dive;
    return AttackDirType::Invalid;
}

void copyActorAtkAttackInfos(ksys::act::Actor* actor, ksys::act::Actor* source) {
    auto* source_atk = getActorAtk(source);
    auto* atk = getActorAtk(actor);
    if (source_atk && atk)
        atk->copyAttackInfosFrom(*source_atk);
}

bool actorHasContactCollector(ksys::act::Actor* actor) {
    return actor && actor->getContactCollector();
}

BodyHit* getBodyHit(ksys::act::Actor* actor, s32 idx) {
    auto* collector = getActorContactCollector(actor);
    return collector ? collector->getBodyHit(idx) : nullptr;
}

bool hasBodyHitsForActor(ksys::act::Actor* actor, bool ignore_parent) {
    auto* collector = getActorContactCollector(actor);
    if (!collector)
        return false;
    if (ignore_parent && isStandingOnParent(actor, collector))
        return false;
    return collector->hasBodyHits();
}

s32 getNumBodyHitsForActor(ksys::act::Actor* actor) {
    auto* collector = getActorContactCollector(actor);
    return collector ? collector->getNumBodyHits() : 0;
}

bool hasBodyHitCollisionForActor(ksys::act::Actor* actor) {
    auto* collector = getActorContactCollector(actor);
    return collector ? collector->hasBodyHitCollision() : false;
}

void addTgtHitFilter(ksys::act::Actor* actor, TgtHitFilter* filter) {
    if (auto* atk = getActorAtk(actor))
        atk->addTgtHitFilter(filter);
}

void removeTgtHitFilter(ksys::act::Actor* actor, TgtHitFilter* filter) {
    if (auto* atk = getActorAtk(actor))
        atk->removeTgtHitFilter(filter);
}

void setAtIgnoreObstacle(ksys::act::Actor* actor, bool ignore) {
    if (auto* atk = getActorAtk(actor))
        atk->setAtIgnoreObstacle(ignore);
}

void setTgIgnoreObstacle(ksys::act::Actor* actor, bool ignore) {
    if (auto* atk = getActorAtk(actor))
        atk->setTgIgnoreObstacle(ignore);
}

bool hasSteepContact(ksys::act::Actor* actor, bool ignore_parent) {
    auto* collector = getActorContactCollector(actor);
    if (!collector)
        return false;
    if (ignore_parent && isStandingOnParent(actor, collector))
        return false;
    return collector->hasSteepContacts();
}

GroundContact* getSteepContact(ksys::act::Actor* actor, s32 idx) {
    auto* collector = getActorContactCollector(actor);
    return collector ? collector->getSteepContact(idx) : nullptr;
}

s32 getNumSteepContactsForActor(ksys::act::Actor* actor) {
    auto* collector = getActorContactCollector(actor);
    return collector ? collector->getNumSteepContacts() : 0;
}

bool isBgGroundHit(ksys::act::Actor* actor, bool ignore_parent) {
    auto* collector = getActorContactCollector(actor);
    if (!collector)
        return false;
    if (ignore_parent && isStandingOnParent(actor, collector))
        return false;
    return collector->hasOnGroundContacts();
}

GroundContact* getOnGroundContactForActor(ksys::act::Actor* actor, s32 idx) {
    auto* collector = getActorContactCollector(actor);
    return collector ? collector->getOnGroundContact(idx) : nullptr;
}

s32 getNumOnGroundContactsForActor(ksys::act::Actor* actor) {
    auto* collector = getActorContactCollector(actor);
    return collector ? collector->getNumOnGroundContacts() : 0;
}

}  // namespace uking::act
