#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PauseMenuPlayerRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PauseMenuPlayerRoot, ksys::act::ai::Ai)
public:
    explicit PauseMenuPlayerRoot(const InitArg& arg);
    ~PauseMenuPlayerRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    bool _38 = false;
    bool _39 = false;
};

}  // namespace uking::ai
