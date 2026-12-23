#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CameraNotify2Sound : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CameraNotify2Sound, ksys::act::ai::Behavior)
public:
    explicit CameraNotify2Sound(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mCameraStateNotify2Sound_s{};
    u8 _30 = 0;
};
KSYS_CHECK_SIZE_NX150(CameraNotify2Sound, 0x38);

}  // namespace uking::behavior
