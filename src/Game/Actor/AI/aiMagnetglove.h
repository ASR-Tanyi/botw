#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::ai {

class Magnetglove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(Magnetglove, ksys::act::ai::Ai)
public:
    explicit Magnetglove(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
protected:
    ksys::act::ModelBindInfo _38;
};

}  // namespace uking::ai
