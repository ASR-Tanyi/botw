#pragma once

#include "Game/Actor/actAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"

namespace uking::ai {

class SleepBedRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SleepBedRoot, ksys::act::ai::Ai)
public:
    explicit SleepBedRoot(const InitArg& arg);
    ~SleepBedRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    void calc_() override;

    act::ActionAttentionBinder<ksys::act::AttActionCode::Sleep> mAttentionBinder;
    ksys::evt::BaseProcLinkForEvent mEvent;
};

}  // namespace uking::ai
