#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

namespace ksys::act {
class Actor;
class DamageCallback;
}  // namespace ksys::act

namespace uking::ai {

void callDeleteAndCreateDropAndEmit(ksys::act::Actor* actor, s32 emit_type);
void stopThrownPhysics(ksys::act::Actor* actor);

void setBoneControlLookAtPos(ksys::act::Actor* actor, const sead::Vector3f& pos);
void setBoneControlLookAtPosWithOffset(ksys::act::Actor* actor, const sead::Vector3f& pos);
void setBoneControlNeckOnlyLookAtPosWithOffsetMaybe(ksys::act::Actor* actor,
                                                    const sead::Vector3f& pos);
void clearBoneControlLookAt(ksys::act::Actor* actor);
void clearBoneControlLookAtPosFlag10Maybe(ksys::act::Actor* actor);
void clearBoneControlNeckOnlyLookAtMaybe(ksys::act::Actor* actor);
void clearBoneControlLookAnglesMaybe(ksys::act::Actor* actor);
void resumeActorBoneControl(ksys::act::Actor* actor);

void drawWeapon(ksys::act::Actor* actor, s32 weapon_idx);
void deleteActorAndDropForGetMaybe(ksys::act::Actor* actor);

void emitNoise(ksys::act::Actor* actor, f32 level, s32 type, bool is_shock);

/// @return false if the actor cannot be damaged.
bool addDamageCallback(ksys::act::Actor* actor, s32 event_id,
                       ksys::act::DamageCallback* callback);
bool removeDamageCallback(ksys::act::Actor* actor, ksys::act::DamageCallback* callback);

}  // namespace uking::ai
