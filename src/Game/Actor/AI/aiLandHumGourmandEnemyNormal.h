#pragma once

#include "Game/Actor/AI/aiLandHumEnemyNormal.h"
#include "Game/Actor/aiActorLinkVariable.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LandHumGourmandEnemyNormal : public LandHumEnemyNormal {
    SEAD_RTTI_OVERRIDE(LandHumGourmandEnemyNormal, LandHumEnemyNormal)
public:
    explicit LandHumGourmandEnemyNormal(const InitArg& arg);
    ~LandHumGourmandEnemyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    NoticeType getNoticeType(s32 idx) const override;
    s32 getNumNoticeTypes() const override { return 12; }
    void updateChildTarget() override;
    void onNoticeTargetSet(NoticeType type, const TargetInfo& info) override;
    bool findNoticeTarget(TargetInfo* info, const NoticeResponse& response) override;
    void setNoticeTarget(NoticeType type, const TargetInfo& info) override;
    void getNoticeResponseOnChildEnd(NoticeResponse* response, s32 idx) override;
    void getNoticeResponse(NoticeResponse* response, s32 idx) override;
    void getNextStateOnChildEnd(NextStateInfo* next) override;
    void getNextStateOnChildChangeable(NextStateInfo* next) override;
    void resetTargetAndChangeToWait() override;

    ActorLinkVariable* getTargetBait() const {
        return sead::DynamicCast<ActorLinkVariable>(
            *static_cast<AITreeVariableBase**>(mTargetBaitActorLink_a));
    }
    void setTargetBait(ksys::act::BaseProcLink* bait);
    void clearTargetBait();
    bool isBaitUnusable(ksys::act::BaseProcLink* bait);
    bool findBait(TargetInfo* info, const NoticeResponse& response);
    ksys::act::BaseProcLink* findNearestBait();
    void changeToBaitFound(const TargetInfo& info);

    // static_param at offset 0x400
    const int* mRefindBaitTime_s{};
    // static_param at offset 0x408
    const int* mEatArea_s{};
    // static_param at offset 0x410
    const int* mEatNavType_s{};
    ksys::Timer mRefindBaitTimer{0, 0};
    sead::Vector3f mBaitFoundPos{0, 0, 0};
    // aitree_variable at offset 0x430
    void* mTargetBaitActorLink_a{};
    // aitree_variable at offset 0x438
    bool* mIsTrgChangeUnderWaterState_a{};
    ActorLinkVariable mTargetBait;
};

}  // namespace uking::ai
