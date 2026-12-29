#pragma once

#include "Game/Actor/actAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GyroActivateTerminal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GyroActivateTerminal, ksys::act::ai::Ai)
public:
    explicit GyroActivateTerminal(const InitArg& arg);
    ~GyroActivateTerminal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    void calc_() override;

    act::ActionAttentionBinder<ksys::act::AttActionCode::BootPStop> mAttentionBinder;
    /// Whether the player can be controlled after the terminal was activated.
    bool mIsPlayerControlActive = false;
};

}  // namespace uking::ai
