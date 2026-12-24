#include "Game/Actor/AI/aiLastBossShieldBash.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LastBossShieldBash::LastBossShieldBash(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LastBossShieldBash::~LastBossShieldBash() = default;

bool LastBossShieldBash::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LastBossShieldBash::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsAttackPatternFixed_d) {
        ksys::act::ai::InlineParamPack params;
        const sead::Vector3f pos = *mTargetPos_d;
        params.addVec3(pos, "TargetPos", -1);
        changeChild("ジャンプ斬り", &params);
    } else {
        ksys::act::ai::InlineParamPack child_params;
        child_params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("盾突き攻撃", &child_params);
    }
}

void LastBossShieldBash::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LastBossShieldBash::loadParams_() {
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LastBossShieldBash::isChangeable() const {
    const auto* child = getCurrentChild();
    return child && child->isChangeable();
}

}  // namespace uking::ai
