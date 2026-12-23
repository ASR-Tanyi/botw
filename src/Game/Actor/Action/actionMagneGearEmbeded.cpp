#include "Game/Actor/Action/actionMagneGearEmbeded.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"

namespace uking::action {

MagneGearEmbeded::MagneGearEmbeded(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MagneGearEmbeded::~MagneGearEmbeded() {
    if (mHingeConstraint) {
        ksys::phys::Constraint::destroy(mHingeConstraint);
        mHingeConstraint = nullptr;
    }
    if (mEmbedConstraint1) {
        ksys::phys::Constraint::destroy(mEmbedConstraint1);
        mEmbedConstraint1 = nullptr;
    }
    if (mEmbedConstraint2) {
        ksys::phys::Constraint::destroy(mEmbedConstraint2);
        mEmbedConstraint2 = nullptr;
    }
    if (mEmbedConstraint3) {
        ksys::phys::Constraint::destroy(mEmbedConstraint3);
        mEmbedConstraint3 = nullptr;
    }
    if (mEmbedConstraint4) {
        ksys::phys::Constraint::destroy(mEmbedConstraint4);
        mEmbedConstraint4 = nullptr;
    }
    if (mRollSoundHandle) {
        delete mRollSoundHandle;
        mRollSoundHandle = nullptr;
    }
}

bool MagneGearEmbeded::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MagneGearEmbeded::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void MagneGearEmbeded::leave_() {
    ksys::act::ai::Action::leave_();
}

void MagneGearEmbeded::loadParams_() {}

void MagneGearEmbeded::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
