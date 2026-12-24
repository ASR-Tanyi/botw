#pragma once

#include "Game/Actor/Camera/AI/aiCameraEvent.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class CameraEventTalk : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventTalk, CameraEvent)
public:
    explicit CameraEventTalk(const InitArg& arg);

protected:
    enum class Mode : s32 {
        Auto = 0,
        Manual = 1,
        None = 2,
    };

    bool isFinished() const override;

    void enterEventImpl_(ksys::act::ai::InlineParamPack* params) override;
    void calcEventImpl_() override;
    virtual u32 m44() { return 1; }
    virtual f32 getHeightOffset() { return 0.0f; }
    virtual bool isAutoMode() { return false; }
    virtual f32 getCount() { return -1.0f; }
    virtual bool isNoConnect();
    virtual void initSavePoint() {}
    virtual void initCameraPose() {}
    virtual void addAutoParamsMaybe(ksys::act::ai::InlineParamPack* params) {}
    virtual void addManualParamsMaybe(ksys::act::ai::InlineParamPack* params) {}

    void updateLatchedTarget();

    ksys::act::BaseProcLink mLatchedTarget;
    u8 _58 = 1;
    Mode mMode = Mode::None;
    /// 1: the child needs to be changed
    sead::BitFlag8 mFlags60;
    sead::BitFlag8 mFlags61;
    u8 mFramesSinceChildChange = 0;
    u8 mNumTargetChanges = 0;
};

}  // namespace uking::ai
