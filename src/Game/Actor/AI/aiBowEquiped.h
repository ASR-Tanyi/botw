#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class BowEquiped : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BowEquiped, ksys::act::ai::Ai)
public:
    explicit BowEquiped(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

protected:
    ksys::act::BaseProcHandle mArrowHandle;
    bool _48 = false;
    bool _49 = false;
    ksys::act::BaseProcLink mArrowLink;
};

}  // namespace uking::ai
