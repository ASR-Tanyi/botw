#include "Game/Actor/AI/aiEnemyPermitAttackSelect.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/actEnemy.h"

namespace uking::ai {

EnemyPermitAttackSelect::EnemyPermitAttackSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyPermitAttackSelect::~EnemyPermitAttackSelect() = default;

bool EnemyPermitAttackSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: isAttackPermitted: the timer check is not merged with the check for
// mIsIgnoreEnemyMgr_s
void EnemyPermitAttackSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isAttackPermitted())
        changeChild("攻撃許可", params);
    else
        changeChild("攻撃禁止", params);
}

void EnemyPermitAttackSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool EnemyPermitAttackSelect::isAttackPermitted() const {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (enemy) {
        const f32 interval = enemy->getAttackIntervalMaybe();
        if (*mIsIgnoreEnemyMgr_s || interval > sead::Mathf::epsilon())
            return *mIsIgnoreEnemyMgr_s && interval <= sead::Mathf::epsilon();
    }
    return act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().isAttackPermitted(mActor);
}

// NON_MATCHING: isAttackPermitted: the timer check is not merged with the check for
// mIsIgnoreEnemyMgr_s
void EnemyPermitAttackSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;

    if (isAttackPermitted()) {
        if (!isCurrentChild("攻撃許可"))
            changeChild("攻撃許可");
    } else {
        if (!isCurrentChild("攻撃禁止"))
            changeChild("攻撃禁止");
    }
}

void EnemyPermitAttackSelect::loadParams_() {
    getStaticParam(&mIsIgnoreEnemyMgr_s, "IsIgnoreEnemyMgr");
}

}  // namespace uking::ai
