#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LinkageEnemyNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(LinkageEnemyNormal, EnemyNormal)
public:
    explicit LinkageEnemyNormal(const InitArg& arg);
    ~LinkageEnemyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    void getNoticeResponse(NoticeResponse* response, s32 idx) override;
    void getNoticeResponseOnChildEnd(NoticeResponse* response, s32 idx) override;

    void changeToLinkage(const ksys::act::BaseProcLink& target);

    act::MessageReceiverTargetNotice mTargetNoticeReceiver;
};

}  // namespace uking::ai
