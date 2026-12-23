#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreate.h"

namespace uking::behavior {

class OnChangeXLinkCreateAtTarget : public OnChangeXLinkCreate {
    SEAD_RTTI_OVERRIDE(OnChangeXLinkCreateAtTarget, OnChangeXLinkCreate)
public:
    explicit OnChangeXLinkCreateAtTarget(const InitArg& arg);
    ~OnChangeXLinkCreateAtTarget() override;

    bool init_(sead::Heap* heap) override;
    void getVolcanoEruptionTargetPosFromMainFieldMubin();
    void enter() override;
    void calc() override;
    void leave() override;
    void emitXLink() override;
    void loadParams() override;

protected:
    sead::SafeString mTargetUniqueName_s{};
    sead::Vector3f mPos = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(OnChangeXLinkCreateAtTarget, 0x60);

}  // namespace uking::behavior
