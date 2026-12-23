#include "KingSystem/ActorSystem/actBoneControlSpine.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::act {

BoneControlSpine::BoneControlSpine(Actor* actor) : mActor(actor) {}

void BoneControlSpine::getNeckBaseOffset(sead::Vector3f* offset) const {
    if (!(mStateFlags & StateFlag_Valid))
        return;

    getNeckBasePos(offset);
    *offset -= mActor->getMtx().getTranslation();
}

void BoneControlSpine::getLookAtPos(sead::Vector3f* pos) const {
    if (!(mStateFlags & StateFlag_Valid))
        return;

    pos->x = mLookAtPos.x;
    pos->y = mLookAtPos.y;
    pos->z = mLookAtPos.z;
}

void BoneControlSpine::setTotalLimitL(const f32& limit) {
    if (mTotalLimitL == 0)
        return;

    const f32 ratio = -limit / mTotalLimitL;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].l_limit = mNodes[i].default_l_limit * ratio;
        mNodes[i].l_correct = mNodes[i].default_l_correct * ratio;
    }
}

void BoneControlSpine::setTotalLimitR(const f32& limit) {
    if (mTotalLimitR == 0)
        return;

    const f32 ratio = limit / mTotalLimitR;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].r_limit = mNodes[i].default_r_limit * ratio;
        mNodes[i].r_correct = mNodes[i].default_r_correct * ratio;
    }
}

void BoneControlSpine::setTotalLimitU(const f32& limit) {
    if (mTotalLimitU == 0)
        return;

    const f32 ratio = limit / mTotalLimitU;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].u_limit = mNodes[i].default_u_limit * ratio;
    }
}

void BoneControlSpine::setTotalLimitD(const f32& limit) {
    if (mTotalLimitD == 0)
        return;

    const f32 ratio = -limit / mTotalLimitD;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].d_limit = mNodes[i].default_d_limit * ratio;
    }
}

void BoneControlSpine::setLimitL(const f32& limit, const s32& node_idx) {
    if (node_idx < 0 || node_idx >= mNodes.size())
        return;

    mTotalLimitL -= mNodes[node_idx].l_limit;
    const f32 ratio = -limit / mNodes[node_idx].l_limit;
    mNodes[node_idx].l_limit = -limit;
    mTotalLimitL += mNodes[node_idx].l_limit;
    mNodes[node_idx].l_correct *= ratio;
}

void BoneControlSpine::setLimitR(const f32& limit, const s32& node_idx) {
    if (node_idx < 0 || node_idx >= mNodes.size())
        return;

    mTotalLimitR -= mNodes[node_idx].r_limit;
    const f32 ratio = limit / mNodes[node_idx].r_limit;
    mNodes[node_idx].r_limit = limit;
    mTotalLimitR += mNodes[node_idx].r_limit;
    mNodes[node_idx].r_correct *= ratio;
}

void BoneControlSpine::setLimitU(const f32& limit, const s32& node_idx) {
    if (node_idx < 0 || node_idx >= mNodes.size())
        return;

    mTotalLimitU -= mNodes[node_idx].u_limit;
    mNodes[node_idx].u_limit = limit;
    mTotalLimitU += mNodes[node_idx].u_limit;
}

void BoneControlSpine::setLimitD(const f32& limit, const s32& node_idx) {
    if (node_idx < 0 || node_idx >= mNodes.size())
        return;

    mTotalLimitD -= mNodes[node_idx].d_limit;
    mNodes[node_idx].d_limit = -limit;
    mTotalLimitD += mNodes[node_idx].d_limit;
}

void BoneControlSpine::setBattleLimitL(const f32& limit, const s32& node_idx) {
    if (node_idx < 0 || node_idx >= mNodes.size())
        return;

    mTotalBattleLimitL -= mNodes[node_idx].l_battle_limit;
    const f32 ratio = -limit / mNodes[node_idx].l_battle_limit;
    mNodes[node_idx].l_battle_limit = -limit;
    mTotalBattleLimitL += mNodes[node_idx].l_battle_limit;
    mNodes[node_idx].l_battle_correct *= ratio;
}

void BoneControlSpine::setBattleLimitR(const f32& limit, const s32& node_idx) {
    if (node_idx < 0 || node_idx >= mNodes.size())
        return;

    mTotalBattleLimitR -= mNodes[node_idx].r_battle_limit;
    const f32 ratio = -limit / mNodes[node_idx].r_battle_limit;
    mNodes[node_idx].r_battle_limit = limit;
    mTotalBattleLimitR += mNodes[node_idx].r_battle_limit;
    mNodes[node_idx].r_battle_correct *= ratio;
}

