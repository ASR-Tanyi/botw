#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CurseGanonBGMApplyLPF : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CurseGanonBGMApplyLPF, ksys::act::ai::Behavior)
public:
    explicit CurseGanonBGMApplyLPF(const InitArg& arg);
    ~CurseGanonBGMApplyLPF() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mLPF_s{};
    void* _30 = nullptr;
};
KSYS_CHECK_SIZE_NX150(CurseGanonBGMApplyLPF, 0x38);

}  // namespace uking::behavior
