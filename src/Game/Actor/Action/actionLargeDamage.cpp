#include "Game/Actor/Action/actionLargeDamage.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

LargeDamage::LargeDamage(const InitArg& arg) : ActionEx(arg) {}

LargeDamage::~LargeDamage() = default;

void LargeDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS("LargeDamage", false, 0, 0, -1.0f);
    auto* damage_mgr = act::getDamageManager(mActor);
    ai::getDamageImpactDirOrBackwardMaybe(&mImpactDir, mActor, damage_mgr);
    if (auto* controller = mActor->getCharacterController())
        controller->sub_7100F5EF08(true);
    _34.value = _34.prev_value = 0.5f;
    mState = 0;
    mTimer.reset(*mActionTime_s);
}

void LargeDamage::leave_() {
    ActionEx::leave_();
}

void LargeDamage::loadParams_() {
    getStaticParam(&mActionTime_s, "ActionTime");
}

void LargeDamage::calc_() {
    ActionEx::calc_();
}

bool LargeDamage::isChangeable() const {
    return mState == 1;
}

}  // namespace uking::action
