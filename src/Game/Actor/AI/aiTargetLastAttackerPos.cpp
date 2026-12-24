#include "Game/Actor/AI/aiTargetLastAttackerPos.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

TargetLastAttackerPos::TargetLastAttackerPos(const InitArg& arg) : TargetActorPos(arg) {}

TargetLastAttackerPos::~TargetLastAttackerPos() = default;

bool TargetLastAttackerPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetLastAttackerPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetLastAttackerPos::calc_() {
    TargetActorPos::calc_();
}

void TargetLastAttackerPos::leave_() {
    TargetActorPos::leave_();
}

void TargetLastAttackerPos::getTargetPos(sead::Vector3f* pos) {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy) {
        pos->set(0, 0, 0);
        return;
    }

    auto& info = enemy->getLastAttackInfo();
    if (info.attacker.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&info.attacker, &accessor);
        accessor.getActorMtx().getTranslation(*pos);
    } else {
        info.mtx.getTranslation(*pos);
    }
}

void TargetLastAttackerPos::loadParams_() {
    TargetActorPos::loadParams_();
}

}  // namespace uking::ai
