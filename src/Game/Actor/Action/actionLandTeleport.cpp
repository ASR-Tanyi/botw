#include "Game/Actor/Action/actionLandTeleport.h"
#include <random/seadGlobalRandom.h>

namespace uking::action {

LandTeleport::LandTeleport(const InitArg& arg) : TeleportBase(arg) {}

LandTeleport::~LandTeleport() = default;

bool LandTeleport::init_(sead::Heap* heap) {
    return TeleportBase::init_(heap);
}

void LandTeleport::enter_(ksys::act::ai::InlineParamPack* params) {
    TeleportBase::enter_(params);
}

void LandTeleport::leave_() {
    TeleportBase::leave_();
}

void LandTeleport::loadParams_() {
    TeleportBase::loadParams_();
    getStaticParam(&mDistXZ_s, "DistXZ");
    getStaticParam(&mDistY_s, "DistY");
    getStaticParam(&mSearchClosestPointRadius_s, "SearchClosestPointRadius");
    getStaticParam(&mIsNormalizeAxisY_s, "IsNormalizeAxisY");
}

void LandTeleport::calc_() {
    TeleportBase::calc_();
}

const sead::Vector3f& LandTeleport::getTeleportPos() const {
    return mTeleportPos;
}

void LandTeleport::calcTeleportOffset() {
    mTeleportOffset = sead::Vector3f::zero;
    const s32 rand = sead::GlobalRandom::instance()->getU32(360);
    const f32 angle = rand / 360.0f * sead::Mathf::pi2();
    mTeleportOffset.x = sead::Mathf::cos(angle) * *mDistXZ_s;
    mTeleportOffset.z = sead::Mathf::sin(angle) * *mDistXZ_s;
    mTeleportOffset.y = 1;
}

}  // namespace uking::action
