#pragma once

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AreaBottomTag : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(AreaBottomTag, AreaActionBase)
public:
    explicit AreaBottomTag(const InitArg& arg);
    ~AreaBottomTag() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) override;
    const ContactLayers* getContactLayers() const override { return &mContactLayers; }
    bool shouldIgnoreBody(ksys::phys::RigidBody* body) override;

protected:
    void calc_() override;

    ContactLayers mContactLayers;
};

}  // namespace uking::action
