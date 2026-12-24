#include "Game/Actor/AI/aiIAIAttack.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

IAIAttack::IAIAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

IAIAttack::~IAIAttack() = default;

bool IAIAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void IAIAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void IAIAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void IAIAttack::changeToRunUp(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("駆け寄り", &params);
}

void IAIAttack::changeToSlashChild(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("斬り付け", &params);
}

void IAIAttack::loadParams_() {
    getStaticParam(&mOffsetLR_s, "OffsetLR");
    getStaticParam(&mCloseDistLR_s, "CloseDistLR");
    getStaticParam(&mClsoeDistFB_s, "ClsoeDistFB");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsAbleSkipNear_s, "IsAbleSkipNear");
    getStaticParam(&mTiredAngle_s, "TiredAngle");
}

}  // namespace uking::ai
