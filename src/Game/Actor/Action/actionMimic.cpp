#include "Game/Actor/Action/actionMimic.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

Mimic::Mimic(const InitArg& arg) : StopBase(arg) {}

Mimic::~Mimic() = default;

void Mimic::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);
    *mIsStartResetMimicry_a = false;
    mState = 0;
    playAS(mMimicStartASName_s.cstr(), false, 0, 0, -1.0f);
    mFlags.reset(Flag::Changeable);
}

void Mimic::leave_() {
    if (*mMimicryMaterial_a >= 0)
        ai::applyMimicMaterialToModelAndWeapons(mActor, *mMimicryMaterial_a, 0);
    ai::setChemicalPowerEnabledAndResetVoltage(mActor, true);
    StopBase::leave_();
}

void Mimic::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mMimicTime_s, "MimicTime");
    getStaticParam(&mMimicRate_s, "MimicRate");
    getStaticParam(&mMimicStartASName_s, "MimicStartASName");
    getStaticParam(&mMimicLoopASName_s, "MimicLoopASName");
    getStaticParam(&mMimicEndASName_s, "MimicEndASName");
    getAITreeVariable(&mMimicryMaterial_a, "MimicryMaterial");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
}

void Mimic::calc_() {
    StopBase::calc_();
    updateMimicMaterialBlend();
}

}  // namespace uking::action
