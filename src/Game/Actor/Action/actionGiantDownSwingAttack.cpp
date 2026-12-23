#include "Game/Actor/Action/actionGiantDownSwingAttack.h"

#include "Game/Actor/Action/actionWeaponRequest.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

GiantDownSwingAttack::GiantDownSwingAttack(const InitArg& arg) : AttackWithAS(arg) {}

GiantDownSwingAttack::~GiantDownSwingAttack() = default;

bool GiantDownSwingAttack::init_(sead::Heap* heap) {
    return AttackWithAS::init_(heap);
}

void GiantDownSwingAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    AttackWithAS::enter_(params);
}

void GiantDownSwingAttack::leave_() {
    AttackWithAS::leave_();
}

void GiantDownSwingAttack::loadParams_() {
    AttackWithAS::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

void GiantDownSwingAttack::calc_() {
    AttackWithAS::calc_();
}

void GiantDownSwingAttack::onAttackEventStart(ksys::as::ASEventInfo* info) {
    ai::attackWithDirTypeString(mActor, *mWeaponIdx_s, 0xc, 1.0f, &info->value, 1.0f, nullptr, 1, 1,
                                0, 1);
}

void GiantDownSwingAttack::onAttackEventEnd() {
    requestWeaponAttackEnd(mActor, *mWeaponIdx_s);
}

}  // namespace uking::action
