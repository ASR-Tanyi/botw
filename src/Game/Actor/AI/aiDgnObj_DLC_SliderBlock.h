#pragma once

#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DgnObj_DLC_SliderBlock : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DgnObj_DLC_SliderBlock, ksys::act::ai::Ai)
public:
    explicit DgnObj_DLC_SliderBlock(const InitArg& arg);
    ~DgnObj_DLC_SliderBlock() override;

    bool hasUpdateForPreDeleteCb() override { return true; }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool updateForPreDelete() override;

protected:
    virtual bool update() { return false; }
    virtual void updateAfterWorldMatrix();

    ksys::act::ActorBind mActorBind;
    f32 _60 = 0.0f;
};

}  // namespace uking::ai
