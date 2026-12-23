#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AwnHearingParamChange : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AwnHearingParamChange, ksys::act::ai::Behavior)
public:
    explicit AwnHearingParamChange(const InitArg& arg);
    ~AwnHearingParamChange() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mNoticeRatio_s{};
    const f32* mWarnRatio_s{};
    ksys::act::AwarenessHearingParamMaybe mPrevParam;
};
KSYS_CHECK_SIZE_NX150(AwnHearingParamChange, 0x58);

}  // namespace uking::behavior
