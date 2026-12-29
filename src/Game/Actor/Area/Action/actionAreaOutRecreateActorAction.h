#pragma once

#include <container/seadSafeArray.h>
#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AreaOutRecreateActorAction : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(AreaOutRecreateActorAction, AreaActionBase)
public:
    explicit AreaOutRecreateActorAction(const InitArg& arg);
    ~AreaOutRecreateActorAction() override;

    bool init_(sead::Heap* heap) override;
    void preObserve() override;
    bool observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) override;
    void postObserve() override;
    const ContactLayers* getContactLayers() const override { return &mContactLayers; }

protected:
    ContactLayers mContactLayers;
    sead::SafeArray<s32, 4> mObservedObjectIndices{};
    s32 mNumObservedObjects{};
};

}  // namespace uking::action
