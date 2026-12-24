#pragma once

#include "Game/Actor/Action/actionASController.h"

namespace uking::action {

/// Attaches an actor that has just been created when the animation has an event for that.
class ConnectIgniteActorASController : public ASController {
    SEAD_RTTI_OVERRIDE(ConnectIgniteActorASController, ASController)
public:
    explicit ConnectIgniteActorASController(ksys::act::ai::ActionBase* action);
    ~ConnectIgniteActorASController() override;

    bool isFailed() const override { return mState == State::Failed; }
    bool isFinished() const override { return mState == State::Finished; }

    bool init(sead::Heap* heap) override;
    void enter(ksys::act::ai::InlineParamPack* params) override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    void connectCalcChildWhenProcReady();

    void setPartsKey(const sead::SafeString& key) { mPartsKey = key; }

protected:
    enum class State {
        Waiting = 0,
        Connected = 1,
        Attached = 2,
        Finished = 3,
        Failed = 4,
    };

    const s32* mGrabIdx_s{};
    ksys::act::BaseProcHandle** mIgniteHandle_d{};
    State mState = State::Waiting;
    /// Optional. See ksys::act::PartsActorList.
    sead::SafeString mPartsKey;
};
KSYS_CHECK_SIZE_NX150(ConnectIgniteActorASController, 0x40);

}  // namespace uking::action
