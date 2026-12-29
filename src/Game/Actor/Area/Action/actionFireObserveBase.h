#pragma once

#include "Game/Actor/Area/actChemicalElementObserver.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class FireObserveBase : public ksys::act::ai::Action, public act::ChemicalElementObserver {
    SEAD_RTTI_OVERRIDE(FireObserveBase, ksys::act::ai::Action)
public:
    explicit FireObserveBase(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    void calc_() override;
};

}  // namespace uking::action
