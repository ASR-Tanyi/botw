#pragma once

#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::action {

class MoonMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(MoonMove, ksys::act::ai::Action)
public:
    explicit MoonMove(const InitArg& arg);
    ~MoonMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    bool _1c = false;
    ksys::xlink::Handles mXLinkHandles{};
};

}  // namespace uking::action
