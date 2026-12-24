#include "Game/Actor/AI/aiTargetLastDamagedPos.h"
#include "Game/Actor/actEnemy.h"

namespace uking::ai {

TargetLastDamagedPos::TargetLastDamagedPos(const InitArg& arg) : TargetActorPos(arg) {}

TargetLastDamagedPos::~TargetLastDamagedPos() = default;

bool TargetLastDamagedPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetLastDamagedPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetLastDamagedPos::calc_() {
    TargetActorPos::calc_();
}

void TargetLastDamagedPos::leave_() {
    TargetActorPos::leave_();
}

void TargetLastDamagedPos::getTargetPos(sead::Vector3f* pos) {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->getLastAttackInfo().mtx.getTranslation(*pos);
    else
        pos->set(0, 0, 0);
}

void TargetLastDamagedPos::loadParams_() {
    TargetActorPos::loadParams_();
}

}  // namespace uking::ai