void BoneControlSpine::setBattleLimitU(const f32& limit, const s32& node_idx) {
    if (node_idx < 0 || node_idx >= mNodes.size())
        return;

    mTotalBattleLimitU -= mNodes[node_idx].u_battle_limit;
    mNodes[node_idx].u_battle_limit = limit;
    mTotalBattleLimitU += mNodes[node_idx].u_battle_limit;
}

void BoneControlSpine::setBattleLimitD(const f32& limit, const s32& node_idx) {
    if (node_idx < 0 || node_idx >= mNodes.size())
        return;

    mTotalBattleLimitD -= mNodes[node_idx].d_battle_limit;
    mNodes[node_idx].d_battle_limit = -limit;
    mTotalBattleLimitD += mNodes[node_idx].d_battle_limit;
}

void BoneControlSpine::resetLimitL() {
    mTotalLimitL = 0;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].l_limit = mNodes[i].default_l_limit;
        mTotalLimitL += mNodes[i].default_l_limit;
        mNodes[i].l_correct = mNodes[i].default_l_correct;
    }
}

void BoneControlSpine::resetLimitR() {
    mTotalLimitR = 0;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].r_limit = mNodes[i].default_r_limit;
        mTotalLimitR += mNodes[i].default_r_limit;
        mNodes[i].r_correct = mNodes[i].default_r_correct;
    }
}

void BoneControlSpine::resetLimitU() {
    mTotalLimitU = 0;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].u_limit = mNodes[i].default_u_limit;
        mTotalLimitU += mNodes[i].default_u_limit;
    }
}

void BoneControlSpine::resetLimitD() {
    mTotalLimitD = 0;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].d_limit = mNodes[i].default_d_limit;
        mTotalLimitD += mNodes[i].default_d_limit;
    }
}

void BoneControlSpine::resetLimits() {
    mTotalLimitL = 0;
    mTotalLimitR = 0;
    mTotalLimitU = 0;
    mTotalLimitD = 0;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].l_limit = mNodes[i].default_l_limit;
        mTotalLimitL += mNodes[i].default_l_limit;
        mNodes[i].l_correct = mNodes[i].default_l_correct;
        mNodes[i].r_limit = mNodes[i].default_r_limit;
        mTotalLimitR += mNodes[i].default_r_limit;
        mNodes[i].r_correct = mNodes[i].default_r_correct;
        mNodes[i].u_limit = mNodes[i].default_u_limit;
        mTotalLimitU += mNodes[i].default_u_limit;
        mNodes[i].d_limit = mNodes[i].default_d_limit;
        mTotalLimitD += mNodes[i].default_d_limit;
    }
}

void BoneControlSpine::resetBattleLimitL() {
    mTotalBattleLimitL = 0;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].l_battle_limit = mNodes[i].default_l_battle_limit;
        mTotalBattleLimitL += mNodes[i].default_l_battle_limit;
        mNodes[i].l_battle_correct = mNodes[i].default_l_battle_correct;
    }
}

void BoneControlSpine::resetBattleLimitR() {
    mTotalBattleLimitR = 0;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].r_battle_limit = mNodes[i].default_r_battle_limit;
        mTotalBattleLimitR += mNodes[i].default_r_battle_limit;
        mNodes[i].r_battle_correct = mNodes[i].default_r_battle_correct;
    }
}

void BoneControlSpine::resetBattleLimitU() {
    mTotalBattleLimitU = 0;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].u_battle_limit = mNodes[i].default_u_battle_limit;
        mTotalBattleLimitU += mNodes[i].default_u_battle_limit;
    }
}

void BoneControlSpine::resetBattleLimitD() {
    mTotalBattleLimitD = 0;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].d_battle_limit = mNodes[i].default_d_battle_limit;
        mTotalBattleLimitD += mNodes[i].default_d_battle_limit;
    }
}

