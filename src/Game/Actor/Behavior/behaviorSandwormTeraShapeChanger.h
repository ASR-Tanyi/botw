#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SandwormTeraShapeChanger : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SandwormTeraShapeChanger, ksys::act::ai::Behavior)
public:
    explicit SandwormTeraShapeChanger(const InitArg& arg);
    ~SandwormTeraShapeChanger() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mEnterShapeIdx_s{};
    const s32* mLeaveShapeIdx_s{};
    const bool* mIsSetCurrentShape_s{};
    s32 _40 = 4;
};
KSYS_CHECK_SIZE_NX150(SandwormTeraShapeChanger, 0x48);

}  // namespace uking::behavior
