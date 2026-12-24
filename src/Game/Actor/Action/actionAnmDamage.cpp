#include "Game/Actor/Action/actionAnmDamage.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

AnmDamage::AnmDamage(const InitArg& arg) : SmallDamageBase(arg) {}

AnmDamage::~AnmDamage() = default;

bool AnmDamage::init_(sead::Heap* heap) {
    return SmallDamageBase::init_(heap);
}

void AnmDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    SmallDamageBase::enter_(params);
    playAS(mAS_s.cstr(), false, 0, 0, -1.0f);
}

void AnmDamage::leave_() {
    SmallDamageBase::leave_();
}

void AnmDamage::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
    getStaticParam(&mAS_s, "AS");
}

void AnmDamage::calc_() {
    SmallDamageBase::calc_();
}

bool AnmDamage::isChangeable() const {
    ksys::as::ASEventInfo info;
    return ai::checkASHoldEventActive(mActor, 2, &info, 0, 0);
}

}  // namespace uking::action
