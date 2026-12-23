#pragma once

#include "Game/Actor/Behavior/behaviorOnTrgGuardOffTargetXLinkCreateBase.h"

namespace uking::behavior {

class OnTrgGuardOffTargetXLinkCreate : public OnTrgGuardOffTargetXLinkCreateBase {
    SEAD_RTTI_OVERRIDE(OnTrgGuardOffTargetXLinkCreate, OnTrgGuardOffTargetXLinkCreateBase)
public:
    explicit OnTrgGuardOffTargetXLinkCreate(const InitArg& arg);
    ~OnTrgGuardOffTargetXLinkCreate() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void setXLinkMtx(sead::Matrix34f* mtx) override;
};
KSYS_CHECK_SIZE_NX150(OnTrgGuardOffTargetXLinkCreate, 0x38);

}  // namespace uking::behavior
