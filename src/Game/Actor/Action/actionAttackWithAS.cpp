#include "Game/Actor/Action/actionAttackWithAS.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

AttackWithAS::AttackWithAS(const InitArg& arg) : TurnGiantAttack(arg) {}

AttackWithAS::~AttackWithAS() = default;

bool AttackWithAS::init_(sead::Heap* heap) {
    return TurnGiantAttack::init_(heap);
}

void AttackWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    TurnGiantAttack::enter_(params);
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
}

void AttackWithAS::leave_() {
    TurnGiantAttack::leave_();
}

void AttackWithAS::loadParams_() {
    TurnGiantAttack::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void AttackWithAS::calc_() {
    TurnGiantAttack::calc_();

    ksys::as::ASEventInfo info;
    if (ai::checkASAttackEventStart(mActor, &info, 0, 0))
        onAttackEventStart(&info);
    if (ai::checkASAttackEventEnd(mActor, nullptr, 0, 0))
        onAttackEventEnd();
    if (isFinishedAS(0, 0))
        setFinished();
}

void AttackWithAS::onAttackEventStart(ksys::as::ASEventInfo* info) {}

void AttackWithAS::onAttackEventEnd() {}

}  // namespace uking::action
