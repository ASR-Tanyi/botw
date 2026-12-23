#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/System/Timer.h"

namespace uking::behavior {

class SetEnableResetToInitialState : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetEnableResetToInitialState, ksys::act::ai::Behavior)
public:
    explicit SetEnableResetToInitialState(const InitArg& arg);
    ~SetEnableResetToInitialState() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    ksys::act::Actor* _28 = mActor;
    ksys::Timer _30;
};
KSYS_CHECK_SIZE_NX150(SetEnableResetToInitialState, 0x40);

}  // namespace uking::behavior
