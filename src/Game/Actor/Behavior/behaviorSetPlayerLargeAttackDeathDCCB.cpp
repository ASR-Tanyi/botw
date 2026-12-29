#include "Game/Actor/Behavior/behaviorSetPlayerLargeAttackDeathDCCB.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::behavior {

SetPlayerLargeAttackDeathDCCB::SetPlayerLargeAttackDeathDCCB(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetPlayerLargeAttackDeathDCCB::~SetPlayerLargeAttackDeathDCCB() = default;

bool SetPlayerLargeAttackDeathDCCB::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetPlayerLargeAttackDeathDCCB::enter() {
    SetDamageCallback::enter();
}

void SetPlayerLargeAttackDeathDCCB::calc() {
    SetDamageCallback::calc();
}

void SetPlayerLargeAttackDeathDCCB::leave() {
    SetDamageCallback::leave();
}

void SetPlayerLargeAttackDeathDCCB::loadParams() {
    SetDamageCallback::loadParams();
}

void SetPlayerLargeAttackDeathDCCB::DamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4,
                                                         u32* a5,
                                                         ksys::act::DamageCallbackDataBase* data) {
    if (s32(*a5) < 15)
        return;
    auto* damage_mgr = sead::DynamicCast<act::DamageMgr>(mDamageManager);
    if (!damage_mgr)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(damage_mgr->getAttacker(), &accessor);
    if (act::PlayerBase::isSpinAttackActiveMaybe(accessor)) {
        *a1 = 1;
        *a5 = 30;
    }
}

}  // namespace uking::behavior
