#include "Game/Actor/Action/actionLastBossChemicalPillarAttack.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

LastBossChemicalPillarAttack::LastBossChemicalPillarAttack(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

LastBossChemicalPillarAttack::~LastBossChemicalPillarAttack() = default;

bool LastBossChemicalPillarAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LastBossChemicalPillarAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    _40 = 0;
    mCreateTimer.reset(*mCreateInterval_s);
    playAS("Chemical_Attack", true, 0, 0, -1.0f);
    _4c = false;
    _4e = false;
    _48 = -1;
    mEndTimerMaybe.reset(300.0f);
}

void LastBossChemicalPillarAttack::leave_() {
    ksys::act::ai::Action::leave_();
}

void LastBossChemicalPillarAttack::loadParams_() {
    getStaticParam(&mPillarNum_s, "PillarNum");
    getStaticParam(&mAttackEndWait_s, "AttackEndWait");
    getStaticParam(&mCreateInterval_s, "CreateInterval");
    getStaticParam(&mPillarYOffset_s, "PillarYOffset");
}

void LastBossChemicalPillarAttack::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
