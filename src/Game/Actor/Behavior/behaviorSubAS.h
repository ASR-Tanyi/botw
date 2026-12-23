#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SubAS : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SubAS, ksys::act::ai::Behavior)
public:
    explicit SubAS(const InitArg& arg);
    ~SubAS() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void setASIfDifferent(const sead::SafeString& name);
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mSeqBankIdx_s{};
    const s32* mTargetIdx_s{};
    const bool* mIsIgnoreSame_s{};
    sead::SafeString mEnterASName_s{};
    sead::SafeString mLeaveASName_s{};
};
KSYS_CHECK_SIZE_NX150(SubAS, 0x60);

}  // namespace uking::behavior
