#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenDlgRnd3.h"

namespace uking::behavior {

class BeastGanonLastBlowOffMes : public SimpleAtvUnitOpenDlgRnd3 {
    SEAD_RTTI_OVERRIDE(BeastGanonLastBlowOffMes, SimpleAtvUnitOpenDlgRnd3)
public:
    explicit BeastGanonLastBlowOffMes(const InitArg& arg);
    ~BeastGanonLastBlowOffMes() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    bool shouldSuppressDialog() override;

protected:
    const s32* mDistXZ_s{};
    const f32* mSubsY_s{};
    const f32* mFrontAngle_s{};
    sead::SafeString mXZBaseNode_s{};
    gsys::BoneAccessKeyEx mBoneAccessKey;
};
KSYS_CHECK_SIZE_NX150(BeastGanonLastBlowOffMes, 0x110);

}  // namespace uking::behavior
