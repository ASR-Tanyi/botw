#include "Game/Actor/Action/actionThrowASController.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

void ThrowASController::enter(ksys::act::ai::InlineParamPack* params) {
    if (auto* actor =
            sead::DynamicCast<ksys::act::Actor>(mAction->getActor()->getConnectedCalcChild())) {
        ai::setCarriedStateThrowMaybe(actor);
    }
}

static f32 getRandomOffset(f32 max) {
    const f32 sign = s32(sead::GlobalRandom::instance()->getU32() & 2) - 1;
    return sign * (max * sead::GlobalRandom::instance()->getF32());
}

// NON_MATCHING: the original loads the target position only once
void ThrowASController::calc() {
    if (!mAction->getActor()->getASList()->checkEvent(
            0x47, nullptr, 0, 0, &ksys::as::ASPlayer::checkTriggerEvent, true)) {
        return;
    }

    auto* child = sead::DynamicCast<ksys::act::Actor>(mAction->getActor()->getConnectedCalcChild());
    if (!child)
        return;

    sead::Vector3f target_pos = *mTargetPos_d;
    auto* target = ai::getEnemyTargetLink(mAction->getActor());
    if (target && target->hasProc())
        target_pos.y = ai::getEnemyTargetField454(mAction->getActor()).y;

    target_pos.x += getRandomOffset(mBlurMax_s->x);
    target_pos.y += getRandomOffset(mBlurMax_s->y);
    target_pos.z += getRandomOffset(mBlurMax_s->z);
    ai::setCarriedStateThrownAtTargetMaybe(child, target_pos, *mShootAng_s, *mShootSpd_s);
}

void ThrowASController::leave() {}

void ThrowASController::loadParams() {
    getStaticParam(&mShootSpd_s, "ShootSpd");
    getStaticParam(&mShootAng_s, "ShootAng");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mBlurMax_s, "BlurMax");
}

}  // namespace uking::action
