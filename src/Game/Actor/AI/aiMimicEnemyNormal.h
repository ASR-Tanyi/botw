#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class MimicEnemyNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(MimicEnemyNormal, EnemyNormal)
public:
    explicit MimicEnemyNormal(const InitArg& arg);
    ~MimicEnemyNormal() override;

    bool isFinished() const override {
        return mFlags.isOn(Flag::Finished) ||
               (isCurrentChild("プレイヤー発見") && getCurrentChild()->isFinished());
    }
    bool isChangeable() const override { return getCurrentChild()->isChangeable(); }
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    bool tryNoticePlayerInRange();
    bool tryNoticeSuspiciousPersonHit();
    bool isHitByActor() const;
    void changeToEndMimicry();

    // static_param at offset 0x3d0
    const float* mPlayerForceFindDist_s{};
    // static_param at offset 0x3d8
    const float* mRideHorseMaskPlayerFindDist_s{};
    // aitree_variable at offset 0x3e0
    bool* mIsStartResetMimicry_a{};
};

}  // namespace uking::ai