void BoneControlSpine::resetBattleLimits() {
    mTotalBattleLimitL = 0;
    mTotalBattleLimitR = 0;
    mTotalBattleLimitU = 0;
    mTotalBattleLimitD = 0;
    for (s32 i = 0; i < mNodes.size(); ++i) {
        mNodes[i].l_battle_limit = mNodes[i].default_l_battle_limit;
        mTotalBattleLimitL += mNodes[i].default_l_battle_limit;
        mNodes[i].l_battle_correct = mNodes[i].default_l_battle_correct;
        mNodes[i].r_battle_limit = mNodes[i].default_r_battle_limit;
        mTotalBattleLimitR += mNodes[i].default_r_battle_limit;
        mNodes[i].r_battle_correct = mNodes[i].default_r_battle_correct;
        mNodes[i].u_battle_limit = mNodes[i].default_u_battle_limit;
        mTotalBattleLimitU += mNodes[i].default_u_battle_limit;
        mNodes[i].d_battle_limit = mNodes[i].default_d_battle_limit;
        mTotalBattleLimitD += mNodes[i].default_d_battle_limit;
    }
}

f32 BoneControlSpine::getTotalLimitL() const {
    f32 total = 0;
    for (s32 i = 0; i < mNumNeckNodes; ++i)
        total += mNodes[i].l_limit;
    return total;
}

f32 BoneControlSpine::getTotalLimitR() const {
    f32 total = 0;
    for (s32 i = 0; i < mNumNeckNodes; ++i)
        total += mNodes[i].r_limit;
    return total;
}

f32 BoneControlSpine::getTotalLimitU() const {
    f32 total = 0;
    for (s32 i = 0; i < mNumNeckNodes; ++i)
        total += mNodes[i].u_limit;
    return total;
}

f32 BoneControlSpine::getTotalLimitD() const {
    f32 total = 0;
    for (s32 i = 0; i < mNumNeckNodes; ++i)
        total += mNodes[i].d_limit;
    return total;
}

f32 BoneControlSpine::getTotalBattleLimitL() const {
    f32 total = 0;
    for (s32 i = 0; i < mNumNeckNodes; ++i)
        total += mNodes[i].l_battle_limit;
    return total;
}

f32 BoneControlSpine::getTotalBattleLimitR() const {
    f32 total = 0;
    for (s32 i = 0; i < mNumNeckNodes; ++i)
        total += mNodes[i].r_battle_limit;
    return total;
}

f32 BoneControlSpine::getTotalBattleLimitU() const {
    f32 total = 0;
    for (s32 i = 0; i < mNumNeckNodes; ++i)
        total += mNodes[i].u_battle_limit;
    return total;
}

f32 BoneControlSpine::getTotalBattleLimitD() const {
    f32 total = 0;
    for (s32 i = 0; i < mNumNeckNodes; ++i)
        total += mNodes[i].d_battle_limit;
    return total;
}

f32 BoneControlSpine::getTotalAngleLR() const {
    f32 total = 0;
    for (s32 i = 0; i < mNodes.size(); ++i)
        total += mNodes[i].angle_lr;
    return total;
}

f32 BoneControlSpine::getTotalAngleUD() const {
    f32 total = 0;
    for (s32 i = 0; i < mNodes.size(); ++i)
        total += mNodes[i].angle_ud;
    return total;
}

f32 BoneControlSpine::getAngleUD(const s32& node_idx) const {
    if (node_idx < 0 || node_idx >= mNodes.size())
        return 0;
    return mNodes[node_idx].angle_ud;
}

void BoneControlSpine::setRotRate(const f32& rate) {
    if (rate <= 0 || rate > 1)
        return;
    mRotRate = rate;
}

void BoneControlSpine::setRetRotRate(const f32& rate) {
    if (rate <= 0 || rate > 1)
        return;
    mRetRotRate = rate;
}

void BoneControlSpine::setMinRot(const f32& min) {
    const f32 ratio = min / mTotalMinRot;
    for (s32 i = 0; i < mNodes.size(); ++i)
        mNodes[i].min_rot = mNodes[i].default_min_rot * ratio;
}

void BoneControlSpine::setMaxRot(const f32& max) {
    const f32 ratio = max / mTotalMaxRot;
    for (s32 i = 0; i < mNodes.size(); ++i)
        mNodes[i].max_rot = mNodes[i].default_max_rot * ratio;
}

void BoneControlSpine::resetMinRot() {
    for (s32 i = 0; i < mNodes.size(); ++i)
        mNodes[i].min_rot = mNodes[i].default_min_rot;
}

void BoneControlSpine::resetMaxRot() {
    for (s32 i = 0; i < mNodes.size(); ++i)
        mNodes[i].max_rot = mNodes[i].default_max_rot;
}

}  // namespace ksys::act
