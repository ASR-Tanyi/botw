#include "Game/Actor/Behavior/behaviorSetBasicThrownEnemyDCCallback.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::behavior {

SetBasicThrownEnemyDCCallback::SetBasicThrownEnemyDCCallback(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetBasicThrownEnemyDCCallback::~SetBasicThrownEnemyDCCallback() = default;

bool SetBasicThrownEnemyDCCallback::init_(sead::Heap* heap) {
    return true;
}

void SetBasicThrownEnemyDCCallback::enter() {
    uking::ai::addDamageCallback(mActor, 4, &mDefenselessCallback);
    uking::ai::addDamageCallback(mActor, 1, &mDamageCallbackA);
    uking::ai::addDamageCallback(mActor, 3, &mDamageCallbackB);
}

void SetBasicThrownEnemyDCCallback::calc() {}

void SetBasicThrownEnemyDCCallback::leave() {
    uking::ai::removeDamageCallback(mActor, &mDefenselessCallback);
    uking::ai::removeDamageCallback(mActor, &mDamageCallbackA);
    uking::ai::removeDamageCallback(mActor, &mDamageCallbackB);
}

void SetBasicThrownEnemyDCCallback::loadParams() {}

void SetBasicThrownEnemyDCCallback::DamageCallbackA::call(u32* a1, s32* a2, u32* a3, u32* a4,
                                                          u32* a5,
                                                          ksys::act::DamageCallbackDataBase* data) {
    if (*a5 >= 6 && *a5 <= 8)
        *a5 = 22;
    else if (*a5 == 25)
        *a5 = 26;
}

void SetBasicThrownEnemyDCCallback::DamageCallbackB::call(u32* a1, s32* a2, u32* a3, u32* a4,
                                                          u32* a5,
                                                          ksys::act::DamageCallbackDataBase* data) {
    if (*a5 == 25)
        *a5 = 26;
}

}  // namespace uking::behavior
