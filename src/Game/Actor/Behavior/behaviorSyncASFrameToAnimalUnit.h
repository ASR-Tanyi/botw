#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SyncASFrameToAnimalUnit : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SyncASFrameToAnimalUnit, ksys::act::ai::Behavior)
public:
    explicit SyncASFrameToAnimalUnit(const InitArg& arg);
    ~SyncASFrameToAnimalUnit() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mSeqBank_s{};
    const s32* mTargetBone_s{};
};
KSYS_CHECK_SIZE_NX150(SyncASFrameToAnimalUnit, 0x38);

}  // namespace uking::behavior
