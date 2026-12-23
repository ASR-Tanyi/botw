#pragma once

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AreaActorObserve : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(AreaActorObserve, AreaActionBase)
public:
    explicit AreaActorObserve(const InitArg& arg);
    ~AreaActorObserve() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

    virtual void loadMapUnitParams();

    void preObserve() override;
    bool observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) override;
    void postObserve() override;
    const ContactLayers* getContactLayers() const override { return &mContactLayers; }

    virtual bool isObserveTarget(const ksys::act::ActorLinkConstDataAccess& accessor);

protected:
    s32 mObservedCount{};
    // map_unit_param at offset 0x38
    const int* mCount_m{};
    // map_unit_param at offset 0x40
    const bool* mIsSendMessage_m{};
    // map_unit_param at offset 0x48
    const bool* mDefaultBasicSignal_m{};
    ContactLayers mContactLayers;
};

}  // namespace uking::action
