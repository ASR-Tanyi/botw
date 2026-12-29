#pragma once

#include "Game/Actor/Area/Action/actionFireObserveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AreaFireObserve : public FireObserveBase {
    SEAD_RTTI_OVERRIDE(AreaFireObserve, FireObserveBase)
public:
    explicit AreaFireObserve(const InitArg& arg);

    void preObserve() override;
    bool observeElement(ksys::chm::ElementInstance* element) override;
    void postObserve() override;

protected:
    bool mIsFireObserved{};
};

}  // namespace uking::action
