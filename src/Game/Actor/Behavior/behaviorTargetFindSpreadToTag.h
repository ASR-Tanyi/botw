#pragma once

#include <thread/seadAtomic.h>
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class TargetFindSpreadToTag : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(TargetFindSpreadToTag, ksys::act::ai::Behavior)
public:
    explicit TargetFindSpreadToTag(const InitArg& arg);
    ~TargetFindSpreadToTag() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeString mTagName_s{};
    uking::act::MessageSenderEnemyNotice mMessageSender{mActor};
    sead::Atomic<s32> mLock = 0;
};
KSYS_CHECK_SIZE_NX150(TargetFindSpreadToTag, 0x90);

}  // namespace uking::behavior
