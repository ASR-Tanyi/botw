#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class MagneGearGrabbed : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(MagneGearGrabbed, ksys::act::ai::Action)
public:
    explicit MagneGearGrabbed(const InitArg& arg);
    ~MagneGearGrabbed() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void findNearestMagneGearAcceptor();
    void updateGrabbedTransform();

    s32 mMagneGearAcceptorStateMaybe = 0;
    // static_param at offset 0x20
    const float* mConnectDistance_s{};
    ksys::Timer mTimer;
    bool _34 = false;
    sead::Matrix34f _38;
};

}  // namespace uking::action
