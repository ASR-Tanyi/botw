#pragma once

#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actWeapon.h"

namespace uking::action {

/// Makes an equipped weapon perform an action that does not need any other parameters.
inline void requestWeaponAction(ksys::act::Actor* actor, s32 weapon_idx, s32 type) {
    act::WeaponActionRequest request;
    request.type = type;
    ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

/// Makes an actor get an equipped weapon ready (e.g. nock an arrow).
inline void requestWeaponPrepare(ksys::act::Actor* actor, s32 weapon_idx, void* a3 = nullptr) {
    act::WeaponActionRequest request;
    request.type = 2;
    request._40 = a3;
    ai::requestEquippedWeaponAction(actor, weapon_idx, request);
}

/// Makes an equipped weapon stop attacking.
inline void requestWeaponAttackEnd(ksys::act::Actor* actor, s32 weapon_idx) {
    act::WeaponAttackRequest request;
    request.type = 1;
    ai::setEquippedWeaponAttackRequest(actor, weapon_idx, request);
}

}  // namespace uking::action
