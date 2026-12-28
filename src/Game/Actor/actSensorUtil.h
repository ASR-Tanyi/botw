#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

namespace ksys::act {
class Actor;
}

namespace ksys::phys {
class RigidBody;
class SystemGroupHandler;
}  // namespace ksys::phys

namespace uking::act {

class AtkSensor;
struct AttackInfo;
struct BodyHit;
struct GroundContact;
struct SensorAttackInfo;
class TgtSensor;

// See the ksys::act versions of these functions.
const sead::SafeString& getStr_Atk();
const sead::SafeString& getStr_Tgt();
const sead::SafeString& getStr_Body();
const sead::SafeString& getStr_Chemical();
const sead::SafeString& getStr_EntitySensor();
const sead::SafeString& getStr_Secure();
const sead::SafeString& getStr_Lod();
const sead::SafeString& getStr_GeneralSensor();

// Hits. The "sensor attack" functions are about attacks that have hit the actor, and the "attack"
// functions are about things that were hit by the attack of the actor.
SensorAttackInfo* getSensorAttackInfo(ksys::act::Actor* actor, s32 idx);
bool hasSensorAttackInfo(ksys::act::Actor* actor);
s32 getNumSensorAttackInfo(ksys::act::Actor* actor);
bool hasSensorAttackOfType(ksys::act::Actor* actor);
TgtSensor* getActorTgtSensor(ksys::act::Actor* actor);
AttackInfo* getAttackInfo(ksys::act::Actor* actor, s32 idx);
s32 getNumAttackInfo(ksys::act::Actor* actor);
AtkSensor* getActorAttackSensor(ksys::act::Actor* actor);

// 0x00000071007390b8
void setAttackSensorTargetMaskFFFD(AtkSensor* sensor);
// 0x0000007100739108
void setAttackSensorTargetMaskFFFF(AtkSensor* sensor);
// 0x00000071007390c8
void setAttackSensorTargetMask15(AtkSensor* sensor);
// 0x00000071007390d8
void setAttackSensorTargetMask8(AtkSensor* sensor);

// 0x00000071007390e8
void setAttackSensorTargetMask5(AtkSensor* sensor);
// 0x00000071007390f8
void setAttackSensorTargetMask1(AtkSensor* sensor);
// 0x0000007100739118
void setAttackSensorGroup1(TgtSensor* sensor);
// 0x0000007100739128
void setAttackSensorGroup8(TgtSensor* sensor);
// 0x0000007100739138
void setAttackSensorGroup2(TgtSensor* sensor);
// 0x0000007100739148
void setTgtSensorGroup16(TgtSensor* sensor);
// 0x0000007100739158
void setTgtSensorGroup16_0(TgtSensor* sensor);
// 0x0000007100739168
void setAttackSensorGroup4(TgtSensor* sensor);
// 0x00000071007394e8
void addTgtAndChemicalBodiesToWorld(ksys::act::Actor* actor);

// Attack bodies

/// @param mtx Optional
void addAttackRigidBodyToWorld(ksys::phys::RigidBody* body, const sead::Matrix34f* mtx);
void addAtkBodyToWorldByName(ksys::act::Actor* actor, const sead::SafeString& name,
                             const sead::Matrix34f* mtx);
void addAtkRigidBodiesToWorld(ksys::act::Actor* actor);
void removeAttackRigidBodyFromWorld(ksys::phys::RigidBody* body);
void resetAttackRigidBodyContactLayer(ksys::phys::RigidBody* body, ksys::act::Actor* other_actor,
                                      ksys::phys::SystemGroupHandler* handler);
void enableAtkSensorBodyByName(ksys::act::Actor* actor, const sead::SafeString& name,
                               ksys::phys::SystemGroupHandler* handler);
void enableAtkSensorBodiesWithGroupHandler(ksys::act::Actor* actor,
                                           ksys::phys::SystemGroupHandler* handler);
void setBodyContactLayerSensorNoHit(ksys::phys::RigidBody* body,
                                    ksys::phys::SystemGroupHandler* handler);
void setAtkBodyNoHitByName(ksys::act::Actor* actor, const sead::SafeString& name,
                           ksys::phys::SystemGroupHandler* handler);
void setAtkBodiesNoHit(ksys::act::Actor* actor, ksys::phys::SystemGroupHandler* handler);
void activateAtkSensorBodyByName(ksys::act::Actor* actor, const sead::SafeString& name);

// Target bodies

void addRigidBodyToWorldIfNeeded(ksys::phys::RigidBody* body);
void addTgtBodyToWorldByName(ksys::act::Actor* actor, const sead::SafeString& name);
void addTgtRigidBodiesToWorld(ksys::act::Actor* actor);
void removeRigidBodyFromWorldIfNeeded(ksys::phys::RigidBody* body);
void removeTgtBodyFromWorldByName(ksys::act::Actor* actor, const sead::SafeString& name);
void removeTgtRigidBodiesFromWorld(ksys::act::Actor* actor);
void resetActorRigidBodyFromParam(ksys::act::Actor* actor, ksys::phys::RigidBody* body);
void setRigidBodySensorQueryOnly(ksys::phys::RigidBody* body);
void setTgtRigidBodyQueryOnlyByName(ksys::act::Actor* actor, const sead::SafeString& name);
void setTgtBodyContactLayerSensorQueryOnly(ksys::act::Actor* actor);

// Contacts

void copyActorAtkAttackInfos(ksys::act::Actor* actor, ksys::act::Actor* source);
bool actorHasContactCollector(ksys::act::Actor* actor);
BodyHit* getBodyHit(ksys::act::Actor* actor, s32 idx);
/// @param ignore_parent Whether to return false if the actor is on the actor that created it
bool hasBodyHitsForActor(ksys::act::Actor* actor, bool ignore_parent);
s32 getNumBodyHitsForActor(ksys::act::Actor* actor);
bool hasBodyHitCollisionForActor(ksys::act::Actor* actor);
void setAtIgnoreObstacle(ksys::act::Actor* actor, bool ignore);
GroundContact* getSteepContact(ksys::act::Actor* actor, s32 idx);
s32 getNumSteepContactsForActor(ksys::act::Actor* actor);
GroundContact* getOnGroundContactForActor(ksys::act::Actor* actor, s32 idx);
s32 getNumOnGroundContactsForActor(ksys::act::Actor* actor);

}  // namespace uking::act
