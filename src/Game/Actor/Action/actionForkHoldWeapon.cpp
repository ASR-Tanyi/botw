#include "Game/Actor/Action/actionForkHoldWeapon.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

ForkHoldWeapon::ForkHoldWeapon(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkHoldWeapon::~ForkHoldWeapon() = default;

bool ForkHoldWeapon::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkHoldWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkHoldWeapon::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkHoldWeapon::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
}

void ForkHoldWeapon::calc_() {
    if (ai::checkASTriggerEvent(mActor, 0x54, nullptr, *mTargetBone_s, *mSeqBank_s))
        ai::requestHoldWeapon(mActor, *mWeaponIdx_s);
}

}  // namespace uking::action
