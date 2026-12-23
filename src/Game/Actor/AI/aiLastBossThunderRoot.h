#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::ai {

class LastBossThunderRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LastBossThunderRoot, ksys::act::ai::Ai)
public:
    explicit LastBossThunderRoot(const InitArg& arg);
    ~LastBossThunderRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    bool _38 = false;
    ksys::act::ModelBindInfo mModelBindInfo;
    ksys::act::BaseProcLink _e0;
};

}  // namespace uking::ai
