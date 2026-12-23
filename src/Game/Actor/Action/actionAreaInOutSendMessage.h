#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class AreaInOutSendMessage : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(AreaInOutSendMessage, AreaActionBase)
public:
    explicit AreaInOutSendMessage(const InitArg& arg);
    ~AreaInOutSendMessage() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    virtual void onActorEnter(const ksys::act::ActorLinkConstDataAccess& accessor) {}
    virtual void onActorLeave(const ksys::act::ActorLinkConstDataAccess& accessor) {}
    virtual bool isIgnoredActor(const ksys::act::ActorLinkConstDataAccess& accessor) {
        return false;
    }

    void preObserve() override;
    bool observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) override;
    void postObserve() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mBufferNum_s{};
    /// Actors that were observed during the current frame and during the previous one.
    sead::SafeArray<sead::Buffer<ksys::act::BaseProcLink>, 2> mActors;
    bool _60{};
    s32 mCurrentIdx{};
};

}  // namespace uking::action
