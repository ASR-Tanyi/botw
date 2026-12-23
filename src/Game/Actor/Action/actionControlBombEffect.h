#pragma once

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ControlBombEffect : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(ControlBombEffect, AreaActionBase)
public:
    explicit ControlBombEffect(const InitArg& arg);
    ~ControlBombEffect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) override;
    const ContactLayers* getContactLayers() const override { return &mContactLayers; }

protected:
    void calc_() override;

    ContactLayers mContactLayers;
};

}  // namespace uking::action
