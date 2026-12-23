#pragma once

#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventSavePoint : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraEventSavePoint, CameraAction)
public:
    explicit CameraEventSavePoint(const InitArg& arg);

protected:
    bool oneShot_() override;
    void loadParamsImpl_() override;

    // static_param at offset 0x50
    const int* mSavePoint_s{};
    bool _58{};
};

}  // namespace uking::action
