#include "Game/Actor/AI/aiGanonBeastWait.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

GanonBeastWait::GanonBeastWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonBeastWait::~GanonBeastWait() = default;

bool GanonBeastWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GanonBeastWait::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* enemy = static_cast<act::Enemy*>(mActor))
        enemy->resetAttackTimer(1.0f);
    mIsWeakPointAppearMode = *mIsWeakPointAppearMode_a;
    changeChild("待機");
}

void GanonBeastWait::leave_() {
    setBoneControlNeckPosOffset(mActor, {0.0f, 0.0f, 35.0f});
}

// NON_MATCHING: stack
void GanonBeastWait::calc_() {
    auto* child = getCurrentChild();
    if (!_41 && mIsWeakPointAppearMode != *mIsWeakPointAppearMode_a) {
        if (*mIsWeakPointAppearMode_a)
            changeChild("弱点露出");
        else
            changeChild("復帰");
        mIsWeakPointAppearMode = *mIsWeakPointAppearMode_a;
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("レーザー発射") || isCurrentChild("復帰")) {
            if (auto* enemy = static_cast<act::Enemy*>(mActor))
                enemy->resetAttackTimer(1.0f);
        }
        changeChild("待機");
        return;
    }

    if (child->isChangeable() && !isWeakPointAppearMode() && isCurrentChild("待機")) {
        auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
        if (enemy && enemy->getAttackTimer().value <= sead::Mathf::epsilon()) {
            ksys::act::ai::InlineParamPack params;
            params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("レーザー発射", &params);
        }
    }
}

bool GanonBeastWait::isWeakPointAppearMode() {
    return *mIsWeakPointAppearMode_a;
}

void GanonBeastWait::loadParams_() {
    getAITreeVariable(&mIsWeakPointAppearMode_a, "IsWeakPointAppearMode");
}

}  // namespace uking::ai
