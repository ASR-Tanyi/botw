#pragma once

#include "Game/Actor/actMessageReceiver.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KeeseHangOnCeil : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(KeeseHangOnCeil, ksys::act::ai::Ai)
public:
    explicit KeeseHangOnCeil(const InitArg& arg);
    ~KeeseHangOnCeil() override;

    bool isChangeable() const override { return false; }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
protected:
    act::MessageSenderEnemyNotice _38{mActor};
    act::MessageReceiverEnemyNotice _90;
    f32 _108 = 0.0f;
};

}  // namespace uking::ai
