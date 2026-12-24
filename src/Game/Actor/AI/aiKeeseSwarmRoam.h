#pragma once

#include <container/seadSafeArray.h>
#include "Game/Actor/AI/aiCircleMove.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KeeseSwarmRoam : public CircleMove {
    SEAD_RTTI_OVERRIDE(KeeseSwarmRoam, CircleMove)
public:
    explicit KeeseSwarmRoam(const InitArg& arg);
    ~KeeseSwarmRoam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void getCenterPos(sead::Vector3f* pos) const override;
    void calcCirclePos(sead::Vector3f* pos, f32 angle, f32 radius) const override;
    f32 interpolateTableByAngle(f32 angle) const;

    // dynamic_param at offset 0x60
    sead::Vector3f* mCentralPos_d{};
    sead::SafeArray<f32, 10> mHeightTable{};
};

}  // namespace uking::ai
