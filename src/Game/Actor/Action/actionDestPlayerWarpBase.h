#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DestPlayerWarpBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DestPlayerWarpBase, ksys::act::ai::Action)
public:
    explicit DestPlayerWarpBase(const InitArg& arg);
    ~DestPlayerWarpBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    sead::Matrix34f _1c = sead::Matrix34f::ident;
    sead::Vector3f _4c = sead::Vector3f::ones;
    bool _58{};
    bool _59{};
    s32 _5c{};
};

}  // namespace uking::action
