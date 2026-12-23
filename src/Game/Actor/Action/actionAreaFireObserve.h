#pragma once

#include "Game/Actor/Area/Action/actionFireObserveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AreaFireObserve : public FireObserveBase {
    SEAD_RTTI_OVERRIDE(AreaFireObserve, FireObserveBase)
public:
    explicit AreaFireObserve(const InitArg& arg);

    void preObserve() override;
    bool observeElementMaybe(ksys::phys::RigidBody* body) override;
    void postObserve() override;

protected:
    bool mIsFireObserved{};
};

}  // namespace uking::action
