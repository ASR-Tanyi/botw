#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class GanonNormalRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GanonNormalRoot, ksys::act::ai::Ai)
public:
    explicit GanonNormalRoot(const InitArg& arg);
    ~GanonNormalRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    ksys::act::BaseProcHandle mActorHandles[4];
    ksys::act::BaseProcLink mActorLinks[4];
};

}  // namespace uking::ai
