#include "Game/Actor/Action/actionForkDrawWeapon.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

ForkDrawWeapon::ForkDrawWeapon(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkDrawWeapon::~ForkDrawWeapon() = default;

bool ForkDrawWeapon::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkDrawWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkDrawWeapon::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkDrawWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
}

void ForkDrawWeapon::calc_() {
    if (ai::checkASTriggerEvent(mActor, 0x53, nullptr, *mTargetBone_s, *mSeqBank_s))
        ai::drawWeapon(mActor, *mWeaponIdx_s);
}

}  // namespace uking::action
