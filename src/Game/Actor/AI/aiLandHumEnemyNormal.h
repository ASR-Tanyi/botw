#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LandHumEnemyNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(LandHumEnemyNormal, EnemyNormal)
public:
    explicit LandHumEnemyNormal(const InitArg& arg);
    ~LandHumEnemyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    NoticeType getNoticeType(s32 idx) const override;
    s32 getNumNoticeTypes() const override { return 11; }
    bool findTerrorSource(TargetInfo* info, const NoticeResponse& response) override;
    bool findNoticeTarget(TargetInfo* info, const NoticeResponse& response) override;
    void onNoticeTargetSet(NoticeType type, const TargetInfo& info) override;
    void getNextStateOnChildChangeable(NextStateInfo* next) override;
    void getNoticeResponseOnChildEnd(NoticeResponse* response, s32 idx) override;
    void getNoticeResponse(NoticeResponse* response, s32 idx) override;
    void getNextStateOnChildEnd(NextStateInfo* next) override;
    void updateChildTarget() override;
    void setNoticeTarget(NoticeType type, const TargetInfo& info) override;

    void changeToDangerAvoidance(const TargetInfo& info);
    void changeToFloatingObjectFound(const TargetInfo& info);

    // static_param at offset 0x3d0
    const float* mTerrorIgnoreDist_s{};
    // static_param at offset 0x3d8
    const float* mExplosivesSearchDist_s{};
    // static_param at offset 0x3e0
    const float* mExplosivesSearchSpeed_s{};
    // static_param at offset 0x3e8
    const float* mExplosivesSearchAng_s{};
    ksys::act::BaseProcLink mFloatingObject;
};

}  // namespace uking::ai
