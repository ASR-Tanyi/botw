#include "Game/Actor/AI/aiTargetLastAttackedPos.h"
#include "Game/Actor/actEnemy.h"

namespace uking::ai {

TargetLastAttackedPos::TargetLastAttackedPos(const InitArg& arg) : TargetActorPos(arg) {}

TargetLastAttackedPos::~TargetLastAttackedPos() = default;

bool TargetLastAttackedPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetLastAttackedPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetLastAttackedPos::calc_() {
    TargetActorPos::calc_();
}

void TargetLastAttackedPos::leave_() {
    TargetActorPos::leave_();
}

// NON_MATCHING: the positions are kept in general purpose registers in the original
void TargetLastAttackedPos::getTargetPos(sead::Vector3f* pos) {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy) {
        pos->set(0, 0, 0);
        return;
    }

    const auto& info = enemy->getLastAttackInfo();
    if (!info.is_arrow) {
        info.mtx.getTranslation(*pos);
        return;
    }

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    if (info.velocity.x != 0.0f || info.velocity.z != 0.0f) {
        *pos = actor_pos - info.velocity * 2.0f;
        return;
    }

    sead::Vector3f dir = info.mtx.getBase(2);
    dir.normalize();
    if (dir.x != 0.0f || dir.z != 0.0f)
        *pos = actor_pos - dir * 5.0f;
    else
        pos->setMul(mActor->getMtx(), {0.0f, 0.0f, 5.0f});
}

void TargetLastAttackedPos::loadParams_() {
    TargetActorPos::loadParams_();
}

}  // namespace uking::ai
