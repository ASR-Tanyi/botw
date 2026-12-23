#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayASWithBurnState : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayASWithBurnState, ksys::act::ai::Behavior)
public:
    explicit PlayASWithBurnState(const InitArg& arg);
    ~PlayASWithBurnState() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void setASForBurnState(s32 state);
    s32 calcNextState();
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mTargetIdx_s{};
    const s32* mSeqBankIdx_s{};
    sead::SafeString mOnWaitASName_s{};
    sead::SafeString mOnToOffASName_s{};
    sead::SafeString mOffToOnASName_s{};
    bool _68{};
};
KSYS_CHECK_SIZE_NX150(PlayASWithBurnState, 0x70);

}  // namespace uking::behavior
