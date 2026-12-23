#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraAbyss : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraAbyss, CameraAction)
public:
    explicit CameraAbyss(const InitArg& arg);

protected:
    void enterImpl_() override;
    void calcImpl_() override;
    void loadParamsImpl_() override;

    sead::Vector3f _4c = sead::Vector3f::zero;
    s32 _58{};
    // static_param at offset 0x60
    const float* mRadiusMin_s{};
    // static_param at offset 0x68
    const float* mFovy_s{};
    f32 _70{};
    f32 _74{};
};

}  // namespace uking::action
