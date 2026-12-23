#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PlayerGrab : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PlayerGrab, ksys::act::ai::Ai)
public:
    explicit PlayerGrab(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    bool _38 = false;
    bool _39 = false;
};

}  // namespace uking::ai
