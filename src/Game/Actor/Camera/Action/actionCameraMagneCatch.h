#pragma once

#include "Game/Actor/Camera/Action/actionCameraTrackBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraMagneCatch : public CameraTrackBase {
    SEAD_RTTI_OVERRIDE(CameraMagneCatch, CameraTrackBase)
public:
    explicit CameraMagneCatch(const InitArg& arg);

protected:
    bool initTrackImpl_(sead::Heap* heap) override;
    void enterTrackImpl_() override;
    f32 getFitViewRateH() override;
    f32 getFitViewRateV() override;
    void updateAutoRotation() override;
    void* getCameraCandidates() override;
    const void* getCameraCandidatesConst() override;
    void* getCandidateCheckers() override;
    const void* getCandidateCheckersConst() override;
    bool updateTargetPositions() override;
    void updateCurrentTarget() override;
    bool getLatRateAndOffset(f32* rate, f32* offset) override;
    s32 calcCandidateIdx() override;
    bool isValidCandidateIdx(s32 idx) override;
};

}  // namespace uking::action
