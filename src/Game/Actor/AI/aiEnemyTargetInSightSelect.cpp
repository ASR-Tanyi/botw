#include "Game/Actor/AI/aiEnemyTargetInSightSelect.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::ai {

EnemyTargetInSightSelect::EnemyTargetInSightSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyTargetInSightSelect::~EnemyTargetInSightSelect() = default;

void EnemyTargetInSightSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (act::isEnemyFightingMaybe(mActor, false))
        changeChild("見えてる", params);
    else
        changeChild("見えてない", params);
}

void EnemyTargetInSightSelect::calc_() {
    const auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (getCurrentChild()->isFinished())
            setFinished();
        else
            setFailed();
    }
}

void EnemyTargetInSightSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

}  // namespace uking::ai
