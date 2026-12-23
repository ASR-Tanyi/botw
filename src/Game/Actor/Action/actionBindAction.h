#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::action {

class BindAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BindAction, ksys::act::ai::Action)
public:
    explicit BindAction(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void* _20{};
    void* _28{};
    void* _30{};
    ksys::act::ModelBindInfo _38;
};

}  // namespace uking::action
