#include "Game/Actor/Action/actionTeleport.h"
#include <random/seadGlobalRandom.h>

namespace uking::action {

Teleport::Teleport(const InitArg& arg) : TeleportBase(arg) {}

Teleport::~Teleport() = default;

bool Teleport::init_(sead::Heap* heap) {
    return TeleportBase::init_(heap);
}

void Teleport::enter_(ksys::act::ai::InlineParamPack* params) {
    TeleportBase::enter_(params);
    mTeleportOffset = sead::Vector3f::zero;
    const s32 rand = sead::GlobalRandom::instance()->getU32(360);
    const f32 angle = rand / 360.0f * sead::Mathf::pi2();
    mTeleportOffset.x = sead::Mathf::cos(angle) * *mDistXZ_s;
    mTeleportOffset.z = sead::Mathf::sin(angle) * *mDistXZ_s;
    mTeleportOffset.y = *mDistY_s;
}

void Teleport::updateTeleportPos() {
    mTeleportPos = getTargetPosParam() + mTeleportOffset;
}

const sead::Vector3f& Teleport::getTeleportPos() const {
    return mTeleportPos;
}

void Teleport::leave_() {
    TeleportBase::leave_();
}

void Teleport::loadParams_() {
    TeleportBase::loadParams_();
    getStaticParam(&mDistXZ_s, "DistXZ");
    getStaticParam(&mDistY_s, "DistY");
}

void Teleport::calc_() {
    TeleportBase::calc_();
}

}  // namespace uking::action
