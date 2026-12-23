#pragma once

#include "Game/Actor/Behavior/behaviorNeckControlBase.h"

namespace uking::behavior {

class NPCTerrorNeckControl : public NeckControlBase {
    SEAD_RTTI_OVERRIDE(NPCTerrorNeckControl, NeckControlBase)
public:
    explicit NPCTerrorNeckControl(const InitArg& arg);
    ~NPCTerrorNeckControl() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void calcLookAtPos(sead::Vector3f* pos) override;

protected:
    void* _38 = nullptr;
};
KSYS_CHECK_SIZE_NX150(NPCTerrorNeckControl, 0x40);

}  // namespace uking::behavior
