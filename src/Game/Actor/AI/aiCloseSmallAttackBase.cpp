#include "Game/Actor/AI/aiCloseSmallAttackBase.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::ai {

CloseSmallAttackBase::CloseSmallAttackBase(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void CloseSmallAttackBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void CloseSmallAttackBase::leave_() {
    removeDamageCallback(mActor, &_58);
}

bool CloseSmallAttackBase::isChangeable() const {
    return isFinished() || isFailed();
}

void CloseSmallAttackBase::loadParams_() {
    getStaticParam(&mCloseRadius_s, "CloseRadius");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsIgnoreSmallHit_s, "IsIgnoreSmallHit");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
